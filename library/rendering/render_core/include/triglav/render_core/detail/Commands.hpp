#pragma once

#include "../RenderCore.hpp"
#include "Descriptors.hpp"
#include "triglav/graphics_api/GraphicsApi.hpp"

#define TG_RENDER_COMMAND_LIST          \
   TG_CMD(BindGraphicsPipeline)         \
   TG_CMD(BindComputePipeline)          \
   TG_CMD(BindRayTracingPipeline)       \
   TG_CMD(BindDescriptors)              \
   TG_CMD(BindVertexBuffer)             \
   TG_CMD(BindIndexBuffer)              \
   TG_CMD(BindShader)                   \
   TG_CMD(BindTexture)                  \
   TG_CMD(BindBuffer)                   \
   TG_CMD(BindSamplerState)             \
   TG_CMD(BindVertexLayout)             \
   TG_CMD(PlaceTextureBarrier)          \
   TG_CMD(PlaceBufferBarrier)           \
   TG_CMD(DrawPrimitives)               \
   TG_CMD(DrawIndexedPrimitives)        \
   TG_CMD(DrawIndexedIndirectWithCount) \
   TG_CMD(DrawIndirectWithCount)        \
   TG_CMD(Dispatch)                     \
   TG_CMD(DispatchIndirect)             \
   TG_CMD(CopyTextureToBuffer)          \
   TG_CMD(CopyBufferToTexture)          \
   TG_CMD(CopyBuffer)                   \
   TG_CMD(CopyTexture)                  \
   TG_CMD(CopyTextureRegion)            \
   TG_CMD(BlitTexture)                  \
   TG_CMD(FillBuffer)                   \
   TG_CMD(BeginRenderPass)              \
   TG_CMD(EndRenderPass)                \
   TG_CMD(BeginDebugLabel)              \
   TG_CMD(EndDebugLabel)                \
   TG_CMD(ImportTexture)                \
   TG_CMD(ExportTexture)                \
   TG_CMD(ImportBuffer)                 \
   TG_CMD(ExportBuffer)                 \
   TG_CMD(PushConstant)                 \
   TG_CMD(TraceRays)                    \
   TG_CMD(ResetQueries)                 \
   TG_CMD(QueryTimestamp)               \
   TG_CMD(BeginQuery)                   \
   TG_CMD(EndQuery)                     \
   TG_CMD(SetViewport)

namespace triglav::render_core::detail {

enum class CommandID
{
#define TG_CMD(cmd) cmd,
   TG_RENDER_COMMAND_LIST
#undef TG_CMD
};

struct PassRenderTarget
{
   Name texture_name;
   graphics_api::ClearValue clear_value{};
   graphics_api::AttachmentAttributeFlags flags;
};

namespace cmd {

struct BindGraphicsPipeline
{
   static constexpr CommandID ID = CommandID::BindGraphicsPipeline;
   GraphicPipelineState pso;
};

struct BindComputePipeline
{
   static constexpr CommandID ID = CommandID::BindComputePipeline;
   ComputePipelineState pso;
};

struct BindRayTracingPipeline
{
   static constexpr CommandID ID = CommandID::BindRayTracingPipeline;
   RayTracingPipelineState pso;
};


struct BindDescriptors
{
   static constexpr CommandID ID = CommandID::BindDescriptors;
   std::vector<std::optional<DescriptorAndStage>> descriptors{};
};

struct BindVertexBuffer
{
   static constexpr CommandID ID = CommandID::BindVertexBuffer;
   BufferRef buff_ref{};
};

struct BindIndexBuffer
{
   static constexpr CommandID ID = CommandID::BindIndexBuffer;
   BufferRef buff_ref{};
};

struct BindShader
{
   static constexpr CommandID ID = CommandID::BindShader;
   ShaderStage target_stage;
   ResourceName shader_name;
};

struct BindTexture
{
   static constexpr CommandID ID = CommandID::BindTexture;

   Name shader_property;
   Name texture;
   ShaderStageFlags shader_stages;
   ResourceAccessFlags access;
};

struct BindBuffer
{
   static constexpr CommandID ID = CommandID::BindBuffer;

   Name shader_property;
   Name buffer;
   ShaderStageFlags shader_stages;
   ResourceAccessFlags access;
};

struct BindSamplerState
{
   static constexpr CommandID ID = CommandID::BindSamplerState;

