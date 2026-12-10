#include "DescriptorSetLayoutCache.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"

#include "src/Util.hpp"
#include "triglav/Int.hpp"

#include <expected>
#include <vulkan/vulkan_core.h>

namespace triglav::vulkan_backend {

namespace {

constexpr u64 mix64(u64 x)
{
   x += 0x9e3779b97f4a7c15ULL;
   x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
   x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
   return x ^ (x >> 31);
}

constexpr void hash_combine(u64& seed, u64 value)
{
   seed ^= mix64(value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2));
}

constexpr u64 handle_to_u64(VkSampler sampler)
{
   return reinterpret_cast<u64>(sampler);
}

}// namespace

LayoutCreateInfoHash hash_layout(const VkDescriptorSetLayoutCreateInfo& layout)
{
   uint64_t h = 0xcbf29ce484222325ULL;

   hash_combine(h, static_cast<uint64_t>(layout.sType));
   hash_combine(h, static_cast<uint64_t>(layout.flags));
   hash_combine(h, static_cast<uint64_t>(layout.bindingCount));

   if (layout.bindingCount > 0 && layout.pBindings != nullptr) {
      std::vector<VkDescriptorSetLayoutBinding> sorted(layout.pBindings, layout.pBindings + layout.bindingCount);

      std::sort(sorted.begin(), sorted.end(),
                [](const VkDescriptorSetLayoutBinding& a, const VkDescriptorSetLayoutBinding& b) { return a.binding < b.binding; });

      for (const auto& b : sorted) {
         hash_combine(h, static_cast<uint64_t>(b.binding));
         hash_combine(h, static_cast<uint64_t>(b.descriptorType));
         hash_combine(h, static_cast<uint64_t>(b.descriptorCount));
         hash_combine(h, static_cast<uint64_t>(b.stageFlags));

         const bool has_immutable = (b.pImmutableSamplers != nullptr) && (b.descriptorCount > 0);
         hash_combine(h, has_immutable ? 1ULL : 0ULL);

         if (has_immutable) {
            for (uint32_t i = 0; i < b.descriptorCount; ++i) {
               hash_combine(h, handle_to_u64(b.pImmutableSamplers[i]));
            }
         }
      }
   }

   return h;
}

DescriptorSetLayoutCache::~DescriptorSetLayoutCache()
{
   for (const auto& [key, layout] : m_cache) {
      vk().destroy_descriptor_set_layout(device(), layout, alloc_cbs());
   }
   m_cache.clear();
}

render_core::EmptyResult DescriptorSetLayoutCache::get_layouts(std::span<const VkDescriptorSetLayoutCreateInfo> create_infos,
                                                               std::span<VkDescriptorSetLayout> out_layouts)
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

}// namespace triglav::vulkan_backend
