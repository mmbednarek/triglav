#include "FinalizePass.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"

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
   region.size = VK_WHOLE_SIZE;

   vk().cmd_copy_buffer(m_cmd_buffer, this->get_buffer(std::get<Name>(copy_buffer.src_buffer)),
                        this->get_buffer(std::get<Name>(copy_buffer.dst_buffer)), 1, &region);
}

void FinalizePass::visit(render_core::CommandHeader* /*position*/,
                         const render_core::detail::cmd::BindComputePipeline& bind_compute_pipeline) const
{
   std::array<VkPipeline, 1> out_pipelines{};
   const auto result = gs().pipeline_cache->get_compute_pipelines({&bind_compute_pipeline.pso, 1}, out_pipelines);
   assert(result.has_value());

   vk().cmd_bind_pipeline(m_cmd_buffer, VK_PIPELINE_BIND_POINT_COMPUTE, out_pipelines[0]);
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