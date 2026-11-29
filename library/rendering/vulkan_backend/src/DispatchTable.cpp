#include "DispatchTable.hpp"

namespace triglav::vulkan_backend {

DispatchTable& access_dt()
{
   static DispatchTable dt;
   return dt;
}

void init_dt()
{
   auto& dt = access_dt();
   dt.create_instance = vkCreateInstance;
   dt.destroy_instance = vkDestroyInstance;
   dt.create_device = vkCreateDevice;
}

const DispatchTable& vk()
{
   return access_dt();
}

}// namespace triglav::vulkan_backend
