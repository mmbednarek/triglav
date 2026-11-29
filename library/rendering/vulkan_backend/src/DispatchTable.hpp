#pragma once

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

struct DispatchTable
{
   PFN_vkCreateInstance create_instance;
   PFN_vkDestroyInstance destroy_instance;
   PFN_vkCreateDevice create_device;
};

void init_dt();
const DispatchTable& vk();

}// namespace triglav::vulkan_backend
