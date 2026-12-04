#pragma once

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

struct GraphicsJob
{
   VkCommandBuffer command_buffer;
};

}// namespace triglav::vulkan_backend
