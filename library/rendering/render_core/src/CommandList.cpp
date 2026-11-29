#include "CommandList.hpp"

namespace triglav::render_core {

CommandList::CommandList() :
    m_allocator(4096 * 8),
    m_root(nullptr),
    m_tail(nullptr),
    m_next_ptr(&m_root)
{
}

}// namespace triglav::render_core
