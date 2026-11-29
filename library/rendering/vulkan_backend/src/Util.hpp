#pragma once

#include "triglav/render_core/RenderCore.hpp"

#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

render_core::Status map_vulkan_result(VkResult result);

}// namespace triglav::vulkan_backend
