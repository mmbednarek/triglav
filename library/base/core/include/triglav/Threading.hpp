#pragma once

#include "Int.hpp"

namespace triglav {

using ThreadID = u32;

constexpr ThreadID MAIN_THREAD_ID = 0;
constexpr ThreadID FIRST_WORKER_THREAD_ID = 1;

void set_thread_id(ThreadID id);
ThreadID this_thread_id();

}// namespace triglav