#include "ShaderLoader.hpp"

#include "triglav/asset/Asset.hpp"
#include "triglav/asset/ShaderFormat.hpp"
#include "triglav/io/File.hpp"
#include "triglav/meta/Binary.hpp"

namespace triglav::resource {

namespace {

asset::ShaderData load_shader_data(const io::Path& path, const ResourceType expected_res_type)
{
   auto file = io::open_file(path, io::FileMode::Read);
   const auto header = asset::decode_header(**file);
   if (!header.has_value())
      return {};

   if (header->type != expected_res_type)
      return {};

   asset::ShaderData shader_data;
   meta::deserialize_binary(**file, shader_data.to_meta_ref());

   return shader_data;
}

}// namespace

asset::ShaderData Loader<ResourceType::FragmentShader>::load(const io::Path& path)
{
   return load_shader_data(path, ResourceType::FragmentShader);
}

asset::ShaderData Loader<ResourceType::VertexShader>::load(const io::Path& path)
{
   return load_shader_data(path, ResourceType::VertexShader);
}

asset::ShaderData Loader<ResourceType::HullShader>::load(const io::Path& path)
{
   return load_shader_data(path, ResourceType::HullShader);
}

asset::ShaderData Loader<ResourceType::DomainShader>::load(const io::Path& path)
{
   return load_shader_data(path, ResourceType::DomainShader);
}

asset::ShaderData Loader<ResourceType::ComputeShader>::load(const io::Path& path)
{
   return load_shader_data(path, ResourceType::ComputeShader);
}

asset::ShaderData Loader<ResourceType::RayGenShader>::load(const io::Path& path)
{
   return load_shader_data(path, ResourceType::RayGenShader);
}

asset::ShaderData Loader<ResourceType::RayClosestHitShader>::load(const io::Path& path)
{
   return load_shader_data(path, ResourceType::RayClosestHitShader);
}

asset::ShaderData Loader<ResourceType::RayMissShader>::load(const io::Path& path)
{
   return load_shader_data(path, ResourceType::RayMissShader);
}

}// namespace triglav::resource
