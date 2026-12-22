#pragma once

#include "Format.hpp"


#include <stdexcept>

#include "triglav/Name.hpp"
#include "triglav/geometry/Geometry.hpp"
#include "triglav/graphics_api/Array.hpp"

namespace triglav::render_core {

template<typename TObject>
TObject check_result(std::expected<TObject, graphics_api::Status>&& object)
{
   if (not object.has_value()) {
      throw std::runtime_error("failed to init graphics_api object");
   }
   return std::move(object.value());
}

inline void check_status(const graphics_api::Status status)
{
   if (status != graphics_api::Status::Success) {
      throw std::runtime_error("failed to init graphics_api object");
   }
}

using BindingIndex = u32;
using PipelineHash = u64;

constexpr auto MAX_DESCRIPTOR_COUNT = 16;
constexpr auto FRAMES_IN_FLIGHT_COUNT = 3;

struct DescriptorInfo
{
   graphics_api::PipelineStageFlags pipeline_stages;
   graphics_api::DescriptorType descriptor_type{graphics_api::DescriptorType::UniformBuffer};
   u32 descriptor_count{1};

   [[nodiscard]] PipelineHash hash() const;
};

struct DescriptorState
{
   std::array<DescriptorInfo, MAX_DESCRIPTOR_COUNT> descriptors;
   u32 descriptor_count{};

   [[nodiscard]] PipelineHash hash() const;
};

struct VertexAttribute
{
   Name name;
   Format format;
   u32 offset;

   [[nodiscard]] PipelineHash hash() const;
};

struct VertexLayout
{
   u32 stride{};
   std::vector<VertexAttribute> attributes;

   VertexLayout() = default;
   explicit VertexLayout(u32 stride);

   VertexLayout& add(Name name, Format format, u32 offset);

   [[nodiscard]] PipelineHash hash() const;
};

enum class ShaderStage
{
   None = 0,
   Vertex = (1 << 0),
   Domain = (1 << 1),
   Hull = (1 << 2),
   Geometry = (1 << 3),
   Pixel = (1 << 4),
   Compute = (1 << 5),
   RayGeneration = (1 << 6),
   AnyHit = (1 << 7),
   ClosestHit = (1 << 8),
   Miss = (1 << 9),
   Intersection = (1 << 10),
   Callable = (1 << 11),
   Task = (1 << 12),
   Mesh = (1 << 13),
   MaxValue,

   Fragment = Pixel,
};

TRIGLAV_DECL_FLAGS(ShaderStage)

enum class ResourceAccess
{
   None = 0,
   Read = (1 << 0),
   Write = (1 << 1),

   ReadWrite = Read | Write,
};

TRIGLAV_DECL_FLAGS(ResourceAccess)

enum class ShaderBindingType
{
   Texture2D,
   SamplerState,
   ConstantBuffer,
   StructuredBuffer,
   AccelerationStructure,
};

struct BindingLayout
{
   Name name;
   ShaderBindingType type;
   ResourceAccess access;
   ShaderStageFlags shader_stages;
   u32 count;
};

struct BindingBlockLayout
{
   Name name;
   std::vector<BindingLayout> bindings;
};

struct PushConstantDesc
{
   graphics_api::PipelineStageFlags flags;
   u32 size;

   [[nodiscard]] PipelineHash hash() const;
};

struct GraphicPipelineState
{
   std::optional<VertexShaderName> vertex_shader;
   std::optional<FragmentShaderName> fragment_shader;
   std::optional<HullShaderName> hull_shader;
   std::optional<DomainShaderName> domain_shader;
   VertexLayout vertex_layout;
   DescriptorState descriptor_state;
   std::vector<Format> render_target_formats;
   std::optional<Format> depth_target_format;
   graphics_api::VertexTopology vertex_topology{graphics_api::VertexTopology::TriangleList};
   graphics_api::DepthTestMode depth_test_mode{graphics_api::DepthTestMode::Enabled};
   std::vector<PushConstantDesc> push_constants;
   float line_width{1.0f};
   bool is_blending_enabled{true};
   u32 tesselation_control_points{0};

   [[nodiscard]] PipelineHash hash() const;
};

struct ComputePipelineState
{
   std::optional<ComputeShaderName> compute_shader;
   DescriptorState descriptor_state;
   std::vector<BindingBlockLayout> binding_blocks;
   std::vector<PushConstantDesc> push_constants;

   [[nodiscard]] PipelineHash hash() const;
};

enum class RayTracingShaderGroupType
{
   General,
   Triangles,
   Procedural,
};

struct RayTracingShaderGroup
{
   RayTracingShaderGroupType type;
   std::optional<ResourceName> general_shader;
   std::optional<RayClosestHitShaderName> closest_hit_shader;

   [[nodiscard]] PipelineHash hash() const;
};

struct RayTracingPipelineState
{
   std::optional<RayGenShaderName> ray_gen_shader;
   std::vector<RayClosestHitShaderName> ray_closest_hit_shaders;
   std::vector<RayMissShaderName> ray_miss_shaders;
   DescriptorState descriptor_state;
   std::vector<PushConstantDesc> push_constants;
   u32 max_recursion{1};
   std::vector<RayTracingShaderGroup> shader_groups;

