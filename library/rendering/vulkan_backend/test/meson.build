vulkan_backend_test_file_deps = []

subdir('shader')

vulkan_backend_test_sources = files(
    'Main.cpp',
)

vulkan_backend_test_deps = [vulkan_backend,
                            testing_core,
                            testing_render_util,
                            desktop,
                            engine,
]

vulkan_backend_test = executable('vulkan_backend_test',
                                 sources : vulkan_backend_test_sources,
                                 dependencies : vulkan_backend_test_deps,
                                 link_depends: vulkan_backend_test_file_deps,
                                 win_subsystem : 'windows',
                                 link_whole : [desktop_main_lib],
)

test('Vulkan Backend Test', vulkan_backend_test, workdir : meson.current_build_dir())