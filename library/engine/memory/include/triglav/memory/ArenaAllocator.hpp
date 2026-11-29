#pragma once

#include "triglav/Int.hpp"
#include "triglav/Macros.hpp"

namespace triglav::memory {

class ArenaAllocator
{
 public:
   explicit ArenaAllocator(mem_size capacity);
   ~ArenaAllocator();

   ArenaAllocator(ArenaAllocator&& other) noexcept;
   ArenaAllocator& operator=(ArenaAllocator&& other) noexcept;

   TG_DELETE_COPY(ArenaAllocator)

   void* allocate(mem_size size, mem_size alignment);

   template<typename T>
   T* allocate_object()
   {
      return static_cast<T*>(this->allocate(sizeof(T), alignof(T)));
   }

 private:
   void* m_base;
   mem_size m_offset;
   mem_size m_capacity;
};

}// namespace triglav::memory
