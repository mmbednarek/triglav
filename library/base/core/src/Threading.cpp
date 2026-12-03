#include "Threading.hpp"

namespace triglav {

thread_local ThreadID THREAD_ID{};

void set_thread_id(const ThreadID id)
{
   THREAD_ID = id;
}

ThreadID this_thread_id()
{
   return THREAD_ID;
}

}// namespace triglav
