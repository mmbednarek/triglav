#pragma once

#include "RenderCore.hpp"

#include "triglav/Math.hpp"
#include "triglav/Name.hpp"

#include <map>

namespace triglav::render_core {

struct BindingBlockInfo
{
   Name block_name;
   bool is_dynamic;

   union
   {
      DynamicBindingBlock dynamic{};
      BindingBlock precompiled;
   };

   BindingBlockInfo(Name block_name, DynamicBindingBlock dynamic) noexcept;
   BindingBlockInfo(Name block_name, BindingBlock binding_block) noexcept;

   ~BindingBlockInfo();

   BindingBlockInfo(BindingBlockInfo&& other) noexcept;
   BindingBlockInfo& operator=(BindingBlockInfo&& other) noexcept;
   BindingBlockInfo(const BindingBlockInfo& other);
   BindingBlockInfo& operator=(const BindingBlockInfo& other);
};

struct ComputePass
{
   ComputeShaderName shader;
   std::vector<BindingBlockInfo> binding_blocks;
   Vector3i dispatch_dims;

   BindingBlockInfo& default_block();
};

}// namespace triglav::render_core
