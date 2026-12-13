#include "PipelineConstructPass.hpp"
#include "detail/Commands.hpp"

namespace triglav::render_core {

PipelineConstructPass::PipelineConstructPass(CommandList& cmd_list) :
    m_cmd_list(cmd_list)
{
}

void PipelineConstructPass::visit(CommandList::Node* node, const detail::cmd::BindShader& shader)
{
   switch (shader.target_stage) {
   case ShaderStage::Vertex:
      m_gfx_state.vertex_shader = shader.shader_name;
      break;
   case ShaderStage::Domain:
      m_gfx_state.domain_shader = shader.shader_name;
      break;
   case ShaderStage::Hull:
      m_gfx_state.hull_shader = shader.shader_name;
      break;
   case ShaderStage::Geometry:
      break;
   case ShaderStage::Pixel:
      m_gfx_state.fragment_shader = shader.shader_name;
      break;
   case ShaderStage::Compute:
      m_comp_state.compute_shader = shader.shader_name;
      break;
   case ShaderStage::RayGeneration:
      m_rt_state.ray_gen_shader = shader.shader_name;
      break;
   case ShaderStage::ClosestHit:
      m_rt_state.ray_closest_hit_shaders.push_back(shader.shader_name);
      break;
   case ShaderStage::Miss:
      m_rt_state.ray_miss_shaders.push_back(shader.shader_name);
      break;
   default:
      break;
   }

   m_cmd_list.remove_command(node);
}

void PipelineConstructPass::visit(CommandList::Node* node, const detail::cmd::BindVertexLayout& vertex_layout)
{
   m_gfx_state.vertex_layout = vertex_layout.vertex_layout;
   m_cmd_list.remove_command(node);
}

void PipelineConstructPass::visit(CommandList::Node* node, const detail::cmd::Dispatch& /*dispatch*/)
{
   for (const auto& binding : m_pending_bindings) {
      m_comp_state.binding_blocks.emplace_back(binding.layout);
   }

   m_cmd_list.insert_before<detail::cmd::BindComputePipeline>(node, detail::cmd::BindComputePipeline{
                                                                       .pso = m_comp_state,
                                                                    });

   for (const auto& binding : m_pending_bindings) {
      m_cmd_list.insert_before<detail::cmd::BindBindingBlock>(node, binding);
   }
   m_pending_bindings.clear();

   m_comp_state = {};
}

void PipelineConstructPass::visit(CommandList::Node* node, const detail::cmd::BindBindingBlock& bind_binding_block)
{
   m_pending_bindings.push_back(bind_binding_block);
   m_cmd_list.remove_command(node);
}

void PipelineConstructPass::run()
{
   auto node = m_cmd_list.head();
   while (node != nullptr) {
      const auto next = node->next;
      visit_command(*this, node);
      node = next;
   }
}

}// namespace triglav::render_core
