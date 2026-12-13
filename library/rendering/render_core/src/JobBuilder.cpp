#include "JobBuilder.hpp"
#include "CompilationContext.hpp"
#include "detail/Commands.hpp"

namespace triglav::render_core {

void JobBuilder::import_buffer(const Name buffer_name, const Buffer buffer)
{
   m_context.imported_buffers[buffer_name] = buffer;
}

void JobBuilder::draw_primitives(const u32 vertex_count, const u32 vertex_offset, const u32 instance_count, const u32 instance_offset)
{
   m_context.cmd_list.append_command<detail::cmd::DrawPrimitives>({vertex_count, vertex_offset, instance_count, instance_offset});
}

void JobBuilder::bind_compute_shader(const ComputeShaderName compute_shader)
{
   m_context.cmd_list.append_command<detail::cmd::BindShader>({ShaderStage::Compute, compute_shader});
}

void JobBuilder::bind_texture(const Name shader_property, const Name texture, const ResourceAccessFlags resource_access)
{
   m_context.cmd_list.append_command<detail::cmd::BindTexture>({shader_property, texture, m_active_shader_stages, resource_access});
}

void JobBuilder::bind_buffer(const Name shader_property, const Name buffer)
{
   m_context.cmd_list.append_command<detail::cmd::BindBuffer>({shader_property, buffer, m_active_shader_stages, ResourceAccess::ReadWrite});
}

void JobBuilder::bind_vertex_layout(const VertexLayout& layout)
{
   m_context.cmd_list.append_command<detail::cmd::BindVertexLayout>({layout});
}

void JobBuilder::bind_block(Name block_name, BindingBlock block, const BindingBlockLayout& layout)
{
   m_context.cmd_list.append_command<detail::cmd::BindBindingBlock>({block_name, block, layout});
}

void JobBuilder::dispatch(const Vector3i dimensions)
{
   m_context.cmd_list.append_command<detail::cmd::Dispatch>({dimensions});
}

void JobBuilder::copy_buffer(const Name source_buffer, const Name dest_buffer)
{
   m_context.cmd_list.append_command<detail::cmd::CopyBuffer>({source_buffer, dest_buffer});
}

CompilationContext JobBuilder::build()
{
   return std::move(m_context);
}

}// namespace triglav::render_core
