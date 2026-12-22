#pragma once

#include "triglav/render_core/IDevice.hpp"
#include "triglav/render_core/RenderCore.hpp"

#include <map>
#include <span>
#include <vk_mem_alloc.h>
#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

class Device : public render_core::IDevice
{
 public:
   Device(VkPhysicalDevice physical_device, VkDevice device);
   ~Device() override;

   TG_DELETE_ALL(Device)

   [[nodiscard]] render_core::EmptyResult create_textures(std::span<const render_core::TextureCreateInfo> create_infos,
                                                          std::span<render_core::Texture> out_textures) override;
   [[nodiscard]] render_core::EmptyResult destroy_textures(std::span<const render_core::Texture> textures) override;

   [[nodiscard]] render_core::EmptyResult create_buffers(std::span<const render_core::BufferCreateInfo> create_infos,
                                                         std::span<render_core::Buffer> out_buffers) override;
   [[nodiscard]] render_core::EmptyResult destroy_buffers(std::span<const render_core::Buffer> buffers) override;

   [[nodiscard]] render_core::EmptyResult create_binding_blocks(std::span<const render_core::BindingBlockCreateInfo> create_infos,
                                                                std::span<render_core::BindingBlock> out_blocks) override;
   [[nodiscard]] render_core::EmptyResult destroy_binding_blocks(std::span<const render_core::BindingBlock> binding_blocks) override;

   [[nodiscard]] render_core::Result<void*> map_buffer(render_core::Buffer buffer) override;
   [[nodiscard]] render_core::EmptyResult unmap_buffer(render_core::Buffer buffer) override;

   [[nodiscard]] render_core::Result<render_core::JobHandle> compile_job(render_core::CompilationContext& context) override;

   [[nodiscard]] render_core::Result<render_core::GraphHandle> compile_graph(const render_core::GraphBuilder& builder) override;

   [[nodiscard]] render_core::EmptyResult destroy_jobs(std::span<const render_core::JobHandle> jobs) override;

   [[nodiscard]] render_core::EmptyResult execute_and_await(render_core::JobHandle job) override;

   [[nodiscard]] render_core::Result<const render_core::BindingBlockCreateInfo*>
   get_binding_block_create_info(render_core::BindingBlock binding_block);

   [[nodiscard]] VkDevice logical() const;
   [[nodiscard]] VkPhysicalDevice physical() const;

 private:
   VkPhysicalDevice m_physical_device;
   VkDevice m_device;

   std::map<std::uintptr_t, VmaAllocation> m_vma_allocations;
   std::map<std::uintptr_t, render_core::BindingBlockCreateInfo> m_binding_block_create_infos;
};

}// namespace triglav::vulkan_backend