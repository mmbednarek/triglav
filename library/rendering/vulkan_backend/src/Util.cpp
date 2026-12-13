#include "Util.hpp"
#include "triglav/render_core/RenderCore.hpp"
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

VkImageUsageFlags map_texture_usage_flags(const render_core::TextureUsageFlags usage_flags)
{
   using enum render_core::TextureUsage;

   VkImageUsageFlags result{};

   if (usage_flags & TransferSrc)
      result |= VK_IMAGE_USAGE_TRANSFER_SRC_BIT;

   if (usage_flags & TransferDst)
      result |= VK_IMAGE_USAGE_TRANSFER_DST_BIT;

   if (usage_flags & Sampled)
      result |= VK_IMAGE_USAGE_SAMPLED_BIT;

   if (usage_flags & RenderTarget)
      result |= VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

   if (usage_flags & DepthTarget)
      result |= VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT;

   if (usage_flags & Transient)
      result |= VK_IMAGE_USAGE_TRANSIENT_ATTACHMENT_BIT;

   if (usage_flags & Storage)
      result |= VK_IMAGE_USAGE_STORAGE_BIT;

   return result;
}

VkBufferUsageFlags map_buffer_usage_flags(const render_core::BufferUsageFlags usage_flags)
{
   using enum render_core::BufferUsage;
   VkBufferUsageFlags result{};

   if (usage_flags & TransferSrc)
      result |= VK_BUFFER_USAGE_TRANSFER_SRC_BIT;

   if (usage_flags & TransferDst)
      result |= VK_BUFFER_USAGE_TRANSFER_DST_BIT;

   if (usage_flags & ConstantBuffer)
      result |= VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT;

   if (usage_flags & VertexBuffer)
      result |= VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;

   if (usage_flags & IndexBuffer)
      result |= VK_BUFFER_USAGE_INDEX_BUFFER_BIT;

   if (usage_flags & UnorderedAccess)
      result |= VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;

   if (usage_flags & AccelerationStructure || usage_flags & AccelerationStructureRead)
      result |= VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR;

   if (usage_flags & ShaderBindingTable)
      result |= VK_BUFFER_USAGE_SHADER_BINDING_TABLE_BIT_KHR;

   if (usage_flags & Indirect)
      result |= VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT;

   return result;
}

VkDescriptorType map_descriptor_type(render_core::ShaderBindingType res_type, render_core::ResourceAccess res_access)
{
   switch (res_type) {
   case render_core::ShaderBindingType::Texture2D: {
      switch (res_access) {
      case render_core::ResourceAccess::Read:
         return VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE;
      case render_core::ResourceAccess::Write:
         [[fallthrough]];
      case render_core::ResourceAccess::ReadWrite:
         return VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
      default:
         break;
      }
      break;
   }
   case render_core::ShaderBindingType::SamplerState:
      return VK_DESCRIPTOR_TYPE_SAMPLER;
   case render_core::ShaderBindingType::ConstantBuffer:
      return VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
   case render_core::ShaderBindingType::StructuredBuffer:
      return VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
   case render_core::ShaderBindingType::AccelerationStructure:
      return VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR;
   }

   return VK_DESCRIPTOR_TYPE_MAX_ENUM;
}

VkImageLayout map_shader_image_layout(const render_core::ResourceAccess res_access)
{
   switch (res_access) {
   case render_core::ResourceAccess::Read:
      return VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
   case render_core::ResourceAccess::Write:
      [[fallthrough]];
   case render_core::ResourceAccess::ReadWrite:
      return VK_IMAGE_LAYOUT_GENERAL;
   default:
      break;
   }

   return VK_IMAGE_LAYOUT_UNDEFINED;
}

VkShaderStageFlags map_shader_stage_flags(const render_core::ShaderStageFlags stage_flags)
{
   using enum render_core::ShaderStage;

   VkShaderStageFlags out = 0;

   if (stage_flags & Vertex) {
      out |= VK_SHADER_STAGE_VERTEX_BIT;
   }
   if (stage_flags & Domain) {
      out |= VK_SHADER_STAGE_TESSELLATION_CONTROL_BIT;
   }
   if (stage_flags & Hull) {
      out |= VK_SHADER_STAGE_TESSELLATION_EVALUATION_BIT;
   }
   if (stage_flags & Geometry) {
      out |= VK_SHADER_STAGE_GEOMETRY_BIT;
   }
   if (stage_flags & Pixel) {
      out |= VK_SHADER_STAGE_FRAGMENT_BIT;
   }
   if (stage_flags & Compute) {
      out |= VK_SHADER_STAGE_COMPUTE_BIT;
   }
   if (stage_flags & RayGeneration) {
      out |= VK_SHADER_STAGE_RAYGEN_BIT_KHR;
   }
   if (stage_flags & AnyHit) {
      out |= VK_SHADER_STAGE_ANY_HIT_BIT_KHR;
   }
   if (stage_flags & ClosestHit) {
      out |= VK_SHADER_STAGE_CLOSEST_HIT_BIT_KHR;
   }
   if (stage_flags & Miss) {
      out |= VK_SHADER_STAGE_MISS_BIT_KHR;
   }
   if (stage_flags & Intersection) {
      out |= VK_SHADER_STAGE_INTERSECTION_BIT_KHR;
   }
   if (stage_flags & Callable) {
      out |= VK_SHADER_STAGE_CALLABLE_BIT_KHR;
   }
   if (stage_flags & Task) {
      out |= VK_SHADER_STAGE_TASK_BIT_EXT;
   }
   if (stage_flags & Mesh) {
      out |= VK_SHADER_STAGE_MESH_BIT_EXT;
   }

   return out;
}

}// namespace triglav::vulkan_backend
