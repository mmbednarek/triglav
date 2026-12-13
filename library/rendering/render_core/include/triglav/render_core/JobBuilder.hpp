#pragma once

#include "CompilationContext.hpp"

#include "triglav/memory/ArenaAllocator.hpp"
#include "triglav/render_core/RenderCore.hpp"

namespace triglav::render_core {

class JobBuilder
{
 public:
   void import_buffer(Name buffer_name, Buffer buffer);

   void draw_primitives(u32 vertex_count, u32 vertex_offset, u32 instance_count = 1, u32 instance_offset = 0);
   void bind_compute_shader(ComputeShaderName compute_shader);
   void bind_texture(Name shader_property, Name texture, ResourceAccessFlags resource_access);
   void bind_buffer(Name shader_property, Name buffer);
   void bind_vertex_layout(const VertexLayout& layout);
   void bind_block(Name block_name, BindingBlock block, const BindingBlockLayout& layout);
   void dispatch(Vector3i dimensions);
   void copy_buffer(Name source_buffer, Name dest_buffer);

   CompilationContext build();

 private:
   CompilationContext m_context;
   ShaderStageFlags m_active_shader_stages;
};

}// namespace triglav::render_core
