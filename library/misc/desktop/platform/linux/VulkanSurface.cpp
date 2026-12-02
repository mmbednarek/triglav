#include "wayland/Display.hpp"
#include "wayland/Surface.hpp"
#include "x11/Display.hpp"
#include "x11/Surface.hpp"

#include "triglav/desktop/VulkanSurface.hpp"

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_wayland.h>
#include <vulkan/vulkan_xlib.h>

namespace triglav::desktop {

struct VulkanProceduresNative
{
   PFN_vkCreateWaylandSurfaceKHR create_wayland_surface_khr;
   PFN_vkCreateXlibSurfaceKHR create_xlib_surface_khr;
};

static_assert(sizeof(VulkanProceduresNative) == sizeof(VulkanProcedures));

union VulkanProceduresUnion
{
   VulkanProcedures generic;
   VulkanProceduresNative native;
};

VulkanProcedures get_vulkan_procedures_from_lib(const os::LibraryHandle handle)
{
   VulkanProceduresUnion result;
   result.native.create_wayland_surface_khr =
      reinterpret_cast<PFN_vkCreateWaylandSurfaceKHR>(os::find_library_symbol(handle, "vkCreateWaylandSurfaceKHR"));
   result.native.create_xlib_surface_khr =
      reinterpret_cast<PFN_vkCreateXlibSurfaceKHR>(os::find_library_symbol(handle, "vkCreateXlibSurfaceKHR"));
   return result.generic;
}

VulkanProcedures get_vulkan_procedures_from_this_module()
{
   VulkanProceduresUnion result;
   result.native.create_wayland_surface_khr = vkCreateWaylandSurfaceKHR;
   result.native.create_xlib_surface_khr = vkCreateXlibSurfaceKHR;
   return result.generic;
}

VkResult create_vulkan_surface(const VulkanProcedures& procs, const VkInstance instance, const ISurface* surface_iface,
                               const VkAllocationCallbacks* p_allocator, VkSurfaceKHR* p_surface)
{
   VulkanProceduresUnion uprocs;
   uprocs.generic = procs;

   auto* wayland_surface = dynamic_cast<const wayland::Surface*>(surface_iface);
   if (wayland_surface != nullptr) {
      VkWaylandSurfaceCreateInfoKHR info{};
      info.sType = VK_STRUCTURE_TYPE_WAYLAND_SURFACE_CREATE_INFO_KHR;
      info.pNext = nullptr;
      info.flags = 0;
      info.display = wayland_surface->display().display();
      info.surface = wayland_surface->surface();
      return uprocs.native.create_wayland_surface_khr(instance, &info, p_allocator, p_surface);
   }

   auto* x11_surface = dynamic_cast<const x11::Surface*>(surface_iface);
   VkXlibSurfaceCreateInfoKHR info{};
   info.sType = VK_STRUCTURE_TYPE_XLIB_SURFACE_CREATE_INFO_KHR;
   info.pNext = nullptr;
   info.flags = 0;
   info.dpy = x11_surface->display().x11_display();
   info.window = x11_surface->window();
   return uprocs.native.create_xlib_surface_khr(instance, &info, p_allocator, p_surface);
}

const char* vulkan_extension_name(const IDisplay* display)
{
   auto* wayland_display = dynamic_cast<const wayland::Display*>(display);
   return (wayland_display != nullptr) ? VK_KHR_WAYLAND_SURFACE_EXTENSION_NAME : VK_KHR_XLIB_SURFACE_EXTENSION_NAME;
}

}// namespace triglav::desktop
