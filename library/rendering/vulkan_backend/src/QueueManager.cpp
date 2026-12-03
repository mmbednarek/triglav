#include "QueueManager.hpp"

#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"

#include "triglav/Threading.hpp"
#include "triglav/threading/Threading.hpp"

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

VkCommandPool QueueFamilyManager::command_pool()
{
   return m_command_pools[this_thread_id()];
}

u32 QueueManager::queue_flags_to_family_index(const VkQueueFlags flags) {}

}// namespace triglav::vulkan_backend