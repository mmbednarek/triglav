#include "GlobalState.hpp"

namespace triglav::vulkan_backend {

GlobalState& GlobalState::the()
{
   static GlobalState state;
   return state;
}

GlobalState& gs()
{
   return GlobalState::the();
}

}// namespace triglav::vulkan_backend
