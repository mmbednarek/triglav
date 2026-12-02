#pragma once

#include "Device.hpp"

#include "triglav/Int.hpp"
#include "triglav/desktop/VulkanSurface.hpp"
#include "triglav/os/DynLibrary.hpp"

#include <memory>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

class Device;

static constexpr u32 INVALID_QUEUE_ID = ~0u;

struct GlobalState
{
   os::LibraryHandle vulkan_handle;
   VkInstance instance;
   VkDebugUtilsMessengerEXT debug_messenger;
   VkPhysicalDevice physical_device;
   desktop::VulkanProcedures desktop_procs;
   VkDevice device;
   VmaVulkanFunctions vma_vulkan_funcions;
   VmaAllocator vma_allocator;

   u32 present_queue_index = INVALID_QUEUE_ID;

   // std::unique_ptr<Device> device;

   static GlobalState& the();
};

GlobalState& gs();

}// namespace triglav::vulkan_backend
