#include "DescriptorSetLayoutCache.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"

#include "src/Util.hpp"
#include "triglav/Hashing.hpp"
#include "triglav/Int.hpp"

#include <expected>
#include <vulkan/vulkan_core.h>

namespace triglav::vulkan_backend {

namespace {

constexpr u64 handle_to_u64(VkSampler sampler)
{
   return reinterpret_cast<u64>(sampler);
}

}// namespace

LayoutCreateInfoHash hash_layout(const VkDescriptorSetLayoutCreateInfo& layout)
{
   HashState h;

   h.combine(static_cast<uint64_t>(layout.sType));
   h.combine(static_cast<uint64_t>(layout.flags));
   h.combine(static_cast<uint64_t>(layout.bindingCount));

   if (layout.bindingCount > 0 && layout.pBindings != nullptr) {
      std::vector<VkDescriptorSetLayoutBinding> sorted(layout.pBindings, layout.pBindings + layout.bindingCount);

      std::sort(sorted.begin(), sorted.end(),
                [](const VkDescriptorSetLayoutBinding& a, const VkDescriptorSetLayoutBinding& b) { return a.binding < b.binding; });

      for (const auto& b : sorted) {
         h.combine(static_cast<uint64_t>(b.binding));
         h.combine(static_cast<uint64_t>(b.descriptorType));
         h.combine(static_cast<uint64_t>(b.descriptorCount));
         h.combine(static_cast<uint64_t>(b.stageFlags));

         const bool has_immutable = (b.pImmutableSamplers != nullptr) && (b.descriptorCount > 0);
         h.combine(has_immutable ? 1ULL : 0ULL);

         if (has_immutable) {
            for (uint32_t i = 0; i < b.descriptorCount; ++i) {
               h.combine(handle_to_u64(b.pImmutableSamplers[i]));
            }
         }
      }
   }

   return h.get();
}

DescriptorSetLayoutCache::~DescriptorSetLayoutCache()
{
   for (const auto& [key, layout] : m_cache) {
      vk().destroy_descriptor_set_layout(device(), layout, alloc_cbs());
   }
   m_cache.clear();
}

render_core::EmptyResult DescriptorSetLayoutCache::get_layouts(const std::span<const VkDescriptorSetLayoutCreateInfo> create_infos,
                                                               const std::span<VkDescriptorSetLayout> out_layouts)
{
   if (create_infos.size() != out_layouts.size())
      return std::unexpected(render_core::Status::InvalidArgument);

   for (u32 i = 0; i < create_infos.size(); ++i) {
      auto hash = hash_layout(create_infos[i]);
      if (auto it = m_cache.find(hash); it != m_cache.end()) {
         out_layouts[i] = it->second;
         continue;
      }

      VkDescriptorSetLayout layout;
      VkResult result = vk().create_descriptor_set_layout(device(), &create_infos[i], alloc_cbs(), &layout);
      if (result != VK_SUCCESS)
         return std::unexpected(map_vulkan_result(result));

      m_cache[hash] = layout;
      out_layouts[i] = layout;
   }

   return render_core::OK;
}

render_core::EmptyResult DescriptorSetLayoutCache::get_layouts(const std::span<const render_core::BindingBlockLayout> binding_block_layouts,
                                                               const std::span<VkDescriptorSetLayout> out_layouts)
{
   if (binding_block_layouts.size() != out_layouts.size())
      return std::unexpected(render_core::Status::InvalidArgument);

   std::vector<VkDescriptorSetLayoutBinding> bindings;
   for (u32 layout_id = 0; layout_id < binding_block_layouts.size(); ++layout_id) {
      const auto& block_layout = binding_block_layouts[layout_id];
      for (u32 i = 0; i < block_layout.bindings.size(); ++i) {
         auto& in_binding = block_layout.bindings[i];

         VkDescriptorSetLayoutBinding out_binding;
         out_binding.binding = i;
         out_binding.descriptorType = map_descriptor_type(in_binding.type, in_binding.access);
         out_binding.descriptorCount = in_binding.count;
         out_binding.stageFlags = map_shader_stage_flags(in_binding.shader_stages);

         bindings.push_back(out_binding);
      }
   }

   std::vector<VkDescriptorSetLayoutCreateInfo> infos(binding_block_layouts.size());
   u32 binding_offset = 0;
   for (u32 layout_id = 0; layout_id < binding_block_layouts.size(); ++layout_id) {
      auto& block = binding_block_layouts[layout_id];
      auto& info = infos[layout_id];

      info.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO;
      info.bindingCount = block.bindings.size();
      info.pBindings = bindings.data() + binding_offset;

      binding_offset += block.bindings.size();
   }

   return this->get_layouts(infos, out_layouts);
}

}// namespace triglav::vulkan_backend
