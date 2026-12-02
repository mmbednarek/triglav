#include "JobBuilder.hpp"

namespace triglav::render_core {

void JobBuilder::draw_primitives(const u32 vertex_count, const u32 vertex_offset, const u32 instance_count, const u32 instance_offset)
{
   m_list.append_command<detail::cmd::DrawPrimitives>({vertex_count, vertex_offset, instance_count, instance_offset});
}

void JobBuilder::bind_compute_shader(const ComputeShaderName compute_shader)
{
   m_list.append_command<detail::cmd::BindShader>({ShaderStage::Compute, compute_shader});
}

void JobBuilder::bind_texture(const Name shader_property, const Name texture, const ResourceAccessFlags resource_access)
{
   m_list.append_command<detail::cmd::BindTexture>({shader_property, texture, m_active_shader_stages, resource_access});
}

void JobBuilder::bind_vertex_layout(const VertexLayout& layout)
{
   m_list.append_command<detail::cmd::BindVertexLayout>({layout});
}

void JobBuilder::dispatch(const Vector3i dimensions)
{
   m_list.append_command<detail::cmd::Dispatch>({dimensions});
}

}// namespace triglav::render_core
