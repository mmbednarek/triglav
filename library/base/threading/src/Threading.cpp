#include "Threading.hpp"

#include "ThreadPool.hpp"

namespace triglav::threading {

u32 total_thread_count()
{
   return 1 + ThreadPool::the().thread_count();
}

}// namespace triglav::threading
