#include "FinalizePass.hpp"

#include "DispatchTable.hpp"

namespace triglav::vulkan_backend {

FinalizePass::FinalizePass(render_core::CommandList& command_list, const VkCommandBuffer cmd_buffer) :
    m_command_list(command_list),
    m_cmd_buffer(cmd_buffer)
{
}

void FinalizePass::visit(render_core::CommandHeader* /*position*/, const render_core::detail::cmd::Dispatch& dispatch) const
{
   vk().cmd_dispatch(m_cmd_buffer, dispatch.dims.x, dispatch.dims.y, dispatch.dims.z);
}

void FinalizePass::visit(render_core::CommandHeader* /*position*/, const render_core::detail::cmd::CopyBuffer& /*dispatch*/) const
{
   // vk().cmd_copy_buffer(m_cmd_buffer, std::get<Name>(dispatch.src_buffer), std::get<Name>(dispatch.dst_buffer));
}

void FinalizePass::run()
{
   auto* current = m_command_list.head();
   while (current != nullptr) {
      render_core::visit_command(*this, current);
      current = current->next;
   }
}

}// namespace triglav::vulkan_backend