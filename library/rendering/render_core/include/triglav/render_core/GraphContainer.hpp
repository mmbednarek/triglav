#pragma once

#include "Nodes.hpp"

#include "triglav/Int.hpp"
#include "triglav/Name.hpp"
#include "triglav/memory/ArenaAllocator.hpp"

#include <cassert>
#include <map>
#include <unordered_map>
#include <vector>

namespace triglav::render_core {

template<GraphNodePayload TPayload>
struct GraphNodeWithPayload
{
   GraphNodeType node_type;
   TPayload payload;
};

struct GraphNode
{
   GraphNodeType node_type;

   template<GraphNodePayload T>
   T* payload()
   {
      if (T::NodeType != node_type)
         return nullptr;
      return &reinterpret_cast<GraphNodeWithPayload<T>*>(this)->payload;
   }
};

using GraphNodeName = Name;
using GraphResourceName = Name;

class GraphContainer
{
 public:
   GraphContainer() :
       m_arena_allocator(1 << 13)
   {
   }

   struct Range
   {
      std::multimap<GraphNodeName, GraphNodeName>::iterator from;
      std::multimap<GraphNodeName, GraphNodeName>::iterator to;

      [[nodiscard]] std::multimap<GraphNodeName, GraphNodeName>::iterator begin() const
      {
         return from;
      }

      [[nodiscard]] std::multimap<GraphNodeName, GraphNodeName>::iterator end() const
      {
         return to;
      }
   };

   template<GraphNodePayload TPayload>
   bool insert_node(const GraphNodeName name, TPayload&& payload)
   {
      auto* obj = m_arena_allocator.allocate_object<GraphNodeWithPayload<TPayload>>();
      if (obj == nullptr) {
         assert(false && "Out of arena memory");
         return false;
      }

      obj->node_type = TPayload::NodeType;
      obj->payload = std::forward<TPayload>(payload);

      m_pointers.insert({name, reinterpret_cast<GraphNode*>(obj)});
      return true;
   }

   void add_dependency(const GraphNodeName target, const GraphNodeName dependency)
   {
      m_dependencies.insert({target, dependency});
   }

   [[nodiscard]] GraphNode* node(const GraphNodeName node_name) const
   {
      const auto it = m_pointers.find(node_name);
      if (it == m_pointers.end())
         return nullptr;
      return it->second;
   }

   Range dependencies_of(const GraphNodeName target)
   {
      auto [from, to] = m_dependencies.equal_range(target);
      return {from, to};
   }

   const std::unordered_map<GraphNodeName, GraphNode*>& all_nodes()
   {
      return m_pointers;
   }

 private:
   memory::ArenaAllocator m_arena_allocator;
   std::unordered_map<GraphNodeName, GraphNode*> m_pointers;
   std::multimap<GraphNodeName, GraphNodeName> m_dependencies;
};

}// namespace triglav::render_core
