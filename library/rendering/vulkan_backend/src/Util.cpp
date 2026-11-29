#include "Util.hpp"

namespace triglav::vulkan_backend {

render_core::Status map_vulkan_result(const VkResult result)
{
   switch (result) {
   case VK_SUCCESS:
      return render_core::Status::Success;
   default:
      return render_core::Status::OutOfMemory;
   }
}
}// namespace triglav::vulkan_backend
