#pragma once

#include "triglav/render_core/Format.hpp"
#include "triglav/render_core/RenderCore.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

render_core::Status map_vulkan_result(VkResult result);
VkFormat map_format(render_core::Format format);
VkImageUsageFlags map_texture_usage_flags(render_core::TextureUsageFlags usage_flags);
VkBufferUsageFlags map_buffer_usage_flags(render_core::BufferUsageFlags usage_flags);
VkDescriptorType map_descriptor_type(render_core::ShaderBindingType res_type, render_core::ResourceAccess res_access);
VkImageLayout map_shader_image_layout(render_core::ResourceAccess res_access);
VkShaderStageFlags map_shader_stage_flags(render_core::ShaderStageFlags res_access);

}// namespace triglav::vulkan_backend
