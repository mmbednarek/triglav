#pragma once

#include "triglav/Int.hpp"
#include "triglav/render_core/CommandList.hpp"
#include "triglav/render_core/IDevice.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

struct BufferState
{
   VkPipelineStageFlags2 stage_flags;
   VkAccessFlags2 access;
   u32 queue_family_index;
   render_core::CommandHeader* state_position;
};

class BarrierInsertionPass
{
 public:
   using RetType = void;

   BarrierInsertionPass(render_core::CompilationContext& context);

   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::CopyBuffer& copy_buffer);
   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::BindBindingBlock& bind_binding_block);

   void run();

 private:
   void update_buffer_state(Name buffer_name, const BufferState& buffer_state);
   [[nodiscard]] VkBuffer get_buffer(Name name) const;

   render_core::CompilationContext& m_context;
   std::map<Name, BufferState> m_buffer_state;
};

}// namespace triglav::vulkan_backend
