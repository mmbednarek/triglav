#include "Device.hpp"

#include "GlobalState.hpp"
#include "Util.hpp"

#include "triglav/render_core/RenderCore.hpp"
#include "vulkan/vulkan_core.h"

#include <expected>

namespace triglav::vulkan_backend {

namespace ren = render_core;

namespace {

void tex_info_to_vulkan(const ren::TextureCreateInfo& info, VkImageCreateInfo& out)
{
   out.format = map_format(info.format);
   out.extent = VkExtent3D{info.dimensions.x, info.dimensions.y, 1};
   out.imageType = VK_IMAGE_TYPE_2D;
   out.mipLevels = info.mip_count;
   out.arrayLayers = 1;
   out.tiling = VK_IMAGE_TILING_OPTIMAL;
   out.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
   out.samples = VK_SAMPLE_COUNT_1_BIT;
   out.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
   out.usage = map_usage_flags(info.usage);
}

}// namespace

Device::Device(VkDevice device) :
    m_device(device)
{
}

ren::EmptyResult Device::create_textures(std::span<const ren::TextureCreateInfo> create_infos, std::span<ren::Texture> out_textures)
{
   if (create_infos.size() != out_textures.size())
      return std::unexpected(ren::Status::InvalidArgument);

   VkImageCreateInfo vk_create_info{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};

   VmaAllocationCreateInfo alloc_create_info{};
   alloc_create_info.usage = VMA_MEMORY_USAGE_AUTO;

   auto out_it = out_textures.begin();
   for (const auto& info : create_infos) {
      tex_info_to_vulkan(info, vk_create_info);

      VkImage image;
      VmaAllocation allocation;
      const auto res = vmaCreateImage(gs().vma_allocator, &vk_create_info, &alloc_create_info, &image, &allocation, nullptr);
      if (res != VK_SUCCESS) {
         return std::unexpected(map_vulkan_result(res));
      }
      *out_it = std::bit_cast<ren::Texture>(image);
      m_vma_allocations[out_it->address] = allocation;
      ++out_it;
   }

   return ren::OK;
}

ren::EmptyResult Device::create_buffers(std::span<const ren::BufferCreateInfo> /*create_infos*/, std::span<ren::Buffer> /*out_buffers*/)
{
   return std::unexpected(ren::Status::Unsupported);
}

ren::Result<ren::JobHandle> Device::compile_job(ren::CommandList& /*list*/)
{
   return std::unexpected(ren::Status::Unsupported);
}

}// namespace triglav::vulkan_backend