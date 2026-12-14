#include "PipelineCache.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"
#include "Util.hpp"
#include "triglav/Hashing.hpp"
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

render_core::PipelineHash hash_block_layout(const render_core::BindingBlockLayout& block_layout)
{
   HashState h;

   h.combine(block_layout.name);
   for (const auto& binding : block_layout.bindings) {
      h.combine(binding.count);
      h.combine(binding.name);
      h.combine(static_cast<u64>(binding.type));
      h.combine(static_cast<u64>(binding.access));
      h.combine(static_cast<u64>(binding.shader_stages.value));
   }

   return h.get();
}

render_core::PipelineHash hash_pipeline_layout(const std::span<const render_core::BindingBlockLayout> layouts)
{
   HashState h;

   for (const auto& layout : layouts) {
      h.combine(layout.name);
      h.combine(hash_block_layout(layout));
   }

   return h.get();
}

}// namespace

PipelineCache::~PipelineCache()
{
   for (const auto& [key, pipeline] : m_compute_pipelines) {
      vk().destroy_pipeline(device(), pipeline, alloc_cbs());
   }
   for (const auto& [key, pipeline] : m_graphic_pipelines) {
      vk().destroy_pipeline(device(), pipeline, alloc_cbs());
   }
   for (const auto& [key, layout] : m_pipeline_layouts) {
      vk().destroy_pipeline_layout(device(), layout, alloc_cbs());
   }
}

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

      const auto& in_pipeline = in_pipelines[i];

      if (!in_pipelines[i].compute_shader.has_value())
         return std::unexpected(render_core::Status::ShaderNotFound);

      const auto& shader_blob = engine::resource_manager().get(*in_pipelines[i].compute_shader);

      auto layout = this->get_pipeline_layouts(in_pipeline.binding_blocks);
      if (!layout.has_value())
         return std::unexpected(layout.error());

      if (!out_layouts.empty()) {
         out_layouts[i] = *layout;
      }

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

   // TODO: Use file pipeline cache
   const VkResult result = vk().create_compute_pipelines(device(), VK_NULL_HANDLE, pipeline_create_infos.size(),
                                                         pipeline_create_infos.data(), alloc_cbs(), out_pipelines.data());
   if (result != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(result));

   return render_core::OK;
}


render_core::Result<VkPipelineLayout> PipelineCache::get_pipeline_layouts(const std::span<const render_core::BindingBlockLayout> in_layouts)
{
   const auto hash = hash_pipeline_layout(in_layouts);
   if (const auto it = m_pipeline_layouts.find(hash); it != m_pipeline_layouts.end()) {
      return it->second;
   }

   std::vector<VkDescriptorSetLayout> set_layouts(in_layouts.size());
   const auto res = gs().descriptor_set_layout_cache->get_layouts(in_layouts, set_layouts);
   if (!res.has_value()) {
      return std::unexpected(res.error());
   }

   VkPipelineLayoutCreateInfo create_info{VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
   create_info.setLayoutCount = set_layouts.size();
   create_info.pSetLayouts = set_layouts.data();
   create_info.pushConstantRangeCount = 0;
   create_info.pPushConstantRanges = nullptr;

   VkPipelineLayout layout;
   const VkResult result = vk().create_pipeline_layout(device(), &create_info, alloc_cbs(), &layout);
   if (result != VK_SUCCESS)
      return std::unexpected(map_vulkan_result((result)));

   m_pipeline_layouts[hash] = layout;

   return layout;
}

}// namespace triglav::vulkan_backend
