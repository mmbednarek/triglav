#pragma once

#include "triglav/render_core/GraphContainer.hpp"

namespace triglav::vulkan_backend {

struct BufferInfo
{
   VkBuffer handle;
   mem_size size;
};

class PendingGraph
{
 public:
   const BufferInfo& buffer(render_core::GraphResourceName name);
   VkImage get_image(render_core::GraphResourceName name);

 private:
};

}// namespace triglav::vulkan_backend
