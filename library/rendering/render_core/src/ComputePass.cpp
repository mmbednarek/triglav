#include "ComputePass.hpp"

namespace triglav::render_core {

using namespace name_literals;

BindingBlockInfo::BindingBlockInfo(const Name block_name, DynamicBindingBlock dynamic) noexcept :
    block_name(block_name),
    is_dynamic(true),
    dynamic(std::move(dynamic))
{
}

BindingBlockInfo::BindingBlockInfo(const Name block_name, const BindingBlock binding_block) noexcept :
    block_name(block_name),
    is_dynamic(false),
    precompiled(binding_block)
{
}

BindingBlockInfo::~BindingBlockInfo()
{
   if (is_dynamic) {
      dynamic.~DynamicBindingBlock();
   } else {
      precompiled.~BindingBlock();
   }
}

BindingBlockInfo::BindingBlockInfo(BindingBlockInfo&& other) noexcept :
    block_name(std::exchange(other.block_name, 0)),
    is_dynamic(std::exchange(other.is_dynamic, false))
{
   if (is_dynamic) {
      dynamic = std::move(other.dynamic);
   } else {
      precompiled = std::exchange(other.precompiled, {});
   }
}

BindingBlockInfo& BindingBlockInfo::operator=(BindingBlockInfo&& other) noexcept
{
   if (this == &other)
      return *this;

   block_name = std::exchange(other.block_name, 0);
   is_dynamic = std::exchange(other.is_dynamic, false);
   if (is_dynamic) {
      dynamic = std::move(other.dynamic);
   } else {
      precompiled = other.precompiled;
   }

   return *this;
}

BindingBlockInfo::BindingBlockInfo(const BindingBlockInfo& other) :
    block_name(other.block_name),
    is_dynamic(other.is_dynamic)
{
   if (is_dynamic) {
      dynamic = other.dynamic;
   } else {
      precompiled = other.precompiled;
   }
}

BindingBlockInfo& BindingBlockInfo::operator=(const BindingBlockInfo& other)
{
   if (this == &other)
      return *this;

   block_name = other.block_name;
   is_dynamic = other.is_dynamic;

   if (is_dynamic) {
      dynamic = other.dynamic;
   } else {
      precompiled = other.precompiled;
   }

   return *this;
}

BindingBlockInfo& ComputePass::default_block()
{
   if (this->binding_blocks.empty()) {
      this->binding_blocks.emplace_back("default"_name, DynamicBindingBlock{});
   }

   return this->binding_blocks[0];
}

}// namespace triglav::render_core
