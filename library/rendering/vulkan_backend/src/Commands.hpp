#pragma once

#include "triglav/render_core/CommandList.hpp"
#include "triglav/render_core/detail/Commands.hpp"
#include "vulkan/vulkan_core.h"
#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

namespace cmd {

struct VulkanBufferMemoryBarrier
{
   static constexpr render_core::detail::CommandID ID = render_core::detail::CommandID::VulkanBufferMemoryBarrier;

   VkBufferMemoryBarrier2 barrier;
};

}// namespace cmd

template<typename TVisitor>
TVisitor::RetType visit_vulkan_command(TVisitor& visitor, render_core::CommandList::Node* node)
{
#define TG_CMD(name)                                                                                                         \
   if constexpr (render_core::VisitorOf<TVisitor, render_core::detail::cmd::name>) {                                         \
      if (node->id == render_core::detail::CommandID::name) {                                                                \
         return visitor.visit(node, reinterpret_cast<render_core::Command<render_core::detail::cmd::name>*>(node)->payload); \
      }                                                                                                                      \
   }
   TG_RENDER_COMMAND_LIST
#undef TG_CMD
   if constexpr (render_core::VisitorOf<TVisitor, cmd::VulkanBufferMemoryBarrier>) {
      if (node->id == render_core::detail::CommandID::VulkanBufferMemoryBarrier) {
         return visitor.visit(node, reinterpret_cast<render_core::Command<cmd::VulkanBufferMemoryBarrier>*>(node)->payload);
      }
   }
}

}// namespace triglav::vulkan_backend
