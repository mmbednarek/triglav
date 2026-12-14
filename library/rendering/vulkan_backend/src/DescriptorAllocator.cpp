#include "DescriptorAllocator.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"
#include "Util.hpp"

#include "triglav/Math.hpp"
#include "triglav/render_core/RenderCore.hpp"

#include <expected>
#include <vulkan/vulkan_core.h>

namespace triglav::vulkan_backend {

using U32Ratio = Ratio<u32>;

std::array<U32Ratio, DESCRIPTOR_TYPE_COUNT> DESCRIPTOR_RATIOS{
   U32Ratio{2, 1},// VK_DESCRIPTOR_TYPE_SAMPLER
   U32Ratio{2, 1},// VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER
   U32Ratio{2, 1},// VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE
   U32Ratio{1, 8},// VK_DESCRIPTOR_TYPE_STORAGE_IMAGE
   U32Ratio{1, 2},// VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER
   U32Ratio{1, 8},// VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER
   U32Ratio{1, 4},// VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER
   U32Ratio{1, 8},// VK_DESCRIPTOR_TYPE_STORAGE_BUFFER
   U32Ratio{4, 1},// VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC
   U32Ratio{1, 8},// VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC
   U32Ratio{1, 8},// VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT
};

constexpr u32 MAX_DESCRIPTOR_COUNT = 256;

DescriptorAllocator::~DescriptorAllocator()
{
   for (const auto pool : m_free_pools) {
      vk().destroy_descriptor_pool(device(), pool, alloc_cbs());
   }
   for (const auto pool : m_used_pools) {
      vk().destroy_descriptor_pool(device(), pool, alloc_cbs());
   }
}

render_core::EmptyResult
DescriptorAllocator::allocate_descriptor_sets(const std::span<const VkDescriptorSetLayoutCreateInfo> layout_create_infos,
                                              std::span<VkDescriptorSet> out_sets)
{
   std::vector<VkDescriptorSetLayout> layouts(layout_create_infos.size());

   if (const auto res = gs().descriptor_set_layout_cache->get_layouts(layout_create_infos, layouts); !res.has_value())
      return res;

   auto pool = this->acquire_pool();
   if (!pool.has_value())
      return std::unexpected(pool.error());

   VkDescriptorSetAllocateInfo allocate_info{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
   allocate_info.descriptorPool = *pool;
   allocate_info.descriptorSetCount = layouts.size();
   allocate_info.pSetLayouts = layouts.data();

   VkResult res = vk().allocate_descriptor_sets(device(), &allocate_info, out_sets.data());
   while (res == VK_ERROR_OUT_OF_POOL_MEMORY || res == VK_ERROR_FRAGMENTED_POOL) {
      m_used_pools.emplace_back(m_active_pool);
      m_active_pool = nullptr;
      if (m_current_max_descriptor_count == MAX_DESCRIPTOR_COUNT)
         return std::unexpected(render_core::Status::OutOfDeviceMemory);

      m_current_max_descriptor_count *= 2;
      pool = this->acquire_pool();
      if (!pool.has_value())
         return std::unexpected(pool.error());

      res = vk().allocate_descriptor_sets(device(), &allocate_info, out_sets.data());
   }

   return render_core::OK;
}

render_core::EmptyResult DescriptorAllocator::allocate_descriptor_sets(const std::span<const render_core::BindingBlockLayout> block_layouts,
                                                                       const std::span<VkDescriptorSet> out_sets)
{
   std::vector<VkDescriptorSetLayout> layouts(block_layouts.size());

   if (const auto res = gs().descriptor_set_layout_cache->get_layouts(block_layouts, layouts); !res.has_value())
      return res;

   auto pool = this->acquire_pool();
   if (!pool.has_value())
      return std::unexpected(pool.error());

   VkDescriptorSetAllocateInfo allocate_info{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO};
   allocate_info.descriptorPool = *pool;
   allocate_info.descriptorSetCount = layouts.size();
   allocate_info.pSetLayouts = layouts.data();

   VkResult res = vk().allocate_descriptor_sets(device(), &allocate_info, out_sets.data());
   while (res == VK_ERROR_OUT_OF_POOL_MEMORY || res == VK_ERROR_FRAGMENTED_POOL) {
      m_used_pools.emplace_back(m_active_pool);
      m_active_pool = nullptr;
      if (m_current_max_descriptor_count == MAX_DESCRIPTOR_COUNT)
         return std::unexpected(render_core::Status::OutOfDeviceMemory);

      m_current_max_descriptor_count *= 2;
      pool = this->acquire_pool();
      if (!pool.has_value())
         return std::unexpected(pool.error());

      res = vk().allocate_descriptor_sets(device(), &allocate_info, out_sets.data());
   }

   return render_core::OK;
}

void DescriptorAllocator::reset()
{
   for (const auto pool : m_used_pools) {
      vk().reset_descriptor_pool(device(), pool, 0);
   }

   if (m_free_pools.empty()) {
      m_free_pools = std::move(m_used_pools);
      return;
   }

   m_free_pools.append_range(m_used_pools);
   m_used_pools.clear();
}

render_core::Result<VkDescriptorPool> DescriptorAllocator::acquire_pool()
{
   if (m_active_pool != nullptr)
      return m_active_pool;

   if (m_free_pools.empty()) {
      this->update_descriptor_sizes();

      VkDescriptorPoolCreateInfo create_info{VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO};
      create_info.poolSizeCount = m_descriptor_pool_sizes.size();
      create_info.pPoolSizes = m_descriptor_pool_sizes.data();
      create_info.maxSets = m_current_max_descriptor_count;

      VkResult result = vk().create_descriptor_pool(device(), &create_info, alloc_cbs(), &m_active_pool);
      if (result != VK_SUCCESS) {
         return std::unexpected(map_vulkan_result(result));
      }

      return m_active_pool;
   }

   m_active_pool = m_free_pools[m_free_pools.size() - 1];
   m_free_pools.resize(m_free_pools.size() - 1);

   return m_active_pool;
}

void DescriptorAllocator::update_descriptor_sizes()
{
   for (u32 desc_type = VK_DESCRIPTOR_TYPE_SAMPLER; desc_type <= VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT; ++desc_type) {
      m_descriptor_pool_sizes[desc_type].type = static_cast<VkDescriptorType>(desc_type);
      m_descriptor_pool_sizes[desc_type].descriptorCount = m_current_max_descriptor_count * DESCRIPTOR_RATIOS[desc_type];
   }
}

}// namespace triglav::vulkan_backend
