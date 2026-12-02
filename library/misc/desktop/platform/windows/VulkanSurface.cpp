#include "VulkanSurface.hpp"

#include "Surface.hpp"

#include <cstdint>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_win32.h>

namespace triglav::desktop {

struct VulkanProceduresNative
{
   PFN_vkCreateWin32SurfaceKHR create_win32_surface_khr;
   std::uintptr_t padding;
};

static_assert(sizeof(VulkanProceduresNative) == sizeof(VulkanProcedures));

union VulkanProceduresUnion
{
   VulkanProcedures generic;
   VulkanProceduresNative native;
};

VulkanProcedures get_vulkan_procedures_from_lib(os::LibraryHandle* handle)
{
   VulkanProceduresUnion result;
   result.native.create_win32_surface_khr =
      reinterpret_cast<PFN_vkCreateWin32SurfaceKHR>(os::find_library_symbol(handle, "vkCreateWin32SurfaceKHR"));
   return result.generic;
}

VulkanProcedures get_vulkan_procedures_from_this_module()
{
   VulkanProceduresUnion result;
   result.native.create_win32_surface_khr = vkCreateWin32SurfaceKHR;
   return result.generic;
}

VkResult create_vulkan_surface(const VulkanProcedures& procs, const VkInstance instance, const ISurface* surface_iface,
                               const VkAllocationCallbacks* p_allocator, VkSurfaceKHR* p_surface)
{
   VulkanProceduresUnion uprocs;
   uprocs.generic = procs;

   auto* surface = dynamic_cast<const Surface*>(surface_iface);

   VkWin32SurfaceCreateInfoKHR surface_info{VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR};
   surface_info.hinstance = surface->winapi_instance();
   surface_info.hwnd = surface->winapi_window_handle();

   return uprocs.native.create_win32_surface_khr(instance, &surface_info, p_allocator, p_surface);
}

const char* vulkan_extension_name(const IDisplay* /*display*/)
{
   return VK_KHR_WIN32_SURFACE_EXTENSION_NAME;
}

}// namespace triglav::desktop