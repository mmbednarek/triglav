subdir('stbi')
subdir('slang')

# Mikktspace

mikktspace_args = []

if meson.get_compiler('cpp').get_id() == 'clang' or meson.get_compiler('cpp').get_id() == 'gcc'
  mikktspace_args += '-Wno-unused-but-set-variable'
elif meson.get_compiler('cpp').get_id() == 'msvc'
  mikktspace_args += '/wd4456'
  mikktspace_args += '/wd4201'
endif

mikktspace_lib = static_library('mikktspace',
                                sources: files(['mikktspace/mikktspace.c']),
                                include_directories: include_directories(['mikktspace']),
                                c_args: mikktspace_args,
)

mikktspace = declare_dependency(link_with: [mikktspace_lib], include_directories: include_directories(['mikktspace']))

# Vulkan Headers
tp_vulkan_headers = declare_dependency(
  include_directories: include_directories(['vulkan_headers/include'])
)

# Vulkan Memory Allocator
tp_vulkan_memory_allocator = declare_dependency(
  include_directories: include_directories(['vulkan_memory_allocator/include'])
)
