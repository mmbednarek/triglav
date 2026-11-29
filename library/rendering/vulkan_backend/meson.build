vulkan_backend_sources = files([
# !GENERATED
        'include/triglav/vulkan_backend/VulkanBackend.hpp',
        'src/Allocator.cpp',
        'src/Allocator.hpp',
        'src/DispatchTable.cpp',
        'src/DispatchTable.hpp',
        'src/GlobalState.cpp',
        'src/GlobalState.hpp',
        'src/Util.hpp',
        'src/Util.cpp',
        'src/VulkanBackend.cpp',
# !END
                             ])

vulkan_backend_lib = static_library('vulkan_backend',
                                  sources : vulkan_backend_sources,
                                  dependencies : [vulkan, desktop, core, threading, io, tg_ktx, json_util, meta, render_core, project],
                                  include_directories : ['include/triglav/vulkan_backend'],
)

vulkan_backend = declare_dependency(
    include_directories : ['include'],
    link_with : vulkan_backend_lib,
    dependencies : [vulkan, desktop, core, threading, io, tg_ktx, render_core],
)

subdir('test')