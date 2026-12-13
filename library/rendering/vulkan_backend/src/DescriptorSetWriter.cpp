#include "DescriptorSetWriter.hpp"

#include "DispatchTable.hpp"

#include <cassert>

namespace triglav::vulkan_backend {

constexpr uintptr_t IMAGE_PENDING_ADDRESS = 0xC0FFE0000ULL;
constexpr uintptr_t BUFFER_PENDING_ADDRESS = 0xBEEF0000ULL;

DescriptorSetWriter::DescriptorSetWriter(VkDevice device) :
    m_device(device)
{
}

void DescriptorSetWriter::write_images(const u32 binding_index, const VkDescriptorSet desc_set, const VkDescriptorType desc_type,
                                       std::span<const VkDescriptorImageInfo> infos)
{
   m_descriptor_image_infos.append_range(infos);

   VkWriteDescriptorSet desc_write{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
   desc_write.descriptorType = desc_type;
   desc_write.descriptorCount = infos.size();
   desc_write.dstArrayElement = 0;
   desc_write.dstBinding = binding_index;
   desc_write.dstSet = desc_set;
   desc_write.pImageInfo = reinterpret_cast<VkDescriptorImageInfo*>(IMAGE_PENDING_ADDRESS);// To be filled out at the end

   m_descriptor_write_offsets.emplace_back(m_descriptor_image_infos.size() - infos.size());
   m_descriptor_writes.emplace_back(desc_write);
}

void DescriptorSetWriter::write_buffers(const u32 binding_index, const VkDescriptorSet desc_set, const VkDescriptorType desc_type,
                                        std::span<const VkDescriptorBufferInfo> infos)
{
   m_descriptor_buffer_infos.append_range(infos);

   VkWriteDescriptorSet desc_write{VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET};
   desc_write.descriptorType = desc_type;
   desc_write.descriptorCount = infos.size();
   desc_write.dstArrayElement = 0;
   desc_write.dstBinding = binding_index;
   desc_write.dstSet = desc_set;
   desc_write.pBufferInfo = reinterpret_cast<VkDescriptorBufferInfo*>(BUFFER_PENDING_ADDRESS);// To be filled out at the end

   m_descriptor_write_offsets.emplace_back(m_descriptor_buffer_infos.size() - infos.size());
   m_descriptor_writes.emplace_back(desc_write);
}

void DescriptorSetWriter::finalize()
{
   assert(m_descriptor_writes.size() == m_descriptor_write_offsets.size());
   for (u32 i = 0; i < m_descriptor_writes.size(); ++i) {
      if (m_descriptor_writes[i].pImageInfo == reinterpret_cast<VkDescriptorImageInfo*>(IMAGE_PENDING_ADDRESS)) {
         m_descriptor_writes[i].pImageInfo = m_descriptor_image_infos.data() + m_descriptor_write_offsets[i];
      } else if (m_descriptor_writes[i].pBufferInfo == reinterpret_cast<VkDescriptorBufferInfo*>(BUFFER_PENDING_ADDRESS)) {
         m_descriptor_writes[i].pBufferInfo = m_descriptor_buffer_infos.data() + m_descriptor_write_offsets[i];
      }
   }

   vk().update_descriptor_sets(m_device, m_descriptor_writes.size(), m_descriptor_writes.data(), 0, nullptr);
   m_descriptor_writes.clear();
   m_descriptor_write_offsets.clear();
   m_descriptor_buffer_infos.clear();
   m_descriptor_image_infos.clear();
}

}// namespace triglav::vulkan_backend
