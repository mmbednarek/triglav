#pragma once

#include "RenderCore.hpp"

#include "triglav/Math.hpp"
#include "triglav/Name.hpp"

#include <map>

namespace triglav::render_core {

struct ComputePass
{
   ComputeShaderName shader;
   std::map<Name, BindingBlock> precompiled_bindings;
   std::map<Name, DynamicBinding> dynamic_blocks;
   Vector3i dispatch_dims;
};

}// namespace triglav::render_core