   Name shader_property;
   Name sampler_state;
   ShaderStageFlags shader_stages;
   ResourceAccessFlags access;
};

struct BindVertexLayout
{
   static constexpr CommandID ID = CommandID::BindVertexLayout;

   VertexLayout vertex_layout;
};

struct PlaceTextureBarrier
{
   static constexpr CommandID ID = CommandID::PlaceTextureBarrier;
   std::unique_ptr<TextureBarrier> barrier;

   PlaceTextureBarrier() = default;

   explicit PlaceTextureBarrier(std::unique_ptr<TextureBarrier> barrier) :
       barrier(std::move(barrier))
   {
   }

   PlaceTextureBarrier(PlaceTextureBarrier&&) noexcept = default;
   PlaceTextureBarrier& operator=(PlaceTextureBarrier&&) noexcept = default;

   PlaceTextureBarrier(const PlaceTextureBarrier& other) :
       barrier(std::make_unique<TextureBarrier>(*other.barrier))
   {
   }

   PlaceTextureBarrier& operator=(const PlaceTextureBarrier& other)
   {
      barrier = std::make_unique<TextureBarrier>(*other.barrier);
      return *this;
   }
};

struct PlaceBufferBarrier
{
   static constexpr CommandID ID = CommandID::PlaceBufferBarrier;
   std::unique_ptr<BufferBarrier> barrier;

   PlaceBufferBarrier() = default;

   explicit PlaceBufferBarrier(std::unique_ptr<BufferBarrier> barrier) :
       barrier(std::move(barrier))
   {
   }

   ~PlaceBufferBarrier() = default;

   PlaceBufferBarrier(PlaceBufferBarrier&&) noexcept = default;
   PlaceBufferBarrier& operator=(PlaceBufferBarrier&&) noexcept = default;

   PlaceBufferBarrier(const PlaceBufferBarrier& other) :
       barrier(std::make_unique<BufferBarrier>(*other.barrier))
   {
   }

