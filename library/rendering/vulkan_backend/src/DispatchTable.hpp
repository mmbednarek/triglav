#pragma once

#include "triglav/Macros.hpp"

#include <vulkan/vulkan.h>

#define TG_VULKAN_GLOBAL_PROCS                  \
   TG_PROC(vkCreateInstance, create_instance)   \
   TG_PROC(vkDestroyInstance, destroy_instance) \
   TG_PROC(vkCreateDevice, create_device)

namespace triglav::vulkan_backend {

struct DispatchTable
{
#define TG_PROC(vulkan_name, name) TG_CONCAT(PFN_, vulkan_name) name;

   TG_VULKAN_GLOBAL_PROCS

#undef TG_PROC
};

bool init_dt();
void clear_dt();

const DispatchTable& vk();

}// namespace triglav::vulkan_backend
