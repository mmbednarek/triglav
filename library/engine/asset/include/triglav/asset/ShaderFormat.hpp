#pragma once

#include "triglav/EnumFlags.hpp"
#include "triglav/Int.hpp"
#include "triglav/Name.hpp"
#include "triglav/meta/Meta.hpp"

#include <vector>

namespace triglav::io {
class Path;
}

namespace triglav::asset {

enum class BytecodeFormat
{
   SPIRV,
   DXIL,
   MSL,
   MaxValue,
};

struct ShaderBlob
{
   TG_META_STRUCT_BODY(ShaderBlob)

   BytecodeFormat format;
   std::vector<u8> data;
};

enum class ShaderPropertyType
{
   Texture2D,
   SamplerState,
   Sampler2D,
   ConstantBuffer,
   StructuredBuffer,
   AccelerationStructure,
   Unknown,
};

enum class ShaderPropertyAccess
{
   None,
   Read = (1 << 0),
   Write = (1 << 1),
   ReadWrite = Read | Write,
};

TRIGLAV_DECL_FLAGS(ShaderPropertyAccess)

struct ShaderProperty
{
   TG_META_STRUCT_BODY(ShaderProperty)

   std::string name;
   ShaderPropertyType type;
   ShaderPropertyAccess access;
   bool is_array;

   u32 vulkan_descriptor_binding;
   u32 d3d12_heap_offset;
};

struct DescriptorTable
{
   TG_META_STRUCT_BODY(DescriptorTable)

   std::string name;
   u32 vulkan_descriptor_set;
   u32 d3d12_register_space;
   std::vector<ShaderProperty> properties;
};

struct ShaderData
{
   TG_META_STRUCT_BODY(ShaderData)

   std::vector<DescriptorTable> descriptor_tables;
   std::vector<ShaderBlob> blobs;
};

std::optional<ShaderData> load_shader_data(const io::Path& path);

}// namespace triglav::asset
