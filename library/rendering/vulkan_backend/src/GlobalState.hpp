#pragma once

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

struct GlobalState
{
   VkInstance instance;

   static GlobalState& the();
};

}// namespace triglav::vulkan_backend
