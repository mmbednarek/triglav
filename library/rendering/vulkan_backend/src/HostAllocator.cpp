#include "HostAllocator.hpp"

#include <bit>
#include <cassert>
#include <cstdlib>

namespace triglav::vulkan_backend {

namespace {

void* allocate_cb(void* /*pUserData*/, const size_t size, [[maybe_unused]] const size_t alignment,
                  VkSystemAllocationScope /*allocationScope*/)
{
   auto* ptr = ::malloc(size);
   assert((std::bit_cast<uintptr_t>(ptr) % alignment) == 0);
   return ptr;
}

void free_cb(void* /*pUserData*/, void* pMemory)
{
   ::free(pMemory);
}

void* reallocate_cb(void* /*pUserData*/, void* pOriginal, const size_t size, [[maybe_unused]] const size_t alignment,
                    VkSystemAllocationScope /*allocationScope*/)
{
   void* ptr = ::realloc(pOriginal, size);
   assert((std::bit_cast<uintptr_t>(ptr) % alignment) == 0);
   return ptr;
}

}// namespace

const VkAllocationCallbacks* alloc_cbs()
{
   static VkAllocationCallbacks callbacks{.pUserData = nullptr,
                                          .pfnAllocation = allocate_cb,
                                          .pfnReallocation = reallocate_cb,
                                          .pfnFree = free_cb,
                                          .pfnInternalAllocation = nullptr,
                                          .pfnInternalFree = nullptr};
   return &callbacks;
}

}// namespace triglav::vulkan_backend
