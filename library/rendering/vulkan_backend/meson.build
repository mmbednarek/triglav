vulkan_backend_sources = files([
# !GENERATED
        'include/triglav/vulkan_backend/VulkanBackend.hpp',
        'src/BarrierInsertionPass.cpp',
        'src/BarrierInsertionPass.hpp',
        'src/Commands.cpp',
        'src/Commands.hpp',
        'src/DescriptorAllocator.cpp',
        'src/DescriptorAllocator.hpp',
        'src/DescriptorSetLayoutCache.cpp',
        'src/DescriptorSetLayoutCache.hpp',
        'src/DescriptorSetWriter.cpp',
        'src/DescriptorSetWriter.hpp',
        'src/Device.cpp',
        'src/Device.hpp',
        'src/DispatchTable.cpp',
        'src/DispatchTable.hpp',
        'src/FinalizePass.cpp',
        'src/FinalizePass.hpp',
        'src/GlobalState.cpp',
        'src/GlobalState.hpp',
        'src/HostAllocator.cpp',
        'src/HostAllocator.hpp',
        'src/Image.cpp',
        'src/Image.hpp',
        'src/Job.cpp',
        'src/Job.hpp',
        'src/PipelineCache.cpp',
        'src/PipelineCache.hpp',
        'src/QueueManager.cpp',
        'src/QueueManager.hpp',
        'src/Util.cpp',
        'src/Util.hpp',
        'src/VmaImpl.cpp',
        'src/VulkanBackend.cpp',
# !END
                             ])

vulkan_backend_lib = static_library('vulkan_backend',
                                  sources : vulkan_backend_sources,
                                  dependencies : [
                                      tp_vulkan_headers,
                                      tp_vulkan_memory_allocator,
                                      desktop,
                                      core,
                                      engine,
                                      threading,
                                      io,
                                      tg_ktx,
                                      json_util,
                                      meta,
                                      render_core,
                                      project,
                                      os,
                                      resource,
                                  ],
                                  include_directories : ['include/triglav/vulkan_backend'],
)

vulkan_backend = declare_dependency(
    include_directories : ['include'],
    link_with : vulkan_backend_lib,
    dependencies : [desktop, core, threading, io, tg_ktx, render_core],
)

# Included from top level directory after shader commands are available
# subdir('test')
