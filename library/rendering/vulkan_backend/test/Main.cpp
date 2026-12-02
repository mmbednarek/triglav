#include "triglav/Awaiter.hpp"
#include "triglav/desktop/Entrypoint.hpp"
#include "triglav/desktop/IDisplay.hpp"
#include "triglav/io/Logging.hpp"
#include "triglav/project/Name.hpp"
#include "triglav/project/PathManager.hpp"
#include "triglav/resource/ResourceManager.hpp"
#include "triglav/testing_core/GTest.hpp"
#include "triglav/threading/ThreadPool.hpp"
#include "triglav/vulkan_backend/VulkanBackend.hpp"

#include <print>

TG_PROJECT_NAME(triglav_vulkan_backend_test)

using triglav::desktop::IDisplay;
using triglav::desktop::InputArgs;
using triglav::desktop::WindowAttribute;
using triglav::resource::ResourceManager;

using namespace triglav::string_literals;
using namespace triglav::name_literals;

TG_DEFINE_AWAITER(LoadAssetsAwaiter, ResourceManager, OnLoadedAssets, triglav::resource::LoadIndex)

int triglav_main(InputArgs& args, IDisplay& display)
{
   using namespace triglav::io::path_literals;

   // Initialize logger
   triglav::LogManager::the().register_listener<triglav::io::StreamLogger>(triglav::io::stdout_writer());

   if (const auto res = triglav::vulkan_backend::initialize_backend(&display); !res.has_value())
      return EXIT_FAILURE;

   auto& device = triglav::vulkan_backend::get_device();

   std::array<triglav::render_core::BufferCreateInfo, 1> buffer_infos{
      triglav::render_core::BufferCreateInfo{
         .buffer_size = 1024,
         .usage = triglav::render_core::BufferUsage::UnorderedAccess | triglav::render_core::BufferUsage::TransferDst,
      },
   };
   std::array<triglav::render_core::Buffer, 1> buffers;

   if (const auto res = device.create_buffers(buffer_infos, buffers); !res.has_value())
      return EXIT_FAILURE;

   if (const auto res = device.destroy_buffers(buffers); !res.has_value())
      return EXIT_FAILURE;

   testing::InitGoogleTest(&args.arg_count, const_cast<char**>(args.args));
   const auto status = RUN_ALL_TESTS();

   triglav::vulkan_backend::destroy_backend();

   return status;
}
