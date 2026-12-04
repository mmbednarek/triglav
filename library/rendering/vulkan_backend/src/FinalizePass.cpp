#include "FinalizePass.hpp"

#include "DispatchTable.hpp"
#include "vulkan/vulkan_core.h"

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

void FinalizePass::visit(render_core::CommandHeader* /*position*/, const render_core::detail::cmd::CopyBuffer& dispatch) const
{
   VkBufferCopy region{};
   region.srcOffset = 0;
   region.dstOffset = 0;
   region.size = VK_WHOLE_SIZE;

   vk().cmd_copy_buffer(m_cmd_buffer, this->get_buffer(std::get<Name>(dispatch.src_buffer)),
                        this->get_buffer(std::get<Name>(dispatch.dst_buffer)), 1, &region);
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