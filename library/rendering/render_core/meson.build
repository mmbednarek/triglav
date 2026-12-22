render_core_sources = files([
# !GENERATED
        'include/triglav/render_core/ApplyFlagConditionsPass.hpp',
        'include/triglav/render_core/BarrierInsertionPass.hpp',
        'include/triglav/render_core/BuildContext.hpp',
        'include/triglav/render_core/CommandList.hpp',
        'include/triglav/render_core/CompilationContext.hpp',
        'include/triglav/render_core/ComputePass.hpp',
        'include/triglav/render_core/detail/Commands.hpp',
        'include/triglav/render_core/detail/Declarations.hpp',
        'include/triglav/render_core/detail/Descriptors.hpp',
        'include/triglav/render_core/Format.hpp',
        'include/triglav/render_core/GenerateCommandListPass.hpp',
        'include/triglav/render_core/GlyphAtlas.hpp',
        'include/triglav/render_core/GlyphCache.hpp',
        'include/triglav/render_core/GraphBuilder.hpp',
        'include/triglav/render_core/GraphContainer.hpp',
        'include/triglav/render_core/IDevice.hpp',
        'include/triglav/render_core/IRenderer.hpp',
        'include/triglav/render_core/JobBuilder.hpp',
        'include/triglav/render_core/JobGraph.hpp',
        'include/triglav/render_core/Nodes.hpp',
        'include/triglav/render_core/Job.hpp',
        'include/triglav/render_core/PipelineCache.hpp',
        'include/triglav/render_core/PipelineConstructPass.hpp',
        'include/triglav/render_core/RenderCore.hpp',
        'include/triglav/render_core/ResourceStorage.hpp',
        'src/ApplyFlagConditionsPass.cpp',
        'src/BarrierInsertionPass.cpp',
        'src/BuildContext.cpp',
        'src/CommandList.cpp',
        'src/CompilationContext.cpp',
        'src/ComputePass.cpp',
        'src/Format.cpp',
        'src/GenerateCommandListPass.cpp',
        'src/GlyphAtlas.cpp',
        'src/GlyphCache.cpp',
        'src/GraphBuilder.cpp',
        'src/GraphContainer.cpp',
        'src/JobBuilder.cpp',
        'src/Job.cpp',
        'src/JobGraph.cpp',
        'src/PipelineCache.cpp',
        'src/PipelineConstructPass.cpp',
        'src/RenderCore.cpp',
        'src/ResourceStorage.cpp',
# !END
])

render_core_deps = [graphics_api, core, geometry, font, io, resource, meta, asset]
render_core_incl = include_directories(['include', 'include/triglav/render_core'])

render_core_lib = static_library('render_core',
  sources: render_core_sources,
  dependencies: render_core_deps,
  include_directories: render_core_incl,
)

render_core = declare_dependency(
  include_directories: include_directories(['include']),
  link_with: render_core_lib,
  dependencies: render_core_deps,
)

# invoked after shader_compiler is available
# subdir('test')
