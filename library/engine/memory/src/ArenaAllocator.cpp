#include "ArenaAllocator.hpp"

#include "triglav/Math.hpp"

#include <cstdlib>
#include <utility>

namespace triglav::memory {

ArenaAllocator::ArenaAllocator(const mem_size capacity) :
    m_base(::malloc(capacity)),
    m_offset(0),
    m_capacity(capacity)
{
}

ArenaAllocator::~ArenaAllocator()
{
   if (m_base != nullptr) {
      ::free(m_base);
   }
   m_capacity = 0;
   m_offset = 0;
}

ArenaAllocator::ArenaAllocator(ArenaAllocator&& other) noexcept :
    m_base(std::exchange(other.m_base, nullptr)),
    m_offset(std::exchange(other.m_offset, 0)),
    m_capacity(std::exchange(other.m_capacity, 0))
{
}

ArenaAllocator& ArenaAllocator::operator=(ArenaAllocator&& other) noexcept
{
   if (this == &other)
      return *this;
   m_base = std::exchange(other.m_base, nullptr);
   m_offset = std::exchange(other.m_offset, 0);
   m_capacity = std::exchange(other.m_capacity, 0);
   return *this;
}

void* ArenaAllocator::allocate(const mem_size size, const mem_size alignment)
{
   m_offset = align_up(m_offset, alignment);
   if (m_offset + size > m_capacity)
      return nullptr;

   void* result = static_cast<u8*>(m_base) + m_offset;
   m_offset += size;

   return result;
}

}// namespace triglav::memory
