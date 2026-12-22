#include "triglav/Awaiter.hpp"
#include "triglav/DeferScope.hpp"
#include "triglav/desktop/Entrypoint.hpp"
#include "triglav/desktop/IDisplay.hpp"
#include "triglav/engine/Engine.hpp"
#include "triglav/io/Logging.hpp"
#include "triglav/project/Name.hpp"
#include "triglav/project/PathManager.hpp"
#include "triglav/render_core/GraphBuilder.hpp"
#include "triglav/render_core/JobBuilder.hpp"
#include "triglav/render_core/RenderCore.hpp"
#include "triglav/resource/ResourceManager.hpp"
#include "triglav/testing_core/GTest.hpp"
#include "triglav/threading/ThreadPool.hpp"
#include "triglav/vulkan_backend/VulkanBackend.hpp"

#include <print>

TG_PROJECT_NAME(triglav_vulkan_backend_test)

using triglav::make_span;
using triglav::desktop::IDisplay;
using triglav::desktop::InputArgs;
using triglav::desktop::WindowAttribute;
using triglav::engine::Engine;
using triglav::render_core::BindingBlock;
using triglav::render_core::BindingBlockCreateInfo;
using triglav::render_core::BindingLayout;
using triglav::render_core::Buffer;
using triglav::render_core::BufferCreateInfo;
using triglav::render_core::BufferUsage;
using triglav::render_core::ComputePass;
using triglav::render_core::GraphBuilder;
using triglav::render_core::ResourceAccess;
using triglav::render_core::ShaderBindingType;
using triglav::render_core::ShaderStage;
using triglav::resource::ResourceManager;

using namespace triglav::string_literals;
using namespace triglav::name_literals;

TG_DEFINE_AWAITER(EngineReadyAwaiter, Engine, OnEngineReady)
TG_DEFINE_AWAITER(LoadAssetsAwaiter, ResourceManager, OnLoadedAssets, triglav::resource::LoadIndex)

int triglav_main(InputArgs& args, IDisplay& display)
{
   using namespace triglav::io::path_literals;

   // Initialize logger
   triglav::LogManager::the().register_listener<triglav::io::StreamLogger>(triglav::io::stdout_writer());

   triglav::threading::ThreadPool::the().initialize(4);
   TG_DEFER(triglav::threading::ThreadPool::the().quit())

   if (const auto res = triglav::vulkan_backend::initialize_backend(&display); !res.has_value())
      return EXIT_FAILURE;
   TG_DEFER(triglav::vulkan_backend::destroy_backend())

   auto& device = triglav::vulkan_backend::get_device();

   EngineReadyAwaiter engine_awaiter(Engine::the());
   Engine::the().initialize_new(device);
   TG_DEFER(Engine::the().destroy())

   std::println("Initializing engine...");

   engine_awaiter.await();

   LoadAssetsAwaiter awaiter(triglav::engine::resource_manager());

   triglav::engine::resource_manager().load_asset_list(triglav::project::PathManager::the().translate_path("index.yaml"_rc));

   std::println("Loading resources...");

   awaiter.await();

   std::array buffer_infos{
      BufferCreateInfo{
         .buffer_size = 16 * sizeof(triglav::u32),
         .usage = BufferUsage::UnorderedAccess | BufferUsage::TransferSrc | BufferUsage::TransferDst,
      },
      BufferCreateInfo{
         .buffer_size = 16 * sizeof(triglav::u32),
         .usage = BufferUsage::Stage | BufferUsage::TransferSrc | BufferUsage::TransferDst,
      },
   };

   std::array<Buffer, 2> buffers{};

   if (const auto res = device.create_buffers(buffer_infos, buffers); !res.has_value())
      return EXIT_FAILURE;

   {
      auto ptr_res = device.map_buffer(buffers[1]);
      if (!ptr_res.has_value())
         return EXIT_FAILURE;

      auto* buff = static_cast<triglav::u32*>(*ptr_res);
      for (triglav::u32 i = 0; i < 16; ++i) {
         buff[i] = i;
      }

      if (!device.unmap_buffer(buffers[1]).has_value())
         return EXIT_FAILURE;
   }

   std::vector resource_list{triglav::render_core::GenericResourceList{
      .buffers = {&buffers[0], 1},
   }};

   BindingBlockCreateInfo binding_block_create_info{
      .layout =
         {
            .name = "default"_name,
            .bindings =
               {
                  BindingLayout{
                     .type = ShaderBindingType::StructuredBuffer,
                     .access = ResourceAccess::ReadWrite,
                     .shader_stages = ShaderStage::Compute,
                     .count = 1,
                  },
               },
         },
      .resource_list = resource_list,
   };

   BindingBlock binding_block{};
   if (!device.create_binding_blocks(make_span(binding_block_create_info), make_span(binding_block)).has_value())
      return EXIT_FAILURE;

   {
      GraphBuilder graph_builder;

      graph_builder.import_buffer("work_buffer"_name, buffers[0]);
      graph_builder.import_buffer("staging_buffer"_name, buffers[1]);

      graph_builder.copy_buffer("host_to_device"_name, "staging_buffer"_name, "work_buffer"_name);

      TG_COMPUTE_PASS("produce_values"_name, graph_builder, pass)
      {
         pass.bind_shader("testing/shader/compute_test.cshader"_rc);
         pass.bind_structured_buffer("buffer"_name, "work_buffer"_name);
         pass.dispatch({1, 1, 1});
      }

      graph_builder.copy_buffer("device_to_host"_name, "work_buffer"_name, "staging_buffer"_name);

      graph_builder.finalize();

      if (!device.compile_graph(graph_builder).has_value()) {
         return EXIT_FAILURE;
      }
   }

   triglav::render_core::JobBuilder builder;

   builder.import_buffer("out_buffer"_name, buffers[0]);
   builder.import_buffer("staging_buffer"_name, buffers[1]);

   builder.copy_buffer("staging_buffer"_name, "out_buffer"_name);

   builder.bind_compute_shader("testing/shader/compute_test.cshader"_rc);

   builder.bind_block("default"_name, binding_block, binding_block_create_info.layout);

   builder.dispatch({1, 1, 1});

   builder.copy_buffer("out_buffer"_name, "staging_buffer"_name);

   auto command_list = builder.build();
   const auto job_res = device.compile_job(command_list);
   if (!job_res.has_value()) {
      return EXIT_FAILURE;
   }

   if (const auto res = device.execute_and_await(*job_res); !res.has_value())
      return EXIT_FAILURE;

   {
      auto ptr_res = device.map_buffer(buffers[1]);
      if (!ptr_res.has_value())
         return EXIT_FAILURE;

      auto* buff = static_cast<triglav::u32*>(*ptr_res);
      for (triglav::u32 i = 0; i < 16; ++i) {
         std::print("buff[{}] = {}\n", i, buff[i]);
      }

      if (!device.unmap_buffer(buffers[1]).has_value())
         return EXIT_FAILURE;
   }

   if (const auto res = device.destroy_buffers(buffers); !res.has_value())
      return EXIT_FAILURE;

   testing::InitGoogleTest(&args.arg_count, const_cast<char**>(args.args));
   const auto status = RUN_ALL_TESTS();

   return status;
}
