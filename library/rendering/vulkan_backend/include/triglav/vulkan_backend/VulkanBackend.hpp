#pragma once

#include "triglav/desktop/IDisplay.hpp"
#include "triglav/render_core/IDevice.hpp"
#include "triglav/render_core/RenderCore.hpp"

namespace triglav::vulkan_backend {

render_core::EmptyResult initialize_backend(desktop::IDisplay* display);
render_core::IDevice& get_device();
void destroy_backend();

}// namespace triglav::vulkan_backend