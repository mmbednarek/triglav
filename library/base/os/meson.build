os_sources = files([
  'include/triglav/os/DynLibrary.hpp',
  'src/DynLibrary.cpp',
])

if host_machine.system() == 'linux'
    subdir('platform/linux')
elif host_machine.system() == 'windows'
    subdir('platform/windows')
endif

os_deps = [core]
os_incl = include_directories(['include', 'include/triglav/os'])

os_lib = static_library('os',
  sources: os_sources,
  dependencies: os_deps,
  include_directories: os_incl,
)

os = declare_dependency(
  include_directories: include_directories(['include']),
  link_with: os_lib,
  dependencies: os_deps,
)

