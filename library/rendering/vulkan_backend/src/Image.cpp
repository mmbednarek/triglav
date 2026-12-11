#include "Image.hpp"

namespace triglav::vulkan_backend {

Image& Image::from_texture(render_core::Texture& texture)
{
   return reinterpret_cast<Image&>(texture);
}

const Image& Image::from_texture(const render_core::Texture& texture)
{
   return reinterpret_cast<const Image&>(texture);
}

render_core::Texture& Image::to_texture()
{
   return reinterpret_cast<render_core::Texture&>(*this);
}

const render_core::Texture& Image::to_texture() const
{
   return reinterpret_cast<const render_core::Texture&>(*this);
}

}// namespace triglav::vulkan_backend
