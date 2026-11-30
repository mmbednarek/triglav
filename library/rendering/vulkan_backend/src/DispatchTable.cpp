#include "DispatchTable.hpp"

#include "triglav/BuildInfo.hpp"

#include "GlobalState.hpp"

namespace triglav::vulkan_backend {

#if TG_OS_LINUX
static constexpr auto VULKAN_LIBRARY_NAME = "libvulkan.so.1";
#elif TG_OS_WINDOWS
static constexpr auto VULKAN_LIBRARY_NAME = "vulkan-1.dll";
#else
#error "Unsupported platform"
#endif

DispatchTable& access_dt()
{
   static DispatchTable dt;
   return dt;
}

bool init_dt()
{
   const auto handle = os::load_library(VULKAN_LIBRARY_NAME);
   if (handle == nullptr)
      return false;
   GlobalState::the().vulkan_handle = handle;

   auto& dt = access_dt();

#define TG_PROC(vulkan_name, name) \
   dt.name = reinterpret_cast<TG_CONCAT(PFN_, vulkan_name)>(os::find_library_symbol(handle, TG_STRING(vulkan_name)));
   TG_VULKAN_GLOBAL_PROCS
#undef TG_PROC

   return true;
}

void clear_dt()
{
   auto& dt = access_dt();

#define TG_PROC(vulkan_name, name) dt.name = nullptr;
   TG_VULKAN_GLOBAL_PROCS
#undef TG_PROC

   if (GlobalState::the().vulkan_handle != nullptr) {
      os::close_library(GlobalState::the().vulkan_handle);
   }
}

const DispatchTable& vk()
{
   return access_dt();
}

}// namespace triglav::vulkan_backend
