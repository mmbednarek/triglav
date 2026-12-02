#pragma once

#include "CommandList.hpp"

namespace triglav::render_core {

class PipelineConstructPass
{
 public:
   using RetType = void;
   explicit PipelineConstructPass(CommandList& cmd_list);

   void visit(CommandList::Node* node, const detail::cmd::BindShader& shader);
   void visit(CommandList::Node* node, const detail::cmd::BindVertexLayout& vertex_layout);
   void visit(CommandList::Node* node, const detail::cmd::Dispatch& dispatch);

   void run();

 private:
   CommandList& m_cmd_list;
   GraphicPipelineState m_gfx_state;
   ComputePipelineState m_comp_state;
   RayTracingPipelineState m_rt_state;
};

}// namespace triglav::render_core
