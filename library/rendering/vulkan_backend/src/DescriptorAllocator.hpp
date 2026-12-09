#pragma once

#include "triglav/render_core/RenderCore.hpp"

namespace triglav::vulkan_backend {

class DescriptorAllocator
{
 public:
   DescriptorAllocator();

   render_core::EmptyResult allocate_descriptor_sets(DescriptorAllocator descriptor_sets, std::span<VkDescriptorSet> out_sets);

 private:
   std::vector<VkDescriptorPool> m_pools;
};

}// namespace triglav::vulkan_backend
