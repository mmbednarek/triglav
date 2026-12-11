#include "PipelineCache.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"
#include "Util.hpp"
#include "triglav/asset/ShaderFormat.hpp"

#include "triglav/engine/Engine.hpp"

namespace triglav::vulkan_backend {

namespace {

std::span<const u8> find_spirv_blob(const asset::ShaderData& shader_data)
{
   for (const auto& blob : shader_data.blobs) {
      if (blob.format == asset::BytecodeFormat::SPIRV) {
         return blob.data;
      }
   }
   return {};
}

VkDescriptorType to_descriptor_type(const graphics_api::DescriptorType descriptor_type)
{
   switch (descriptor_type) {
   case graphics_api::DescriptorType::UniformBuffer:
      return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
   case graphics_api::DescriptorType::StorageBuffer:
      return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
   case graphics_api::DescriptorType::Sampler:
      return VK_DESCRIPTOR_TYPE_SAMPLER;
   case graphics_api::DescriptorType::ImageSampler:
      return VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
   case graphics_api::DescriptorType::ImageOnly:
      return VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
   case graphics_api::DescriptorType::StorageImage:
      return VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
   case graphics_api::DescriptorType::AccelerationStructure:
      return VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR;
   }
   return VK_DESCRIPTOR_TYPE_MAX_ENUM;
}

VkPipelineStageFlags to_pipeline_stage_flags(const graphics_api::PipelineStageFlags flags)
{
   VkPipelineStageFlags result{};
   if (flags & graphics_api::PipelineStage::Entrypoint) {
      result |= VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT;
   }
   if (flags & graphics_api::PipelineStage::DrawIndirect) {
      result |= VK_PIPELINE_STAGE_DRAW_INDIRECT_BIT;
   }
   if (flags & graphics_api::PipelineStage::VertexInput) {
      result |= VK_PIPELINE_STAGE_VERTEX_INPUT_BIT;
   }
   if (flags & graphics_api::PipelineStage::VertexShader) {
      result |= VK_PIPELINE_STAGE_VERTEX_SHADER_BIT;
   }
   if (flags & graphics_api::PipelineStage::HullShader) {
      result |= VK_PIPELINE_STAGE_TESSELLATION_CONTROL_SHADER_BIT;
   }
   if (flags & graphics_api::PipelineStage::DomainShader) {
      result |= VK_PIPELINE_STAGE_TESSELLATION_EVALUATION_SHADER_BIT;
   }
   if (flags & graphics_api::PipelineStage::FragmentShader) {
      result |= VK_PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
   }
   if (flags & graphics_api::PipelineStage::EarlyZ) {
      result |= VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT;
   }
   if (flags & graphics_api::PipelineStage::LateZ) {
      result |= VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
   }
   if (flags & graphics_api::PipelineStage::AttachmentOutput) {
      result |= VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
   }
   if (flags & graphics_api::PipelineStage::ComputeShader) {
      result |= VK_PIPELINE_STAGE_COMPUTE_SHADER_BIT;
   }
   if (flags & graphics_api::PipelineStage::RayGenerationShader) {
      result |= VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR;
   }
   if (flags & graphics_api::PipelineStage::MissShader) {
      result |= VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR;
   }
   if (flags & graphics_api::PipelineStage::ClosestHitShader) {
      result |= VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR;
   }
   if (flags & graphics_api::PipelineStage::AnyHitShader) {
      result |= VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR;
   }
   if (flags & graphics_api::PipelineStage::CallableShader) {
      result |= VK_PIPELINE_STAGE_RAY_TRACING_SHADER_BIT_KHR;
   }
   if (flags & graphics_api::PipelineStage::Transfer) {
      result |= VK_PIPELINE_STAGE_TRANSFER_BIT;
   }
   if (flags & graphics_api::PipelineStage::End) {
      result |= VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
   }
   return result;
}

}// namespace

render_core::EmptyResult PipelineCache::get_compute_pipelines(const std::span<const render_core::ComputePipelineState> in_pipelines,
                                                              std::span<VkPipeline> out_pipelines, std::span<VkPipelineLayout> out_layouts)
{
   if (in_pipelines.size() != out_pipelines.size())
      return std::unexpected(render_core::Status::InvalidArgument);

   std::ranges::fill(out_pipelines, nullptr);

   mem_size pipelines_to_compile = 0;
   for (u32 i = 0; i < in_pipelines.size(); ++i) {
      const auto hash = in_pipelines[i].hash();
      if (auto it = m_compute_pipelines.find(hash); it != m_compute_pipelines.end()) {
         out_pipelines[i] = it->second;
         continue;
      }

      ++pipelines_to_compile;
   }
   if (pipelines_to_compile == 0)
      return render_core::OK;


   std::vector<VkShaderModuleCreateInfo> shader_modules(pipelines_to_compile);
   std::vector<VkComputePipelineCreateInfo> pipeline_create_infos(pipelines_to_compile);
   auto info_it = pipeline_create_infos.begin();
   auto shader_it = shader_modules.begin();
   for (u32 i = 0; i < in_pipelines.size(); ++i) {
      if (out_pipelines[i] != nullptr)
         continue;

      if (!in_pipelines[i].compute_shader.has_value())
         return std::unexpected(render_core::Status::ShaderNotFound);

      auto layout = this->get_pipeline_layout(in_pipelines[i].descriptor_state, in_pipelines[i].push_constants);
      if (!layout.has_value())
         return std::unexpected(layout.error());

      if (!out_layouts.empty()) {
         out_layouts[i] = *layout;
      }

      const auto& shader_blob = engine::resource_manager().get(*in_pipelines[i].compute_shader);
      const auto spirv = find_spirv_blob(shader_blob);

      shader_it->sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
      shader_it->pNext = nullptr;
      shader_it->flags = 0;
      shader_it->codeSize = spirv.size();
      shader_it->pCode = reinterpret_cast<const u32*>(spirv.data());

      info_it->sType = VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO;
      info_it->pNext = nullptr;
      info_it->flags = 0;
      info_it->stage.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
      info_it->stage.pNext = &(*shader_it);
      info_it->stage.flags = 0;
      info_it->stage.stage = VK_SHADER_STAGE_COMPUTE_BIT;
      info_it->stage.module = VK_NULL_HANDLE;
      info_it->stage.pName = "main";
      info_it->stage.pSpecializationInfo = nullptr;
      info_it->basePipelineHandle = VK_NULL_HANDLE;
      info_it->basePipelineIndex = 0;
      info_it->layout = *layout;

      ++info_it;
   }

   // TODO: Use pipeline cache
   const VkResult result = vk().create_compute_pipelines(device(), VK_NULL_HANDLE, pipeline_create_infos.size(),
                                                         pipeline_create_infos.data(), alloc_cbs(), out_pipelines.data());
   if (result != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(result));

   return render_core::OK;
}

render_core::Result<VkPipelineLayout>
PipelineCache::get_pipeline_layout(const render_core::DescriptorState& descriptor_state,
                                   const std::span<const render_core::PushConstantDesc> push_constants)
{
   auto hash = 14 * descriptor_state.hash();
   for (const auto& pc : push_constants) {
      hash += 67 * pc.hash();
   }

   if (const auto it = m_pipeline_layouts.find(hash); it != m_pipeline_layouts.end())
      return it->second;

   auto desc_set_layout = this->get_descriptor_set_layout(descriptor_state);
   if (!desc_set_layout.has_value())
      return std::unexpected(desc_set_layout.error());

   std::vector<VkPushConstantRange> pc_ranges(push_constants.size());
   for (u32 i = 0; i < push_constants.size(); ++i) {
      pc_ranges[i].size = push_constants[i].size;
      pc_ranges[i].offset = 0;
      pc_ranges[i].stageFlags = to_pipeline_stage_flags(push_constants[i].flags);
   }

   VkPipelineLayoutCreateInfo create_info{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
   create_info.setLayoutCount = 1;
   create_info.pSetLayouts = &desc_set_layout.value();
   create_info.pushConstantRangeCount = push_constants.size();
   create_info.pPushConstantRanges = pc_ranges.data();

   VkPipelineLayout layout;
   const VkResult result = vk().create_pipeline_layout(device(), &create_info, alloc_cbs(), &layout);
   if (result != VK_SUCCESS)
      return std::unexpected(map_vulkan_result((result)));

   m_pipeline_layouts[hash] = layout;

   return layout;
}

render_core::Result<VkDescriptorSetLayout> PipelineCache::get_descriptor_set_layout(const render_core::DescriptorState& descriptor_state)
{
   const auto hash = descriptor_state.hash();
   if (const auto it = m_descriptor_set_layouts.find(hash); it != m_descriptor_set_layouts.end())
      return it->second;

   std::vector<VkDescriptorSetLayoutBinding> bindings(descriptor_state.descriptor_count);
   for (u32 i = 0; i < descriptor_state.descriptor_count; ++i) {
      bindings[i].binding = i;
      bindings[i].descriptorType = to_descriptor_type(descriptor_state.descriptors[i].descriptor_type);
      bindings[i].descriptorCount = descriptor_state.descriptors[i].descriptor_count;
      bindings[i].stageFlags = to_pipeline_stage_flags(descriptor_state.descriptors[i].pipeline_stages);
   }

   VkDescriptorSetLayoutCreateInfo create_info{VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO};
   create_info.bindingCount = descriptor_state.descriptor_count;
   create_info.pBindings = bindings.data();

   VkDescriptorSetLayout layout;
   const VkResult result = vk().create_descriptor_set_layout(device(), &create_info, alloc_cbs(), &layout);
   if (result != VK_SUCCESS)
      return std::unexpected(map_vulkan_result((result)));

   m_descriptor_set_layouts[hash] = layout;
   return layout;
}

}// namespace triglav::vulkan_backend
