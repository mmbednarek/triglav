#include "GlobalState.hpp"

namespace triglav::vulkan_backend {

GlobalState& gs()
{
   static GlobalState state;
   return state;
}

VkDevice device()
{
   if (gs().device == nullptr)
      return nullptr;

   return gs().device->logical();
}

VkPhysicalDevice phys_device()
{
   if (gs().device == nullptr)
      return nullptr;

   return gs().device->physical();
}

}// namespace triglav::vulkan_backend
