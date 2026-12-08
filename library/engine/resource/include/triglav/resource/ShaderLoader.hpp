#pragma once

#include "Loader.hpp"

#include "triglav/asset/ShaderFormat.hpp"
#include "triglav/io/Path.hpp"

namespace triglav::resource {

template<>
struct Loader<ResourceType::FragmentShader>
{
   constexpr static ResourceLoadType type{ResourceLoadType::Static};

   static asset::ShaderData load(const io::Path& path);
};

template<>
struct Loader<ResourceType::VertexShader>
{
   constexpr static ResourceLoadType type{ResourceLoadType::Static};

   static asset::ShaderData load(const io::Path& path);
};

template<>
struct Loader<ResourceType::HullShader>
{
   constexpr static ResourceLoadType type{ResourceLoadType::Static};

   static asset::ShaderData load(const io::Path& path);
};

template<>
struct Loader<ResourceType::DomainShader>
{
   constexpr static ResourceLoadType type{ResourceLoadType::Static};

   static asset::ShaderData load(const io::Path& path);
};

template<>
struct Loader<ResourceType::ComputeShader>
{
   constexpr static ResourceLoadType type{ResourceLoadType::Static};

   static asset::ShaderData load(const io::Path& path);
};

template<>
struct Loader<ResourceType::RayGenShader>
{
   constexpr static ResourceLoadType type{ResourceLoadType::Static};

   static asset::ShaderData load(const io::Path& path);
};

template<>
struct Loader<ResourceType::RayClosestHitShader>
{
   constexpr static ResourceLoadType type{ResourceLoadType::Static};

   static asset::ShaderData load(const io::Path& path);
};

template<>
struct Loader<ResourceType::RayMissShader>
{
   constexpr static ResourceLoadType type{ResourceLoadType::Static};

   static asset::ShaderData load(const io::Path& path);
};

}// namespace triglav::resource
