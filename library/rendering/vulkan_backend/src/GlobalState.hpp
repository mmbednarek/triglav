#pragma once

#include "DescriptorAllocator.hpp"
#include "DescriptorSetLayoutCache.hpp"
#include "Device.hpp"
#include "PipelineCache.hpp"
#include "QueueManager.hpp"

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
   desktop::VulkanProcedures desktop_procs;
   std::unique_ptr<Device> device;
   VmaVulkanFunctions vma_vulkan_functions;
   VmaAllocator vma_allocator;
   std::unique_ptr<QueueManager> queue_manager;
   std::unique_ptr<PipelineCache> pipeline_cache;
   std::unique_ptr<DescriptorSetLayoutCache> descriptor_set_layout_cache;
   std::unique_ptr<DescriptorAllocator> general_descriptor_allocator;

   u32 present_queue_index = INVALID_QUEUE_ID;
   u32 graphics_queue_index = INVALID_QUEUE_ID;
   u32 transfer_queue_index = INVALID_QUEUE_ID;
};

GlobalState& gs();
VkDevice device();
VkPhysicalDevice phys_device();

}// namespace triglav::vulkan_backend
