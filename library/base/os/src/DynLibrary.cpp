#include "../include/triglav/os/DynLibrary.hpp"

#include <cassert>

namespace triglav::os {

DynLibrary::DynLibrary(const std::string_view path) :
    m_handle(load_library(path))
{
   assert(m_handle != nullptr);
}

DynLibrary::~DynLibrary()
{
   close_library(m_handle);
}

}// namespace triglav::os