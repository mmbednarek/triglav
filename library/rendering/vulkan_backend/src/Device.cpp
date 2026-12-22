#include "Device.hpp"

#include "DescriptorSetWriter.hpp"
#include "DispatchTable.hpp"
#include "FinalizePass.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"
#include "Image.hpp"
#include "Job.hpp"
#include "Util.hpp"

#include "src/BarrierInsertionPass.hpp"
#include "triglav/render_core/CompilationContext.hpp"
#include "triglav/render_core/PipelineConstructPass.hpp"
#include "triglav/render_core/RenderCore.hpp"
#include "vulkan/vulkan_core.h"

#include <expected>
#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

namespace ren = render_core;

namespace {

void tex_info_to_vulkan(const ren::TextureCreateInfo& info, VkImageCreateInfo& out)
{
   out.format = map_format(info.format);
   out.extent = VkExtent3D{info.dimensions.x, info.dimensions.y, 1};
   out.imageType = VK_IMAGE_TYPE_2D;
   out.mipLevels = info.mip_count;
   out.arrayLayers = 1;
   out.tiling = VK_IMAGE_TILING_OPTIMAL;
   out.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
   out.samples = VK_SAMPLE_COUNT_1_BIT;
   out.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
   out.usage = map_texture_usage_flags(info.usage);
}

void buffer_info_to_vulkan(const ren::BufferCreateInfo& info, VkBufferCreateInfo& out)
{
   out.size = info.buffer_size;
   out.usage = map_buffer_usage_flags(info.usage);
   out.sharingMode = VK_SHARING_MODE_EXCLUSIVE;
}

}// namespace

Device::Device(const VkPhysicalDevice physical_device, const VkDevice device) :
    m_physical_device(physical_device),
    m_device(device)
{
}

Device::~Device()
{
   vk().destroy_device(m_device, alloc_cbs());
}

ren::EmptyResult Device::create_textures(std::span<const ren::TextureCreateInfo> create_infos, std::span<ren::Texture> out_textures)
{
   if (create_infos.size() != out_textures.size())
      return std::unexpected(ren::Status::InvalidArgument);

   VkImageCreateInfo vk_create_info{VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO};

   VmaAllocationCreateInfo alloc_create_info{};
   alloc_create_info.usage = VMA_MEMORY_USAGE_AUTO;

   auto out_it = out_textures.begin();
   for (const auto& info : create_infos) {
      tex_info_to_vulkan(info, vk_create_info);

      Image image{};
      VmaAllocation allocation;
      const auto res = vmaCreateImage(gs().vma_allocator, &vk_create_info, &alloc_create_info, &image.image, &allocation, nullptr);
      if (res != VK_SUCCESS) {
         return std::unexpected(map_vulkan_result(res));
      }

      // TODO: Create an image view

      *out_it = image.to_texture();
      m_vma_allocations[out_it->address[0]] = allocation;
      ++out_it;
   }

   return ren::OK;
}

render_core::EmptyResult Device::destroy_textures(const std::span<const render_core::Texture> textures)
{
   for (const auto tex : textures) {
      const Image vk_image = Image::from_texture(tex);
      const auto alloc = m_vma_allocations[tex.address[0]];
      vmaDestroyImage(gs().vma_allocator, vk_image.image, alloc);
      m_vma_allocations.erase(tex.address[0]);
   }

   return ren::OK;
}

ren::EmptyResult Device::create_buffers(const std::span<const ren::BufferCreateInfo> create_infos, const std::span<ren::Buffer> out_buffers)
{
   if (create_infos.size() != out_buffers.size())
      return std::unexpected(ren::Status::InvalidArgument);

   VkBufferCreateInfo vk_create_info{VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO};

   VmaAllocationCreateInfo alloc_create_info{};
   alloc_create_info.usage = VMA_MEMORY_USAGE_AUTO;

   auto out_it = out_buffers.begin();
   for (const auto& info : create_infos) {
      buffer_info_to_vulkan(info, vk_create_info);

      if (info.usage & ren::BufferUsage::Stage) {
         alloc_create_info.flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
      } else {
         alloc_create_info.flags = {};
      }

      VkBuffer buffer;
      VmaAllocation allocation;
      const auto res = vmaCreateBuffer(gs().vma_allocator, &vk_create_info, &alloc_create_info, &buffer, &allocation, nullptr);
      if (res != VK_SUCCESS) {
         return std::unexpected(map_vulkan_result(res));
      }
      *out_it = std::bit_cast<ren::Buffer>(buffer);
      m_vma_allocations[out_it->address] = allocation;
      ++out_it;
   }

   return ren::OK;
}

