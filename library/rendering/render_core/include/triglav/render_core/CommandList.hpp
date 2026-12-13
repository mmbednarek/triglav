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

template<typename TVisitor, typename TCommand>
concept VisitorOf = requires(TVisitor& visitor, CommandHeader* header, TCommand command) {
   { visitor.visit(header, command) } -> std::same_as<void>;
};


class CommandList
{
 public:
   using Node = CommandHeader;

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

   void remove_command(const Node* header)
   {
      if (header->prev == nullptr) {
         m_head = header->next;
      } else {
         header->prev->next = header->next;
      }

      if (header->next == nullptr) {
         m_tail = header->prev;
      } else {
         header->next->prev = header->prev;
      }
   }

   template<typename TPayload>
   void insert_after(Node* position, TPayload payload)
   {
      auto* tmp_next = position->next;

      auto* obj = m_allocator.allocate_object<Command<TPayload>>();
      obj->payload = payload;
      obj->header.id = TPayload::ID;
      obj->header.next = tmp_next;
      obj->header.prev = position;
      position->next = &obj->header;
      if (tmp_next == nullptr) {
         m_tail = &obj->header;
      } else {
         tmp_next->prev = &obj->header;
      }
   }

   template<typename TPayload>
   void insert_before(Node* position, TPayload payload)
   {
      auto* tmp_prev = position->prev;

      auto* obj = m_allocator.allocate_object<Command<TPayload>>();
      obj->payload = payload;
      obj->header.id = TPayload::ID;
      obj->header.next = position;
      obj->header.prev = tmp_prev;
      position->prev = &obj->header;
      if (tmp_prev == nullptr) {
         m_head = &obj->header;
      } else {
         tmp_prev->next = &obj->header;
      }
   }

   template<typename TPayload>
   void replace_command(Node* position, TPayload payload)
   {
      auto* obj = m_allocator.allocate_object<Command<TPayload>>();
      obj->payload = payload;
      obj->header.id = TPayload::ID;
      obj->header.next = position->next;
      obj->header.prev = position->prev;
      position->prev->next = obj;
      position->next->prev = obj;
   }

   Node* head()
   {
      return m_head;
   }

   Node* tail()
   {
      return m_tail;
   }

 private:
   memory::ArenaAllocator m_allocator;
   CommandHeader* m_head;
   CommandHeader* m_tail;
   CommandHeader** m_next_ptr;
};

template<typename TVisitor>
TVisitor::RetType visit_command(TVisitor& visitor, CommandList::Node* node)
{
#define TG_CMD(name)                                                                               \
   if constexpr (VisitorOf<TVisitor, detail::cmd::name>) {                                         \
      if (node->id == detail::CommandID::name) {                                                   \
         return visitor.visit(node, reinterpret_cast<Command<detail::cmd::name>*>(node)->payload); \
      }                                                                                            \
   }
   TG_RENDER_COMMAND_LIST
#undef TG_CMD
}

}// namespace triglav::render_core
