#pragma once

#include "CommandList.hpp"
#include "RenderCore.hpp"

#include "triglav/Name.hpp"

namespace triglav::render_core {

struct CompilationContext
{
   CommandList cmd_list;

   std::map<Name, Texture> imported_textures;
   std::map<Name, TextureCreateInfo> private_textures;
   std::map<Name, Buffer> imported_buffers;
   std::map<Name, BufferCreateInfo> private_buffers;
};

}// namespace triglav::render_core