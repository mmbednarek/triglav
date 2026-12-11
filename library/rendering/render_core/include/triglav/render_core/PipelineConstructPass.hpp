#pragma once

#include "CommandList.hpp"
#include "triglav/render_core/detail/Commands.hpp"

namespace triglav::render_core {

class PipelineConstructPass
{
 public:
   using RetType = void;
   explicit PipelineConstructPass(CommandList& cmd_list);

   void visit(CommandList::Node* node, const detail::cmd::BindShader& shader);
   void visit(CommandList::Node* node, const detail::cmd::BindVertexLayout& vertex_layout);
   void visit(CommandList::Node* node, const detail::cmd::Dispatch& dispatch);
   void visit(CommandList::Node* node, const detail::cmd::BindBindingBlock& bind_binding_block);

   void run();

 private:
   CommandList& m_cmd_list;
   GraphicPipelineState m_gfx_state;
   ComputePipelineState m_comp_state;
   RayTracingPipelineState m_rt_state;
   std::vector<detail::cmd::BindBindingBlock> m_pending_bindings;
};

}// namespace triglav::render_core
