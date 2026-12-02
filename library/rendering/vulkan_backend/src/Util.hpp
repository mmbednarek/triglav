#pragma once

#include "triglav/render_core/Format.hpp"
#include "triglav/render_core/RenderCore.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

render_core::Status map_vulkan_result(VkResult result);
VkFormat map_format(render_core::Format format);
VkImageUsageFlags map_texture_usage_flags(render_core::TextureUsageFlags usage_flags);
VkBufferUsageFlags map_buffer_usage_flags(render_core::BufferUsageFlags usage_flags);

}// namespace triglav::vulkan_backend
