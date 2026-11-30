#pragma once

#include "Macros.hpp"

#ifdef linux
#undef linux
#endif

#ifdef __linux__
#define TG_OS linux
#define TG_OS_LINUX 1
#elifdef _WIN32
#define TG_OS windows
#define TG_OS_WINDOWS 1
#endif

#ifdef __clang__
#define TG_COMPILER clang
#elifdef __GNUC__
#define TG_COMPILER gcc
#elifdef _MSC_VER
#define TG_COMPILER msvc
#endif

#ifdef NDEBUG
#define TG_BUILD_TYPE release
// clang-format off
#define TG_ADD_BUILD_SUFFIX(x) x-r
// clang-format on
#else
#define TG_BUILD_TYPE debug
#define TG_ADD_BUILD_SUFFIX(x) x
#endif

// clang-format off
#define TG_BUILD_PROFILE TG_ADD_BUILD_SUFFIX(TG_OS-TG_COMPILER)
// clang-format on
