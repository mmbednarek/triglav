#pragma once

#include "triglav/render_core/CommandList.hpp"
#include "triglav/render_core/RenderCore.hpp"
#include "triglav/render_core/detail/Commands.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

class FinalizePass
{
 public:
   using RetType = void;

   FinalizePass(render_core::CommandList& command_list, VkCommandBuffer cmd_buffer);

   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::Dispatch& dispatch) const;
   void visit(render_core::CommandHeader* position, const render_core::detail::cmd::CopyBuffer& dispatch) const;

   void run();

 private:
   render_core::CommandList& m_command_list;
   VkCommandBuffer m_cmd_buffer;
};

}// namespace triglav::vulkan_backend