render_core::EmptyResult Device::destroy_buffers(const std::span<const render_core::Buffer> buffers)
{
   for (const auto buffer : buffers) {
      const VkBuffer vk_buffer = std::bit_cast<VkBuffer>(buffer);
      const auto alloc = m_vma_allocations[buffer.address];
      vmaDestroyBuffer(gs().vma_allocator, vk_buffer, alloc);
      m_vma_allocations.erase(buffer.address);
   }

   return ren::OK;
}

ren::EmptyResult Device::create_binding_blocks(const std::span<const render_core::BindingBlockCreateInfo> create_infos,
                                               const std::span<render_core::BindingBlock> out_blocks)
{
   if (create_infos.size() != out_blocks.size())
      return std::unexpected(render_core::Status::InvalidArgument);

   std::span<VkDescriptorSet> desc_sets{reinterpret_cast<VkDescriptorSet*>(out_blocks.data()), out_blocks.size()};
   auto res = gs().general_descriptor_allocator->allocate_descriptor_sets({&create_infos[0].layout, create_infos.size()}, desc_sets);
   if (!res.has_value())
      return std::unexpected(res.error());

   DescriptorSetWriter set_writer(m_device);

   for (u32 info_id = 0; info_id < create_infos.size(); ++info_id) {
      const auto& create_info = create_infos[info_id];
      for (u32 resource_id = 0; resource_id < create_info.resource_list.size(); ++resource_id) {
         const auto& binding_layout = create_info.layout.bindings[resource_id];
         const auto& resource_list = create_info.resource_list[resource_id];
         switch (binding_layout.type) {
         case render_core::ShaderBindingType::Texture2D: {
            const auto image_layout = map_shader_image_layout(binding_layout.access);
            std::vector<VkDescriptorImageInfo> image_infos(resource_list.textures.size());
            for (u32 tid = 0; tid < resource_list.textures.size(); ++tid) {
               auto& info = image_infos[tid];
               info.sampler = VK_NULL_HANDLE;
               info.imageView = Image::from_texture(resource_list.textures[0]).default_view;
               info.imageLayout = image_layout;
            }
            set_writer.write_images(resource_id, desc_sets[info_id], map_descriptor_type(binding_layout.type, binding_layout.access),
                                    image_infos);
            break;
         }
         case render_core::ShaderBindingType::SamplerState: {
            std::vector<VkDescriptorImageInfo> image_infos(resource_list.textures.size());
            for (u32 sid = 0; sid < resource_list.textures.size(); ++sid) {
               auto& info = image_infos[sid];
               info.sampler = std::bit_cast<VkSampler>(resource_list.sampler_states[sid]);
               info.imageView = VK_NULL_HANDLE;
               info.imageLayout = VK_IMAGE_LAYOUT_UNDEFINED;
            }
            set_writer.write_images(resource_id, desc_sets[info_id], map_descriptor_type(binding_layout.type, binding_layout.access),
                                    image_infos);
            break;
         }
         case render_core::ShaderBindingType::ConstantBuffer:
            [[fallthrough]];
         case render_core::ShaderBindingType::StructuredBuffer: {
            std::vector<VkDescriptorBufferInfo> buffer_infos(resource_list.buffers.size());
            for (u32 bid = 0; bid < resource_list.buffers.size(); ++bid) {
               auto& info = buffer_infos[bid];
               info.buffer = std::bit_cast<VkBuffer>(resource_list.buffers[bid]);
               info.offset = 0;
               info.range = VK_WHOLE_SIZE;
            }
            set_writer.write_buffers(resource_id, desc_sets[info_id], map_descriptor_type(binding_layout.type, binding_layout.access),
                                     buffer_infos);
            break;
         }
         case render_core::ShaderBindingType::AccelerationStructure:
            assert(false && "Not supported");
            break;
         }
      }
   }

   set_writer.finalize();

   return ren::OK;
}

