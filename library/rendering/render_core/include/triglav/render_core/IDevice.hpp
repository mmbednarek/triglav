#pragma once

#include "CompilationContext.hpp"
#include "GraphBuilder.hpp"
#include "RenderCore.hpp"

#include <span>

namespace triglav::render_core {

class IDevice
{
 public:
   virtual ~IDevice() = default;

   [[nodiscard]] virtual EmptyResult create_textures(std::span<const TextureCreateInfo> create_infos, std::span<Texture> out_textures) = 0;
   [[nodiscard]] virtual EmptyResult destroy_textures(std::span<const Texture> textures) = 0;

   [[nodiscard]] virtual EmptyResult create_buffers(std::span<const BufferCreateInfo> create_infos, std::span<Buffer> out_buffers) = 0;
   [[nodiscard]] virtual EmptyResult destroy_buffers(std::span<const Buffer> buffers) = 0;

   [[nodiscard]] virtual EmptyResult create_binding_blocks(std::span<const BindingBlockCreateInfo> create_infos,
                                                           std::span<BindingBlock> out_blocks) = 0;
   [[nodiscard]] virtual EmptyResult destroy_binding_blocks(std::span<const BindingBlock> binding_blocks) = 0;

   [[nodiscard]] virtual Result<void*> map_buffer(Buffer buffer) = 0;
   [[nodiscard]] virtual EmptyResult unmap_buffer(Buffer buffer) = 0;

   [[nodiscard]] virtual Result<JobHandle> compile_job(CompilationContext& context) = 0;
   [[nodiscard]] virtual Result<GraphHandle> compile_graph(const GraphBuilder& builder) = 0;
   [[nodiscard]] virtual EmptyResult execute_and_await(JobHandle job) = 0;
   [[nodiscard]] virtual EmptyResult destroy_jobs(std::span<const JobHandle> jobs) = 0;
};

}// namespace triglav::render_core