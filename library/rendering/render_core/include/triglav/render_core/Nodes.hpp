#pragma once

#include "ComputePass.hpp"

#include "triglav/Name.hpp"

#include <concepts>

namespace triglav::render_core {

enum class GraphNodeType
{
   CopyBuffer,
   ComputePass,
   RenderPass,
   External,
};

template<typename TPayload>
concept GraphNodePayload = requires() {
   { TPayload::NodeType } -> std::convertible_to<GraphNodeType>;
};

// Dummy node for external resources
struct ExternalNode
{
   static constexpr auto NodeType = GraphNodeType::External;
};

struct CopyBufferNode
{
   static constexpr auto NodeType = GraphNodeType::CopyBuffer;

   Name source_buffer;
   Name dest_buffer;
};

struct ComputePassNode
{
   static constexpr auto NodeType = GraphNodeType::ComputePass;

   ComputePass pass;
};


}// namespace triglav::render_core