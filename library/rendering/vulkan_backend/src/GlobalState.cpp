#include "GlobalState.hpp"

namespace triglav::vulkan_backend {

GlobalState& GlobalState::the()
{
   static GlobalState state;
   return state;
}

}// namespace triglav::vulkan_backend
