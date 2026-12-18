#pragma once

#include "triglav/Int.hpp"
#include "triglav/memory/ArenaAllocator.hpp"

#include <map>
#include <vector>

namespace triglav::render_core {

struct GraphNode
{
   u32 node_id;
};

class GraphContainer
{
 public:
 private:
   memory::ArenaAllocator m_arena_allocator;
   std::vector<GraphNode*> m_pointers;
   std::map<u32, u32> m_dependencies;
};

}// namespace triglav::render_core