   void reset();
   [[nodiscard]] std::vector<Name> shader_bindings() const;
   [[nodiscard]] PipelineHash hash() const;
};

struct FromLastFrame
{
   Name name;
};

struct External
{
   Name name;
};

struct TextureMip
{
   Name name;
   u32 mip_level;
};

using TextureRef = std::variant<TextureName, Name, FromLastFrame, External, TextureMip, const graphics_api::Texture*>;
using BufferRef = std::variant<const graphics_api::Buffer*, Name, FromLastFrame, External>;

struct ExecutionBarrier
{
   graphics_api::PipelineStageFlags src_stage_flags{};
   graphics_api::PipelineStageFlags dst_stage_flags{};
};

struct BufferBarrier
{
   BufferRef buffer_ref;
   graphics_api::PipelineStageFlags src_stage_flags{};
   graphics_api::PipelineStageFlags dst_stage_flags{};
   graphics_api::BufferAccessFlags src_buffer_access{};
   graphics_api::BufferAccessFlags dst_buffer_access{};
};

struct TextureBarrier
{
   TextureRef texture_ref;
   graphics_api::PipelineStageFlags src_stage_flags{};
   graphics_api::PipelineStageFlags dst_stage_flags{};
   graphics_api::TextureState src_state{};
   graphics_api::TextureState dst_state{};
   u32 base_mip_level{0};
   u32 mip_level_count{1};
};

enum class Status
{
   Success,
   NoSystemModule,
   NoSupportedDevice,
   BrokenDisplay,
   OutOfDeviceMemory,
   OutOfHostMemory,
   InvalidArgument,
   ShaderNotFound,
   ResourceNotFound,
   Unsupported,
};

template<typename T>
using Result = std::expected<T, Status>;

using EmptyResult = Result<std::monostate>;

constexpr EmptyResult OK = EmptyResult{};


enum class TextureUsage
{
   None = 0,
   TransferSrc = (1 << 0),
   TransferDst = (1 << 1),
   Sampled = (1 << 2),
   RenderTarget = (1 << 3),
   DepthTarget = (1 << 4),
   Transient = (1 << 5),
   Storage = (1 << 6),
};

TRIGLAV_DECL_FLAGS(TextureUsage)

struct TextureCreateInfo
{
   Format format;
   Vector2u dimensions;
   TextureUsageFlags usage;
   int mip_count;
};

struct Texture
{
   uintptr_t address[2];
};

enum class BufferUsage
{
   None = 0,
   Stage = (1 << 0),
   TransferSrc = (1 << 1),
   TransferDst = (1 << 2),
   ConstantBuffer = (1 << 3),
   VertexBuffer = (1 << 4),
   IndexBuffer = (1 << 5),
   UnorderedAccess = (1 << 6),
   AccelerationStructure = (1 << 7),
   AccelerationStructureRead = (1 << 8),
   ShaderBindingTable = (1 << 9),
   Indirect = (1 << 10),
};

TRIGLAV_DECL_FLAGS(BufferUsage)

struct BufferCreateInfo
{
   mem_size buffer_size;
   BufferUsageFlags usage;
};

struct Buffer
{
   uintptr_t address;
};

struct SamplerState
{
   uintptr_t address;
};

struct JobHandle
{
   uintptr_t address;
};

struct GraphHandle
{
   uintptr_t address;
};

enum class Backend
{
   Vulkan,
   D3D12,
   Metal,
};

struct GenericResourceList
{
   union
   {
      std::span<Buffer> buffers;
      std::span<Texture> textures;
      std::span<SamplerState> sampler_states;
   };
};

struct BindingBlockCreateInfo
{
   BindingBlockLayout layout;
   std::span<GenericResourceList> resource_list;
};

struct BindingBlock
{
   uintptr_t address;
};

struct DynamicBinding
{
   Name binding_name;
   Name bound_resource;
   ShaderBindingType binding_type;
};

struct DynamicBindingBlock
{
   std::vector<DynamicBinding> bindings;
};

inline u32 calculate_mip_count(const Vector2i& dims)
{
   return static_cast<int>(std::floor(std::log2(std::max(dims.x, dims.y)))) + 1;
}

inline Name make_rt_shader_name(const ResourceName res_name)
{
   return res_name.name() * static_cast<u64>(res_name.type());
}

VertexLayout vertex_layout_from_components(geometry::VertexComponentFlags flags);
VertexLayout vertex_layout_from_components_for_depth_only(geometry::VertexComponentFlags flags);

namespace literals {

constexpr FromLastFrame operator""_last_frame(const char* value, const std::size_t count)
{
   return FromLastFrame{detail::hash_string(std::string_view(value, count))};
}

constexpr External operator""_external(const char* value, const std::size_t count)
{
   return External{detail::hash_string(std::string_view(value, count))};
}

}// namespace literals

}// namespace triglav::render_core
