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

   const auto res = triglav::vulkan_backend::initialize_vulkan_backend(&display);
   if (!res.has_value())
      return EXIT_FAILURE;

   testing::InitGoogleTest(&args.arg_count, const_cast<char**>(args.args));
   const auto status = RUN_ALL_TESTS();

   triglav::vulkan_backend::destroy_vulkan_backend();

   return status;
}
