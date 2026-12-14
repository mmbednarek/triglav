#pragma once

#include "triglav/Macros.hpp"
#include "triglav/render_core/RenderCore.hpp"
#include "vulkan/vulkan_core.h"

namespace triglav::vulkan_backend {

constexpr u32 DESCRIPTOR_TYPE_COUNT = 11;

class DescriptorAllocator
{
 public:
   DescriptorAllocator() = default;
   ~DescriptorAllocator();

   TG_DELETE_ALL(DescriptorAllocator)

   render_core::EmptyResult allocate_descriptor_sets(std::span<const VkDescriptorSetLayoutCreateInfo> layout_create_infos,
                                                     std::span<VkDescriptorSet> out_sets);
   render_core::EmptyResult allocate_descriptor_sets(std::span<const render_core::BindingBlockLayout> block_layouts,
                                                     std::span<VkDescriptorSet> out_sets);
   void reset();

 private:
   render_core::Result<VkDescriptorPool> acquire_pool();
   void update_descriptor_sizes();

   std::vector<VkDescriptorPool> m_free_pools;
   std::vector<VkDescriptorPool> m_used_pools;
   VkDescriptorPool m_active_pool = nullptr;
   u32 m_current_max_descriptor_count = 8;
   std::array<VkDescriptorPoolSize, DESCRIPTOR_TYPE_COUNT> m_descriptor_pool_sizes{};
};

}// namespace triglav::vulkan_backend
