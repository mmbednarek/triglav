#pragma once

#include "triglav/asset/ShaderFormat.hpp"
#include "triglav/render_core/RenderCore.hpp"

#include <map>
#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

class PipelineCache
{
 public:
   render_core::EmptyResult get_compute_pipelines(std::span<const render_core::ComputePipelineState> in_pipelines,
                                                  std::span<VkPipeline> out_pipelines, std::span<VkPipelineLayout> out_layouts);
   render_core::Result<VkPipelineLayout> get_pipeline_layouts(std::span<const render_core::BindingBlockLayout> in_layouts);

 private:
   std::map<render_core::PipelineHash, VkPipeline> m_graphic_pipelines;
   std::map<render_core::PipelineHash, VkPipeline> m_compute_pipelines;
   std::map<render_core::PipelineHash, VkPipelineLayout> m_pipeline_layouts;
   // std::map<render_core::PipelineHash, VkDescriptorSetLayout> m_descriptor_set_layouts;
};

}// namespace triglav::vulkan_backend
