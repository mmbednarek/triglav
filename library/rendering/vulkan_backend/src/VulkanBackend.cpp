#include "VulkanBackend.hpp"

#include "triglav/project/ProjectManager.hpp"

#include "Allocator.hpp"
#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "Util.hpp"
#include "triglav/io/CommandLine.hpp"

#define TG_VULKAN_ENABLE_VALIDATION 1

namespace triglav::vulkan_backend {

using namespace name_literals;

namespace {

u32 parse_version(const std::string_view version_str)
{
   const auto first_dot = version_str.find('.');
   if (first_dot == std::string_view::npos) {
      return 0;
   }

   const auto second_dot = version_str.find('.', first_dot + 1);
   if (second_dot == std::string_view::npos) {
      return 0;
   }

   const auto major_sv = version_str.substr(0, first_dot);
   const auto minor_sv = version_str.substr(first_dot + 1, second_dot - (first_dot + 1));
   const auto revision_sv = version_str.substr(second_dot + 1);

   u32 major, minor, revision;
   std::from_chars(major_sv.data(), major_sv.data() + major_sv.size(), major);
   std::from_chars(minor_sv.data(), minor_sv.data() + minor_sv.size(), minor);
   std::from_chars(revision_sv.data(), revision_sv.data() + revision_sv.size(), revision);

   return VK_MAKE_VERSION(major, minor, revision);
}

}// namespace

#if TG_VULKAN_ENABLE_VALIDATION
constexpr std::array VULKAN_INSTANCE_LAYERS{
   "VK_LAYER_KHRONOS_validation",
};
#else
constexpr std::array<const char*, 0> VULKAN_INSTANCE_LAYERS{};
#endif

render_core::EmptyResult initialize_vulkan_backend(const desktop::IDisplay* display)
{
   if (!init_dt())
      return std::unexpected(render_core::Status::NoSystemModule);

   const auto* project_meta = project::ProjectManager::the().active_project_metadata();
   const auto* engine_meta = project::ProjectManager::the().project_metadata(project::engine_project());

   VkApplicationInfo app_info{VK_STRUCTURE_TYPE_APPLICATION_INFO};
   app_info.pApplicationName = project_meta->identifier.c_str();
   app_info.applicationVersion = parse_version(project_meta->version);
   app_info.pEngineName = engine_meta->identifier.c_str();
   app_info.engineVersion = parse_version(engine_meta->version);
   app_info.apiVersion = VK_API_VERSION_1_4;

   std::vector vulkan_instance_extensions{
      VK_KHR_SURFACE_EXTENSION_NAME,
   };

#if TG_VULKAN_ENABLE_VALIDATION
   if (!io::CommandLine::the().is_enabled("disableValidation"_name)) {
      vulkan_instance_extensions.push_back(VK_EXT_DEBUG_REPORT_EXTENSION_NAME);
      vulkan_instance_extensions.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
   }
#endif

   if (display != nullptr) {
      vulkan_instance_extensions.push_back(desktop::vulkan_extension_name(display));
   }

   VkInstanceCreateInfo instance_info{VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO};
   instance_info.pApplicationInfo = &app_info;
   instance_info.enabledExtensionCount = static_cast<u32>(vulkan_instance_extensions.size());
   instance_info.ppEnabledExtensionNames = vulkan_instance_extensions.data();
   instance_info.enabledLayerCount = static_cast<u32>(VULKAN_INSTANCE_LAYERS.size());
   instance_info.ppEnabledLayerNames = VULKAN_INSTANCE_LAYERS.data();

   if (const VkResult res = vk().create_instance(&instance_info, alloc_cbs(), &GlobalState::the().instance); res != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(res));

   return {};
}

void destroy_vulkan_backend()
{
   if (GlobalState::the().instance == nullptr)
      return;

   vk().destroy_instance(GlobalState::the().instance, alloc_cbs());

   GlobalState::the().instance = nullptr;

   clear_dt();
}

}// namespace triglav::vulkan_backend
