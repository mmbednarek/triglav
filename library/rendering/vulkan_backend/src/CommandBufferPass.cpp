#include "CommandBufferPass.hpp"

#include "DispatchTable.hpp"

namespace triglav::vulkan_backend {

void CommandBufferPass::translate_copy_buffer(const render_core::CopyBufferNode& node) const
{
   const auto& src_buffer = m_pending_graph.buffer(node.source_buffer);
   const auto& dst_buffer = m_pending_graph.buffer(node.dest_buffer);

   VkBufferCopy region{
      .srcOffset = 0,
      .dstOffset = 0,
      .size = std::min(src_buffer.size, dst_buffer.size),
   };
   vk().cmd_copy_buffer(m_cmd_buffer, src_buffer.handle, dst_buffer.handle, 1, &region);
}

void CommandBufferPass::translate_compute_pass(const render_core::ComputePassNode& node) const
{
   render_core::ComputePipelineState pipeline_state;
   pipeline_state.compute_shader = node.pass.shader;
   // vk().cmd_bind_pipeline();
   vk().cmd_dispatch(m_cmd_buffer, node.pass.dispatch_dims.x, node.pass.dispatch_dims.y, node.pass.dispatch_dims.z);
}

}// namespace triglav::vulkan_backend
