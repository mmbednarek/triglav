#pragma once

#include "triglav/render_core/RenderCore.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

struct Image
{
   VkImage image;
   VkImageView default_view;

   static Image& from_texture(render_core::Texture& texture);
   static const Image& from_texture(const render_core::Texture& texture);
   render_core::Texture& to_texture();
   const render_core::Texture& to_texture() const;
};

static_assert(sizeof(Image) == sizeof(render_core::Texture) && alignof(Image) == alignof(render_core::Texture));

}// namespace triglav::vulkan_backend
