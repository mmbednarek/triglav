#pragma once

#include "CommandList.hpp"

#include "triglav/memory/ArenaAllocator.hpp"

namespace triglav::render_core {

class JobBuilder
{
 public:
   void draw_primitives(u32 vertex_count, u32 vertex_offset, u32 instance_count = 1, u32 instance_offset = 0);
   void bind_compute_shader(ComputeShaderName compute_shader);
   void bind_texture(Name shader_property, Name texture, ResourceAccessFlags resource_access);
   void bind_vertex_layout(const VertexLayout& layout);
   void dispatch(Vector3i dimensions);

 private:
   CommandList m_list;
   ShaderStageFlags m_active_shader_stages;
};

}// namespace triglav::render_core
