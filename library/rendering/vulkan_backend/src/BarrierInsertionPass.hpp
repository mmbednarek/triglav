#pragma once

#include "triglav/Int.hpp"
#include "triglav/render_core/CommandList.hpp"
#include "triglav/render_core/JobBuilder.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

struct BufferState
{
   VkPipelineStageFlags stage_flags;
   VkAccessFlags access;
   u32 queue_family_index;
   render_core::CommandHeader* state_position;
};

class BarrierInsertionPass
{
 public:
   using RetType = void;

   BarrierInsertionPass(render_core::CompilationContext& context);

   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::Dispatch& dispatch) const;
   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::CopyBuffer& copy_buffer) const;
   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::BindComputePipeline& bind_compute_pipeline);
   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::BindBindingBlock& bind_binding_block) const;

   void run();

 private:
   [[nodiscard]] VkBuffer get_buffer(Name name) const;

   render_core::CompilationContext& m_context;
};

}// namespace triglav::vulkan_backend
