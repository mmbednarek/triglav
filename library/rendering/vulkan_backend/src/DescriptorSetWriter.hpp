#pragma once

#include "triglav/Int.hpp"
#include "vulkan/vulkan_core.h"

#include <vector>
#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

class DescriptorSetWriter
{
 public:
   DescriptorSetWriter(VkDevice device);

   void write_image(u32 binding_index, VkDescriptorSet desc_set, VkDescriptorType desc_type, const VkDescriptorImageInfo& info);
   void write_buffer(u32 binding_index, VkDescriptorSet desc_set, VkDescriptorType desc_type, const VkDescriptorBufferInfo& info);

   void finalize();

 private:
   VkDevice m_device;
   std::vector<VkDescriptorBufferInfo> m_descriptor_buffer_infos{};
   std::vector<VkDescriptorImageInfo> m_descriptor_image_infos{};
   std::vector<VkWriteDescriptorSet> m_descriptor_writes{};
};

}// namespace triglav::vulkan_backend
