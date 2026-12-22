#include "BarrierInsertionPass.hpp"

#include "Commands.hpp"
#include "GlobalState.hpp"
#include "triglav/render_core/RenderCore.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

BarrierInsertionPass::BarrierInsertionPass(render_core::CompilationContext& context) :
    m_context(context)
{
}

void BarrierInsertionPass::visit(render_core::CommandHeader* position, const render_core::detail::cmd::CopyBuffer& copy_buffer)
{
   BufferState src_state{
      .stage_flags = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
      .access = VK_ACCESS_2_TRANSFER_READ_BIT,
      .queue_family_index = gs().graphics_queue_index,
      .state_position = position,

   };
   this->update_buffer_state(std::get<Name>(copy_buffer.src_buffer), src_state);

   BufferState dst_state{
      .stage_flags = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
      .access = VK_ACCESS_2_TRANSFER_WRITE_BIT,
      .queue_family_index = gs().graphics_queue_index,
      .state_position = position,

   };
   this->update_buffer_state(std::get<Name>(copy_buffer.dst_buffer), dst_state);
}

void BarrierInsertionPass::visit(render_core::CommandHeader* /*position*/,
                                 const render_core::detail::cmd::BindBindingBlock& /*bind_binding_block*/)
{
   // auto info = gs().device->get_binding_block_create_info(bind_binding_block.block);
   // if (!info.has_value())
   //    return;
   //
   // const render_core::BindingBlockCreateInfo& create_info = **info;
   //
   // for (u32 i = 0; i < create_info.resource_list.size(); ++i) {
   //    const auto& res = create_info.resource_list[i];
   //    const auto& binding = create_info.layout.bindings[i];
   // }
}

void BarrierInsertionPass::run()
{
   auto* current = m_context.cmd_list.head();
   while (current != nullptr) {
      visit_vulkan_command(*this, current);
      current = current->next;
   }
}

void BarrierInsertionPass::update_buffer_state(Name buffer_name, const BufferState& buffer_state)
{
   auto it = m_buffer_state.find(buffer_name);
   if (it == m_buffer_state.end()) {
      m_buffer_state[buffer_name] = buffer_state;
      return;
   }

   VkBufferMemoryBarrier2 mem_barrier{VK_STRUCTURE_TYPE_BUFFER_MEMORY_BARRIER_2};
   mem_barrier.buffer = this->get_buffer(buffer_name);
   mem_barrier.srcAccessMask = it->second.access;
   mem_barrier.srcStageMask = it->second.stage_flags;
   mem_barrier.srcQueueFamilyIndex = it->second.queue_family_index;
   mem_barrier.dstAccessMask = buffer_state.access;
   mem_barrier.srcStageMask = buffer_state.stage_flags;
   mem_barrier.srcQueueFamilyIndex = buffer_state.queue_family_index;
   mem_barrier.offset = 0;
   mem_barrier.size = VK_WHOLE_SIZE;

   m_context.cmd_list.insert_before<cmd::VulkanBufferMemoryBarrier>(buffer_state.state_position, {mem_barrier});
   m_buffer_state[buffer_name] = buffer_state;
}

[[nodiscard]] VkBuffer BarrierInsertionPass::get_buffer(Name name) const
{
   auto buffer = m_context.imported_buffers[name];
   return std::bit_cast<VkBuffer>(buffer.address);
}


}// namespace triglav::vulkan_backend
