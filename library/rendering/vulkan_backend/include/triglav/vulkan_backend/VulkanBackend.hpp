#pragma once

#include "triglav/desktop/IDisplay.hpp"
#include "triglav/render_core/RenderCore.hpp"

namespace triglav::vulkan_backend {

render_core::EmptyResult initialize_vulkan_backend(const desktop::IDisplay* display);
void destroy_vulkan_backend();

}// namespace triglav::vulkan_backend