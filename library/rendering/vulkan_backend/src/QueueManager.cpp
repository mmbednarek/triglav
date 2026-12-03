#include "QueueManager.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"

#include "triglav/Threading.hpp"
#include "triglav/threading/Threading.hpp"

#include <set>

namespace triglav::vulkan_backend {

QueueFamilyManager::QueueFamilyManager(const u32 queue_family_index, const u32 queue_count) :
    m_queue_family_index(queue_family_index),
    m_queue_count(queue_count),
    m_queues(queue_count)
{
   for (u32 i = 0; i < queue_count; ++i) {
      auto queue_access = m_queues.at(0).access();
      vk().get_device_queue(gs().device->logical(), queue_family_index, i, &(*queue_access));
   }

   m_command_pools.resize(threading::total_thread_count());

   VkCommandPoolCreateInfo command_pool_info{};
   command_pool_info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
   command_pool_info.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
   command_pool_info.queueFamilyIndex = queue_family_index;

   // Construct a pool for every thread.
   for (auto& command_pool : m_command_pools) {
      const auto res = vk().create_command_pool(gs().device->logical(), &command_pool_info, alloc_cbs(), &command_pool);
      if (res != VK_SUCCESS) {
         throw std::runtime_error("failed to create command pool");
      }
   }
}

QueueFamilyManager::~QueueFamilyManager()
{
   for (auto& command_pool : m_command_pools) {
      vk().destroy_command_pool(gs().device->logical(), command_pool, alloc_cbs());
      command_pool = nullptr;
   }
}

VkQueueSafe& QueueFamilyManager::next_queue()
{
   u32 current = m_next_queue.load();
   while (!m_next_queue.compare_exchange_strong(current, (current + 1) % m_queue_count))
      current = m_next_queue.load();

   return m_queues[current];
}

VkCommandPool QueueFamilyManager::command_pool() const
{
   return m_command_pools[this_thread_id()];
}

QueueManager::QueueManager()
{
   u32 queue_count = 0;
   vk().get_physical_device_queue_family_properties(gs().device->physical(), &queue_count, nullptr);

   std::vector<VkQueueFamilyProperties> queue_families(queue_count);
   vk().get_physical_device_queue_family_properties(gs().device->physical(), &queue_count, queue_families.data());

   m_queue_families.resize(queue_count);

   const std::set<u32> indices{gs().graphics_queue_index, gs().transfer_queue_index, gs().present_queue_index};
   for (const u32 queue_index : indices) {
      m_queue_families[queue_index] = std::make_unique<QueueFamilyManager>(queue_index, queue_families[queue_index].queueCount);
   }
}

VkQueueSafe& QueueManager::next_graphics_queue() const
{
   return m_queue_families[gs().graphics_queue_index]->next_queue();
}

VkQueueSafe& QueueManager::next_transfer_queue() const
{
   return m_queue_families[gs().transfer_queue_index]->next_queue();
}

VkQueueSafe& QueueManager::next_present_queue() const
{
   return m_queue_families[gs().present_queue_index]->next_queue();
}

VkCommandPool QueueManager::graphics_command_pool() const
{
   return m_queue_families[gs().graphics_queue_index]->command_pool();
}

VkCommandPool QueueManager::transfer_command_pool() const
{
   return m_queue_families[gs().transfer_queue_index]->command_pool();
}

VkCommandPool QueueManager::present_command_pool() const
{
   return m_queue_families[gs().present_queue_index]->command_pool();
}

}// namespace triglav::vulkan_backend