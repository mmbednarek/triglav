#include "GlobalState.hpp"

namespace triglav::vulkan_backend {

GlobalState& gs()
{
   static GlobalState state;
   return state;
}

}// namespace triglav::vulkan_backend
