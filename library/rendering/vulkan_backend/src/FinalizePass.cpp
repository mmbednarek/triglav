#include "FinalizePass.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "vulkan/vulkan_core.h"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

FinalizePass::FinalizePass(render_core::CompilationContext& context, const VkCommandBuffer cmd_buffer) :
    m_context(context),
    m_cmd_buffer(cmd_buffer)
{
}

void FinalizePass::visit(render_core::CommandHeader* /*position*/, const render_core::detail::cmd::Dispatch& dispatch) const
{
   vk().cmd_dispatch(m_cmd_buffer, dispatch.dims.x, dispatch.dims.y, dispatch.dims.z);
}

void FinalizePass::visit(render_core::CommandHeader* /*position*/, const render_core::detail::cmd::CopyBuffer& copy_buffer) const
{
   VkBufferCopy region{};
   region.srcOffset = 0;
   region.dstOffset = 0;
   region.size = 16 * sizeof(u32);// TODO: Fetch buffer size

   vk().cmd_copy_buffer(m_cmd_buffer, this->get_buffer(std::get<Name>(copy_buffer.src_buffer)),
                        this->get_buffer(std::get<Name>(copy_buffer.dst_buffer)), 1, &region);
}

void FinalizePass::visit(render_core::CommandHeader* /*position*/,
                         const render_core::detail::cmd::BindComputePipeline& bind_compute_pipeline)
{
   std::array<VkPipeline, 1> out_pipelines{};
   std::array<VkPipelineLayout, 1> out_pipeline_layouts{};
   const auto result = gs().pipeline_cache->get_compute_pipelines({&bind_compute_pipeline.pso, 1}, out_pipelines, out_pipeline_layouts);
   assert(result.has_value());

   m_active_pipeline_bind_point = VK_PIPELINE_BIND_POINT_COMPUTE;
   m_active_pipeline_layout = out_pipeline_layouts[0];

   vk().cmd_bind_pipeline(m_cmd_buffer, VK_PIPELINE_BIND_POINT_COMPUTE, out_pipelines[0]);
}

void FinalizePass::visit(render_core::CommandHeader* /*position*/,
                         const render_core::detail::cmd::BindBindingBlock& bind_binding_block) const
{
   assert(m_active_pipeline_bind_point < VK_PIPELINE_BIND_POINT_MAX_ENUM);
   assert(m_active_pipeline_layout != nullptr);

   VkDescriptorSet desc_set = std::bit_cast<VkDescriptorSet>(bind_binding_block.block);
   vk().cmd_bind_descriptor_sets(m_cmd_buffer, m_active_pipeline_bind_point, m_active_pipeline_layout, 0, 1, &desc_set, 0, nullptr);
}

void FinalizePass::visit(render_core::CommandHeader* /*position*/, const cmd::VulkanBufferMemoryBarrier& buffer_memory_barrier) const
{
   VkDependencyInfo dependency_info{VK_STRUCTURE_TYPE_DEPENDENCY_INFO};
   dependency_info.pBufferMemoryBarriers = &buffer_memory_barrier.barrier;
   dependency_info.bufferMemoryBarrierCount = 1;
   vk().cmd_pipeline_barrier_2(m_cmd_buffer, &dependency_info);
}

void FinalizePass::run()
{
   auto* current = m_context.cmd_list.head();
   while (current != nullptr) {
      render_core::visit_command(*this, current);
      current = current->next;
   }
}

VkBuffer FinalizePass::get_buffer(Name name) const
{
   auto buffer = m_context.imported_buffers[name];
   return std::bit_cast<VkBuffer>(buffer.address);
}

}// namespace triglav::vulkan_backend