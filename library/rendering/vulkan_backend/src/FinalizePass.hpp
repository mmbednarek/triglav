#pragma once

#include "Commands.hpp"

#include "triglav/render_core/CommandList.hpp"
#include "triglav/render_core/CompilationContext.hpp"
#include "triglav/render_core/detail/Commands.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

class FinalizePass
{
 public:
   using RetType = void;

   FinalizePass(render_core::CompilationContext& context, VkCommandBuffer cmd_buffer);

   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::Dispatch& dispatch) const;
   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::CopyBuffer& copy_buffer) const;
   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::BindComputePipeline& bind_compute_pipeline);
   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::BindBindingBlock& bind_binding_block) const;
   void visit(render_core::CommandHeader* position, const cmd::VulkanBufferMemoryBarrier& buffer_memory_barrier) const;

   void run();

 private:
   [[nodiscard]] VkBuffer get_buffer(Name name) const;

   render_core::CompilationContext& m_context;
   VkCommandBuffer m_cmd_buffer;
   VkPipelineLayout m_active_pipeline_layout = nullptr;
   VkPipelineBindPoint m_active_pipeline_bind_point = VK_PIPELINE_BIND_POINT_MAX_ENUM;
};

}// namespace triglav::vulkan_backend
