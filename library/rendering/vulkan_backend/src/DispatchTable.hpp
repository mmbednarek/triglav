#pragma once

#include "triglav/Macros.hpp"
#include "vulkan/vulkan_core.h"

#include <vulkan/vulkan.h>

#define TG_VULKAN_GLOBAL_PROCS                  \
   TG_PROC(vkCreateInstance, create_instance)   \
   TG_PROC(vkDestroyInstance, destroy_instance) \
   TG_PROC(vkGetInstanceProcAddr, get_instance_proc_addr)

#define TG_VULKAN_INSTANCE_PROCS                                                                  \
   TG_PROC(vkEnumeratePhysicalDevices, enumerate_physical_devices)                                \
   TG_PROC(vkGetPhysicalDeviceProperties, get_physical_device_properties)                         \
   TG_PROC(vkGetPhysicalDeviceMemoryProperties, get_physical_device_memory_properties)            \
   TG_PROC(vkGetPhysicalDeviceProperties2, get_physical_device_properties2)                       \
   TG_PROC(vkGetPhysicalDeviceQueueFamilyProperties, get_physical_device_queue_family_properties) \
   TG_PROC(vkGetPhysicalDeviceSurfaceSupportKHR, get_physical_device_surface_support_khr)         \
   TG_PROC(vkEnumerateDeviceExtensionProperties, enumerate_device_extension_properties)           \
   TG_PROC(vkCreateDebugUtilsMessengerEXT, create_debug_utils_messenger_ext)                      \
   TG_PROC(vkDestroyDebugUtilsMessengerEXT, destroy_debug_utils_messenger_ext)                    \
   TG_PROC(vkDestroySurfaceKHR, destroy_surface_khr)                                              \
   TG_PROC(vkCreateDevice, create_device)                                                         \
   TG_PROC(vkDestroyDevice, destroy_device)                                                       \
   TG_PROC(vkGetDeviceProcAddr, get_device_proc_addr)

#define TG_VULKAN_DEVICE_PROCS                                              \
   TG_PROC(vkAllocateMemory, allocate_memory)                               \
   TG_PROC(vkFreeMemory, free_memory)                                       \
   TG_PROC(vkMapMemory, map_memory)                                         \
   TG_PROC(vkUnmapMemory, unmap_memory)                                     \
   TG_PROC(vkFlushMappedMemoryRanges, flush_mapped_memory_ranges)           \
   TG_PROC(vkInvalidateMappedMemoryRanges, invalidate_mapped_memory_ranges) \
   TG_PROC(vkBindBufferMemory, bind_buffer_memory)                          \
   TG_PROC(vkBindImageMemory, bind_image_memory)                            \
   TG_PROC(vkGetBufferMemoryRequirements, get_buffer_memory_requirements)   \
   TG_PROC(vkGetImageMemoryRequirements, get_image_memory_requirements)     \
   TG_PROC(vkCreateBuffer, create_buffer)                                   \
   TG_PROC(vkDestroyBuffer, destroy_buffer)                                 \
   TG_PROC(vkCreateImage, create_image)                                     \
   TG_PROC(vkDestroyImage, destroy_image)                                   \
   TG_PROC(vkCreateCommandPool, create_command_pool)                        \
   TG_PROC(vkDestroyCommandPool, destroy_command_pool)                      \
   TG_PROC(vkCreateDescriptorSetLayout, create_descriptor_set_layout)       \
   TG_PROC(vkDestroyDescriptorSetLayout, destroy_descriptor_set_layout)     \
   TG_PROC(vkUpdateDescriptorSets, update_descriptor_sets)                  \
   TG_PROC(vkCreatePipelineLayout, create_pipeline_layout)                  \
   TG_PROC(vkDestroyPipelineLayout, destroy_pipeline_layout)                \
   TG_PROC(vkGetDeviceQueue, get_device_queue)                              \
   TG_PROC(vkQueueSubmit, queue_submit)                                     \
   TG_PROC(vkWaitForFences, wait_for_fences)                                \
   TG_PROC(vkAllocateCommandBuffers, allocate_command_buffers)              \
   TG_PROC(vkAllocateDescriptorSets, allocate_descriptor_sets)              \
   TG_PROC(vkCreateComputePipelines, create_compute_pipelines)              \
   TG_PROC(vkDestroyPipeline, destroy_pipeline)                             \
   TG_PROC(vkCreateGraphicsPipelines, create_graphics_pipelines)            \
   TG_PROC(vkCreateFence, create_fence)                                     \
   TG_PROC(vkDestroyFence, destroy_fence)                                   \
   TG_PROC(vkCreateDescriptorPool, create_descriptor_pool)                  \
   TG_PROC(vkDestroyDescriptorPool, destroy_descriptor_pool)                \
   TG_PROC(vkResetDescriptorPool, reset_descriptor_pool)                    \
   TG_PROC(vkBeginCommandBuffer, begin_command_buffer)                      \
   TG_PROC(vkEndCommandBuffer, end_command_buffer)                          \
   TG_PROC(vkCmdDispatch, cmd_dispatch)                                     \
   TG_PROC(vkCmdCopyBuffer, cmd_copy_buffer)                                \
   TG_PROC(vkCmdBindPipeline, cmd_bind_pipeline)                            \
   TG_PROC(vkCmdBindDescriptorSets, cmd_bind_descriptor_sets)               \
   TG_PROC(vkCmdPipelineBarrier2, cmd_pipeline_barrier_2)


namespace triglav::vulkan_backend {

struct DispatchTable
{
#define TG_PROC(vulkan_name, name) TG_CONCAT(PFN_, vulkan_name) name;

   TG_VULKAN_GLOBAL_PROCS
   TG_VULKAN_INSTANCE_PROCS
   TG_VULKAN_DEVICE_PROCS

#undef TG_PROC
};

bool init_dt();
bool init_instance_dt();
bool init_device_dt();
void clear_dt();

const DispatchTable& vk();

}// namespace triglav::vulkan_backend
