#pragma once

#include "triglav/os/DynLibrary.hpp"

#include <cstdint>
#include <memory>
#include <vulkan/vulkan.h>

namespace triglav::desktop {

class ISurface;
class IDisplay;

struct VulkanProcedures
{
   std::uintptr_t procedures[2];
};

VulkanProcedures get_vulkan_procedures_from_lib(os::LibraryHandle handle);
VulkanProcedures get_vulkan_procedures_from_this_module();

VkResult create_vulkan_surface(const VulkanProcedures& procs, VkInstance instance, const ISurface* surface_iface,
                               const VkAllocationCallbacks* p_allocator, VkSurfaceKHR* p_surface);
const char* vulkan_extension_name(const IDisplay* display);

}// namespace triglav::desktop