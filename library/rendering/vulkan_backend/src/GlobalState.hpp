#pragma once

#include "triglav/os/DynLibrary.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

struct GlobalState
{
   os::LibraryHandle vulkan_handle;
   VkInstance instance;

   static GlobalState& the();
};

}// namespace triglav::vulkan_backend
