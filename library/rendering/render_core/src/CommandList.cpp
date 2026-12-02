#include "CommandList.hpp"

namespace triglav::render_core {

CommandList::CommandList() :
    m_allocator(4096 * 8),
    m_head(nullptr),
    m_tail(nullptr),
    m_next_ptr(&m_head)
{
}

}// namespace triglav::render_core
