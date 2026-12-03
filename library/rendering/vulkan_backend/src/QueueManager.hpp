#pragma once

#include "triglav/Int.hpp"
#include "triglav/Macros.hpp"
#include "triglav/threading/SafeAccess.hpp"

#include <atomic>
#include <memory>
#include <vector>
#include <vulkan/vulkan.h>

namespace triglav::vulkan_backend {

using VkQueueSafe = threading::SafeAccess<VkQueue>;

class QueueFamilyManager
{
 public:
   QueueFamilyManager(u32 queue_family_index, u32 queue_count);
   ~QueueFamilyManager();

   TG_DELETE_ALL(QueueFamilyManager)

   VkQueueSafe& next_queue();
   [[nodiscard]] VkCommandPool command_pool() const;

 private:
   u32 m_queue_family_index;
   u32 m_queue_count;
   std::atomic_uint32_t m_next_queue;
   std::vector<VkQueueSafe> m_queues;
   std::vector<VkCommandPool> m_command_pools;
};

class QueueManager
{
 public:
   QueueManager();

   [[nodiscard]] VkQueueSafe& next_graphics_queue() const;
   [[nodiscard]] VkQueueSafe& next_transfer_queue() const;
   [[nodiscard]] VkQueueSafe& next_present_queue() const;

   [[nodiscard]] VkCommandPool graphics_command_pool() const;
   [[nodiscard]] VkCommandPool transfer_command_pool() const;
   [[nodiscard]] VkCommandPool present_command_pool() const;

 private:
   std::vector<std::unique_ptr<QueueFamilyManager>> m_queue_families;
};

}// namespace triglav::vulkan_backend