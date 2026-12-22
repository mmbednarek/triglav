#pragma once

#include "PendingGraph.hpp"

#include "triglav/render_core/GraphContainer.hpp"
#include "triglav/render_core/Nodes.hpp"

namespace triglav::vulkan_backend {

class CommandBufferPass
{
 public:
   void translate_copy_buffer(const render_core::CopyBufferNode& node) const;
   void translate_compute_pass(const render_core::ComputePassNode& node) const;

   void translate_node(render_core::GraphNode* node);

 private:
   PendingGraph& m_pending_graph;
   VkCommandBuffer m_cmd_buffer;
};

}// namespace triglav::vulkan_backend
