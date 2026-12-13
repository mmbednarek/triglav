#pragma once

#include "triglav/Int.hpp"

#include <span>
#include <vector>
#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

class DescriptorSetWriter
{
 public:
   DescriptorSetWriter(VkDevice device);

   void write_images(u32 binding_index, VkDescriptorSet desc_set, VkDescriptorType desc_type, std::span<const VkDescriptorImageInfo> infos);
   void write_buffers(u32 binding_index, VkDescriptorSet desc_set, VkDescriptorType desc_type,
                      std::span<const VkDescriptorBufferInfo> infos);

   void finalize();

 private:
   VkDevice m_device;
   std::vector<VkDescriptorBufferInfo> m_descriptor_buffer_infos{};
   std::vector<VkDescriptorImageInfo> m_descriptor_image_infos{};
   std::vector<VkWriteDescriptorSet> m_descriptor_writes{};
   std::vector<mem_size> m_descriptor_write_offsets{};
};

}// namespace triglav::vulkan_backend
