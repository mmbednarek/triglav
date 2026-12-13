#pragma once

#include "Macros.hpp"

namespace triglav {

template<typename TCallback>
struct DeferScope
{
   TCallback callback;

   constexpr explicit DeferScope(TCallback callback) :
       callback(callback)
   {
   }

   constexpr ~DeferScope()
   {
      callback();
   }

   TG_DELETE_ALL(DeferScope)
};

}// namespace triglav

#define TG_DEFER(...) ::triglav::DeferScope TG_CONCAT(defer_scope_, __COUNTER__)([&]() { __VA_ARGS__; });
