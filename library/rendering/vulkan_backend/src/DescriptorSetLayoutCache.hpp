#pragma once

#include "triglav/Macros.hpp"
#include "triglav/render_core/RenderCore.hpp"

#include <span>
#include <unordered_map>

namespace triglav::vulkan_backend {

using LayoutCreateInfoHash = u64;

class DescriptorSetLayoutCache
{
 public:
   DescriptorSetLayoutCache() = default;
   ~DescriptorSetLayoutCache();

   TG_DELETE_ALL(DescriptorSetLayoutCache)

   render_core::EmptyResult get_layouts(std::span<const VkDescriptorSetLayoutCreateInfo> create_infos,
                                        std::span<VkDescriptorSetLayout> out_layouts);
   render_core::EmptyResult get_layouts(std::span<const render_core::BindingBlockLayout> binding_block_layouts,
                                        std::span<VkDescriptorSetLayout> out_layouts);

 private:
   std::unordered_map<LayoutCreateInfoHash, VkDescriptorSetLayout> m_cache;
};

}// namespace triglav::vulkan_backend
