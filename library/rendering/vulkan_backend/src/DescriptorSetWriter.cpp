#include "DescriptorSetWriter.hpp"

#include "DispatchTable.hpp"

#include <vulkan/vulkan_core.h>

namespace triglav::vulkan_backend {

DescriptorSetWriter::DescriptorSetWriter(VkDevice device) :
    m_device(device)
{
}

void DescriptorSetWriter::write_image(u32 binding_index, VkDescriptorSet desc_set, VkDescriptorType desc_type,
                                      const VkDescriptorImageInfo& info)
{
   m_descriptor_image_infos.emplace_back(info);

   VkWriteDescriptorSet desc_write{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
   desc_write.descriptorType = desc_type;
   desc_write.descriptorCount = 1;
   desc_write.dstArrayElement = 0;
   desc_write.dstBinding = binding_index;
   desc_write.dstSet = desc_set;
   desc_write.pImageInfo = &m_descriptor_image_infos[m_descriptor_image_infos.size() - 1];

   m_descriptor_writes.emplace_back(desc_write);
}

void DescriptorSetWriter::write_buffer(u32 binding_index, VkDescriptorSet desc_set, VkDescriptorType desc_type,
                                       const VkDescriptorBufferInfo& info)
{
   m_descriptor_buffer_infos.emplace_back(info);

   VkWriteDescriptorSet desc_write{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
   desc_write.descriptorType = desc_type;
   desc_write.descriptorCount = 1;
   desc_write.dstArrayElement = 0;
   desc_write.dstBinding = binding_index;
   desc_write.dstSet = desc_set;
   desc_write.pBufferInfo = &m_descriptor_buffer_infos[m_descriptor_buffer_infos.size() - 1];

   m_descriptor_writes.emplace_back(desc_write);
}

void DescriptorSetWriter::finalize()
{
   vk().update_descriptor_sets(m_device, m_descriptor_writes.size(), m_descriptor_writes.data(), 0, nullptr);
   m_descriptor_writes.clear();
   m_descriptor_buffer_infos.clear();
   m_descriptor_image_infos.clear();
}

}// namespace triglav::vulkan_backend
