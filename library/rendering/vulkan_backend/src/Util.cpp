#include "Util.hpp"
#include <vulkan/vulkan_core.h>

namespace triglav::vulkan_backend {

render_core::Status map_vulkan_result(const VkResult result)
{
   switch (result) {
   case VK_SUCCESS:
      return render_core::Status::Success;
   default:
      return render_core::Status::OutOfDeviceMemory;
   }
}

VkFormat map_format(render_core::Format format)
{
   switch (format) {
   case render_core::Format::R_SRGB8:
      return VK_FORMAT_R8_SRGB;
   case render_core::Format::R_UNorm8:
      return VK_FORMAT_R8_UNORM;
   case render_core::Format::R_UNorm16:
      return VK_FORMAT_R16_UNORM;
   case render_core::Format::R_UInt8:
      return VK_FORMAT_R8_UINT;
   case render_core::Format::R_UInt32:
      return VK_FORMAT_R32_UINT;
   case render_core::Format::R_SInt32:
      return VK_FORMAT_R32_SINT;
   case render_core::Format::R_Float16:
      return VK_FORMAT_R16_SFLOAT;
   case render_core::Format::R_Float32:
      return VK_FORMAT_R32_SFLOAT;
   case render_core::Format::RG_SRGB8:
      return VK_FORMAT_R8G8_SRGB;
   case render_core::Format::RG_UNorm8:
      return VK_FORMAT_R8G8_UNORM;
   case render_core::Format::RG_UNorm16:
      return VK_FORMAT_R16G16_UNORM;
   case render_core::Format::RG_UInt8:
      return VK_FORMAT_R8G8_UINT;
   case render_core::Format::RG_UInt32:
      return VK_FORMAT_R32G32_UINT;
   case render_core::Format::RG_SInt32:
      return VK_FORMAT_R32G32_SINT;
   case render_core::Format::RG_Float16:
      return VK_FORMAT_R16G16_SFLOAT;
   case render_core::Format::RG_Float32:
      return VK_FORMAT_R32G32_SFLOAT;
   case render_core::Format::RGB_SRGB:
      return VK_FORMAT_R8G8B8_SRGB;
   case render_core::Format::RGB_UNorm8:
      return VK_FORMAT_R8G8B8_UNORM;
   case render_core::Format::RGB_UNorm16:
      return VK_FORMAT_R16G16B16_UNORM;
   case render_core::Format::RGB_UInt8:
      return VK_FORMAT_R8G8B8_UINT;
   case render_core::Format::RGB_UInt32:
      return VK_FORMAT_R32G32B32_UINT;
   case render_core::Format::RGB_SInt32:
      return VK_FORMAT_R32G32B32_SINT;
   case render_core::Format::RGB_Float16:
      return VK_FORMAT_R16G16B16_SFLOAT;
   case render_core::Format::RGB_Float32:
      return VK_FORMAT_R32G32B32_SFLOAT;
   case render_core::Format::RGBA_SRGB8:
      return VK_FORMAT_R8G8B8A8_SRGB;
   case render_core::Format::RGBA_UNorm8:
      return VK_FORMAT_R8G8B8A8_SRGB;
   case render_core::Format::RGBA_UNorm16:
      return VK_FORMAT_R16G16B16A16_UNORM;
   case render_core::Format::RGBA_UInt8:
      return VK_FORMAT_R8G8B8A8_UINT;
   case render_core::Format::RGBA_UInt32:
      return VK_FORMAT_R32G32B32A32_UINT;
   case render_core::Format::RGBA_SInt32:
      return VK_FORMAT_R32G32B32A32_SINT;
   case render_core::Format::RGBA_Float16:
      return VK_FORMAT_R16G16B16A16_SFLOAT;
   case render_core::Format::RGBA_Float32:
      return VK_FORMAT_R32G32B32A32_SFLOAT;
   case render_core::Format::BGRA_SRGB8:
      return VK_FORMAT_B8G8R8A8_SRGB;
   case render_core::Format::BGRA_UInt8:
      return VK_FORMAT_B8G8R8A8_UINT;
   case render_core::Format::D_UNorm16_S_UInt8:
      return VK_FORMAT_D16_UNORM_S8_UINT;
   case render_core::Format::D_UNorm16:
      return VK_FORMAT_D16_UNORM;
   case render_core::Format::D_Float32:
      return VK_FORMAT_D32_SFLOAT;
   case render_core::Format::BC1_RGB_SRGB_Block:
      return VK_FORMAT_BC1_RGB_SRGB_BLOCK;
   case render_core::Format::BC1_RGB_UNorm_Block:
      return VK_FORMAT_BC1_RGB_UNORM_BLOCK;
   case render_core::Format::BC3_SRGB_Block:
      return VK_FORMAT_BC3_SRGB_BLOCK;
   case render_core::Format::BC4_UNorm_Block:
      return VK_FORMAT_BC4_UNORM_BLOCK;
   default:
      return VK_FORMAT_UNDEFINED;
   }
}

}// namespace triglav::vulkan_backend