   PlaceBufferBarrier& operator=(const PlaceBufferBarrier& other)
   {
      barrier = std::make_unique<BufferBarrier>(*other.barrier);
      return *this;
   }
};

struct DrawPrimitives
{
   static constexpr CommandID ID = CommandID::DrawPrimitives;
   u32 vertex_count{};
   u32 vertex_offset{};
   u32 instance_count{};
   u32 instance_offset{};
};

struct DrawIndexedPrimitives
{
   static constexpr CommandID ID = CommandID::DrawIndexedPrimitives;
   u32 index_count{};
   u32 index_offset{};
   u32 vertex_offset{};
   u32 instance_count{};
   u32 instance_offset{};
};

struct DrawIndexedIndirectWithCount
{
   static constexpr CommandID ID = CommandID::DrawIndexedIndirectWithCount;
   BufferRef draw_call_buffer{};
   BufferRef count_buffer{};
   u32 max_draw_calls{};
   u32 stride{};
   u32 count_buffer_offset{};
};

struct DrawIndirectWithCount
{
   static constexpr CommandID ID = CommandID::DrawIndirectWithCount;
   BufferRef draw_call_buffer{};
   BufferRef count_buffer{};
   u32 max_draw_calls{};
   u32 stride{};
};

struct Dispatch
{
   static constexpr CommandID ID = CommandID::Dispatch;
   Vector3i dims;
};

struct DispatchIndirect
{
   static constexpr CommandID ID = CommandID::DispatchIndirect;
   BufferRef indirect_buffer{};
};

struct CopyTextureToBuffer
{
   static constexpr CommandID ID = CommandID::CopyTextureToBuffer;
   TextureRef src_texture;
   BufferRef dst_buffer;
};

struct CopyBufferToTexture
{
   static constexpr CommandID ID = CommandID::CopyBufferToTexture;
   BufferRef src_buffer;
   TextureRef dst_texture;
};

struct CopyBuffer
{
   static constexpr CommandID ID = CommandID::CopyBuffer;
   BufferRef src_buffer;
   BufferRef dst_buffer;
};

struct CopyTexture
{
   static constexpr CommandID ID = CommandID::CopyTexture;
   TextureRef src_texture;
   TextureRef dst_texture;
};

struct CopyTextureRegion
{
   static constexpr CommandID ID = CommandID::CopyTextureRegion;
   TextureRef src_texture;
   Vector2i src_offset;
   TextureRef dst_texture;
   Vector2i dst_offset;
   Vector2i size;
};

struct BlitTexture
{
   static constexpr CommandID ID = CommandID::BlitTexture;
   TextureRef src_texture;
   TextureRef dst_texture;
};

struct FillBuffer
{
   static constexpr CommandID ID = CommandID::FillBuffer;
   Name buff_name{};
   std::vector<u8> data{};
};

struct BeginRenderPass
{
   static constexpr CommandID ID = CommandID::BeginRenderPass;
   Name pass_name;
   std::vector<PassRenderTarget> render_targets;
};

struct EndRenderPass
{
   static constexpr CommandID ID = CommandID::EndRenderPass;
};

struct BeginDebugLabel
{
   static constexpr CommandID ID = CommandID::BeginDebugLabel;
   std::string debug_label;
   Vector4 color;
};

struct EndDebugLabel
{
   static constexpr CommandID ID = CommandID::EndDebugLabel;
};

struct IfEnabledCond
{
   Name flag;
};

struct IfDisabledCond
{
   Name flag;
};

struct EndIfCond
{};

struct ImportTexture
{
   static constexpr CommandID ID = CommandID::ImportTexture;
   Name tex_name;
   std::optional<Texture> texture;
};

struct ExportTexture
{
   static constexpr CommandID ID = CommandID::ExportTexture;
   Name tex_name;
   graphics_api::PipelineStage pipeline_stage;
   graphics_api::TextureState state;
};

struct ImportBuffer
{
   static constexpr CommandID ID = CommandID::ImportBuffer;
   Name buffer_name;
   std::optional<Buffer> buffer;
};

struct ExportBuffer
{
   static constexpr CommandID ID = CommandID::ExportBuffer;
   Name buff_name;
   graphics_api::PipelineStage pipeline_stage;
   graphics_api::BufferAccess access;
};

struct PushConstant
{
   static constexpr CommandID ID = CommandID::PushConstant;
   graphics_api::PipelineStageFlags stage_flags;
   std::vector<u8> data;
};

struct TraceRays
{
   static constexpr CommandID ID = CommandID::TraceRays;
   RayTracingPipelineState state;
   Vector3i dimensions;
};

struct ResetQueries
{
   static constexpr CommandID ID = CommandID::ResetQueries;
   u32 offset;
   u32 count;
   bool should_reset_timestamp_query_pool;
};

struct QueryTimestamp
{
   static constexpr CommandID ID = CommandID::QueryTimestamp;
   u32 index;
   bool is_closing;
};

struct BeginQuery
{
   static constexpr CommandID ID = CommandID::BeginQuery;
   u32 index;
};

struct EndQuery
{
   static constexpr CommandID ID = CommandID::EndQuery;
   u32 index;
};

struct SetViewport
{
   static constexpr CommandID ID = CommandID::SetViewport;
   Vector4 dimensions;
   float min_depth;
   float max_depth;
};

}// namespace cmd

using Command = std::variant<cmd::BindGraphicsPipeline, cmd::BindComputePipeline, cmd::BindRayTracingPipeline, cmd::DrawPrimitives,
                             cmd::DrawIndexedPrimitives, cmd::DrawIndexedIndirectWithCount, cmd::DrawIndirectWithCount, cmd::Dispatch,
                             cmd::DispatchIndirect, cmd::BindDescriptors, cmd::BindVertexBuffer, cmd::BindIndexBuffer,
                             cmd::CopyTextureToBuffer, cmd::CopyBufferToTexture, cmd::CopyBuffer, cmd::CopyTexture, cmd::CopyTextureRegion,
                             cmd::BlitTexture, cmd::PlaceTextureBarrier, cmd::PlaceBufferBarrier, cmd::FillBuffer, cmd::BeginRenderPass,
                             cmd::EndRenderPass, cmd::IfEnabledCond, cmd::IfDisabledCond, cmd::EndIfCond, cmd::ExportTexture,
                             cmd::ExportBuffer, cmd::PushConstant, cmd::TraceRays, cmd::ResetQueries, cmd::QueryTimestamp, cmd::BeginQuery,
                             cmd::EndQuery, cmd::SetViewport, cmd::BeginDebugLabel, cmd::EndDebugLabel>;

}// namespace triglav::render_core::detail
