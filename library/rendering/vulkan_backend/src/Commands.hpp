#pragma once

#include <vulkan/vulkan.h>

namespace triglav::render_core::detail::cmd {

struct Vulkan_BindPipeline
{
   VkPipelineBindPoint bind_point;
   VkPipeline pipeline;
};

}// namespace triglav::render_core::detail::cmd