ren::EmptyResult Device::destroy_binding_blocks(std::span<const ren::BindingBlock> /*binding_blocks*/)
{
   // TODO: Implement
   return ren::OK;
}

render_core::Result<void*> Device::map_buffer(const render_core::Buffer buffer)
{
   void* out;
   const auto result = vmaMapMemory(gs().vma_allocator, m_vma_allocations[buffer.address], &out);
   if (result != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(result));
   return out;
}

render_core::EmptyResult Device::unmap_buffer(const render_core::Buffer buffer)
{
   vmaUnmapMemory(gs().vma_allocator, m_vma_allocations[buffer.address]);
   return ren::OK;
}

ren::Result<ren::JobHandle> Device::compile_job(ren::CompilationContext& context)
{
   ren::PipelineConstructPass pass(context.cmd_list);
   pass.run();

   auto cmd_pool = gs().queue_manager->graphics_command_pool();
   VkCommandBufferAllocateInfo allocate_info{VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO};
   allocate_info.commandBufferCount = 1;
   allocate_info.commandPool = cmd_pool;
   allocate_info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

   VkResult res;

   BarrierInsertionPass barrier_insertion_pass(context);
   barrier_insertion_pass.run();

   VkCommandBuffer cmd_buffer;
   res = vk().allocate_command_buffers(device(), &allocate_info, &cmd_buffer);
   if (res != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(res));


   VkCommandBufferBeginInfo begin_info{VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO};
   res = vk().begin_command_buffer(cmd_buffer, &begin_info);
   if (res != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(res));

   FinalizePass finalize_pass(context, cmd_buffer);
   finalize_pass.run();

   res = vk().end_command_buffer(cmd_buffer);
   if (res != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(res));

   GraphicsJob* job = new GraphicsJob();
   job->command_buffer = cmd_buffer;

   return ren::JobHandle{std::bit_cast<uintptr_t>(job)};
}

render_core::Result<render_core::GraphHandle> Device::compile_graph(const render_core::GraphBuilder& /*builder*/)
{
   return std::unexpected(render_core::Status::InvalidArgument);
}

render_core::EmptyResult Device::destroy_jobs(std::span<const render_core::JobHandle> /*jobs*/)
{
   // TODO: Implement
   return ren::OK;
}

render_core::EmptyResult Device::execute_and_await(const render_core::JobHandle job)
{
   const auto graphics_job = std::bit_cast<GraphicsJob*>(job.address);

   VkSubmitInfo submit_info{VK_STRUCTURE_TYPE_SUBMIT_INFO};
   submit_info.waitSemaphoreCount = 0;
   submit_info.signalSemaphoreCount = 0;
   submit_info.commandBufferCount = 1;
   submit_info.pCommandBuffers = &graphics_job->command_buffer;

   VkFenceCreateInfo fence_info{VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
   VkFence fence;
   VkResult result = vk().create_fence(m_device, &fence_info, alloc_cbs(), &fence);
   if (result != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(result));

   auto queue_access = gs().queue_manager->next_graphics_queue().access();
   result = vk().queue_submit(*queue_access, 1, &submit_info, fence);

   vk().wait_for_fences(m_device, 1, &fence, VK_TRUE, 1000000);

   vk().destroy_fence(m_device, fence, alloc_cbs());

   if (result != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(result));

   return ren::OK;
}

render_core::Result<const render_core::BindingBlockCreateInfo*>
Device::get_binding_block_create_info(render_core::BindingBlock binding_block)
{
   auto it = m_binding_block_create_infos.find(binding_block.address);
   if (it == m_binding_block_create_infos.end())
      return std::unexpected(render_core::Status::ResourceNotFound);

   return &it->second;
}

VkDevice Device::logical() const
{
   return m_device;
}

VkPhysicalDevice Device::physical() const
{
   return m_physical_device;
}

}// namespace triglav::vulkan_backend