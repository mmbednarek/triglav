#pragma once

#include "detail/Commands.hpp"

#include "triglav/memory/ArenaAllocator.hpp"

namespace triglav::render_core {

struct CommandHeader
{
   detail::CommandID id;
   CommandHeader* prev;
   CommandHeader* next;
};

template<typename TPayload>
struct Command
{
   CommandHeader header;
   TPayload payload;
};

static_assert(offsetof(Command<int>, header) == 0);

class CommandList
{
 public:
   CommandList();

   template<typename TPayload>
   void append_command(TPayload payload)
   {
      auto* obj = m_allocator.allocate_object<Command<TPayload>>();
      obj->header.id = TPayload::ID;
      obj->header.prev = m_tail;
      obj->header.next = nullptr;
      obj->payload = payload;
      *m_next_ptr = &obj->header;
      m_next_ptr = &obj->header.next;
      m_tail = &obj->header;
   }

 private:
   memory::ArenaAllocator m_allocator;
   CommandHeader* m_root;
   CommandHeader* m_tail;
   CommandHeader** m_next_ptr;
};

}// namespace triglav::render_core
