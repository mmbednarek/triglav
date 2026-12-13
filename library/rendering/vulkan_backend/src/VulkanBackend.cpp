#include "VulkanBackend.hpp"

#include "Device.hpp"
#include "DispatchTable.hpp"
#include "GlobalState.hpp"
#include "HostAllocator.hpp"
#include "Util.hpp"

#include "src/DescriptorAllocator.hpp"
#include "src/DescriptorSetLayoutCache.hpp"
#include "triglav/Int.hpp"
#include "triglav/Logging.hpp"
#include "triglav/desktop/ISurface.hpp"
#include "triglav/desktop/VulkanSurface.hpp"
#include "triglav/io/CommandLine.hpp"
#include "triglav/project/ProjectManager.hpp"
#include "triglav/render_core/RenderCore.hpp"

#include <expected>
#include <vector>
#include <vulkan/vulkan_core.h>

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

#if TG_VULKAN_ENABLE_VALIDATION
constexpr std::array VULKAN_INSTANCE_LAYERS{
   "VK_LAYER_KHRONOS_validation",
};
#else
constexpr std::array<const char*, 0> VULKAN_INSTANCE_LAYERS{};
#endif

render_core::EmptyResult initialize_instance(const desktop::IDisplay* display)
{
   const auto* project_meta = project::ProjectManager::the().project_metadata(project::this_project());
   const auto* engine_meta = project::ProjectManager::the().project_metadata(project::engine_project());

   VkApplicationInfo app_info{VK_STRUCTURE_TYPE_APPLICATION_INFO};
   app_info.pApplicationName = project_meta->name.c_str();
   app_info.applicationVersion = parse_version(project_meta->version);
   app_info.pEngineName = engine_meta->name.c_str();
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

   if (const VkResult res = vk().create_instance(&instance_info, alloc_cbs(), &gs().instance); res != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(res));

   return render_core::OK;
}

void destroy_instance()
{
   if (gs().instance == nullptr)
      return;

   vk().destroy_instance(gs().instance, alloc_cbs());

   gs().instance = nullptr;
}

[[maybe_unused]]
VKAPI_ATTR VkBool32 VKAPI_CALL validation_layers_callback(const VkDebugUtilsMessageSeverityFlagBitsEXT message_severity,
                                                          VkDebugUtilsMessageTypeFlagsEXT /*message_type*/,
                                                          const VkDebugUtilsMessengerCallbackDataEXT* p_callback_data,
                                                          void* /*p_user_data*/)
{
   using namespace string_literals;

   LogLevel log_level{};

   switch (message_severity) {
   case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
      log_level = LogLevel::Debug;
      break;
   case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
      log_level = LogLevel::Info;
      break;
   case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
      log_level = LogLevel::Warning;
      break;
   case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
      log_level = LogLevel::Error;
      break;
   case VK_DEBUG_UTILS_MESSAGE_SEVERITY_FLAG_BITS_MAX_ENUM_EXT:
      break;
   }

   log_message(log_level, "VulkanValidation-New"_strv, "{}", p_callback_data->pMessage);
   return VK_FALSE;
}

render_core::EmptyResult initialize_debug_messenger()
{
   if (io::CommandLine::the().is_enabled("disableValidation"_name)) {
      return render_core::OK;
   }
   if (vk().create_debug_utils_messenger_ext == nullptr)
      return render_core::OK;

   VkDebugUtilsMessengerCreateInfoEXT debug_messenger_info{};
   debug_messenger_info.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
   debug_messenger_info.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT |
                                          VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
   debug_messenger_info.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT |
                                      VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
   debug_messenger_info.pfnUserCallback = validation_layers_callback;
   debug_messenger_info.pUserData = nullptr;


   if (const auto res = vk().create_debug_utils_messenger_ext(gs().instance, &debug_messenger_info, alloc_cbs(), &gs().debug_messenger);
       res != VK_SUCCESS) {
      return std::unexpected(map_vulkan_result(res));
   }

   return render_core::OK;
}

void destroy_debug_messenger()
{
   if (gs().debug_messenger == nullptr)
      return;

   if (vk().destroy_debug_utils_messenger_ext == nullptr)
      return;

   vk().destroy_debug_utils_messenger_ext(gs().instance, gs().debug_messenger, alloc_cbs());

   gs().debug_messenger = nullptr;
}

[[nodiscard]] bool is_device_supported(const VkPhysicalDeviceProperties2& /*device_properties*/)
{
   // TOOD: Implement
   return true;
}

[[nodiscard]] u32 score_device(const VkPhysicalDeviceProperties2& device_properties)
{
   u32 result = 1;
   if (device_properties.properties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU)
      result += 1024;

   return result;
}

render_core::Result<VkPhysicalDevice> pick_physical_device(const std::span<const VkPhysicalDevice> physical_devices)
{
   if (physical_devices.empty())
      return std::unexpected(render_core::Status::NoSupportedDevice);

   VkPhysicalDevice result = nullptr;
   u32 best_score = 0;

   VkPhysicalDeviceProperties2 device_properties{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2};
   for (const auto pd : physical_devices) {
      vk().get_physical_device_properties2(pd, &device_properties);

      if (!is_device_supported(device_properties))
         continue;

      const u32 score = score_device(device_properties);
      if (score > best_score) {
         result = pd;
         best_score = score;
      }
   }

   return result;
}

render_core::EmptyResult find_present_queue(desktop::IDisplay& display, VkPhysicalDevice phys_device, const u32 queue_family_count)
{
   gs().desktop_procs = desktop::get_vulkan_procedures_from_lib(gs().vulkan_handle);
   auto surface = display.create_surface("", {256, 256}, desktop::WindowAttribute::None);

   VkSurfaceKHR vk_surface;
   desktop::create_vulkan_surface(gs().desktop_procs, gs().instance, surface.get(), alloc_cbs(), &vk_surface);

   for (u32 i = 0; i < queue_family_count; ++i) {
      VkBool32 is_supported{};
      const auto res = vk().get_physical_device_surface_support_khr(phys_device, i, vk_surface, &is_supported);
      if (res != VK_SUCCESS) {
         vk().destroy_surface_khr(gs().instance, vk_surface, alloc_cbs());
         return std::unexpected(render_core::Status::BrokenDisplay);
      }

      if (is_supported) {
         gs().present_queue_index = i;
         break;
      }
   }

   vk().destroy_surface_khr(gs().instance, vk_surface, alloc_cbs());
   return render_core::OK;
}

render_core::EmptyResult initialize_device(desktop::IDisplay* display)
{
   u32 physical_device_count = 0;
   vk().enumerate_physical_devices(gs().instance, &physical_device_count, nullptr);

   if (physical_device_count == 0)
      return std::unexpected(render_core::Status::NoSupportedDevice);

   std::vector<VkPhysicalDevice> physical_devices(physical_device_count);
   vk().enumerate_physical_devices(gs().instance, &physical_device_count, physical_devices.data());

   auto picked_device = pick_physical_device(physical_devices);
   if (!picked_device.has_value())
      return std::unexpected(picked_device.error());

   u32 queue_family_count = 0;
   vk().get_physical_device_queue_family_properties(*picked_device, &queue_family_count, nullptr);

   std::vector<VkQueueFamilyProperties> queue_families(queue_family_count);
   vk().get_physical_device_queue_family_properties(*picked_device, &queue_family_count, queue_families.data());

   // create temporary window
   if (display != nullptr) {
      if (const auto res = find_present_queue(*display, *picked_device, queue_family_count); !res.has_value()) {
         return res;
      }
   }

   std::vector<VkDeviceQueueCreateInfo> device_queue_create_infos;
   device_queue_create_infos.resize(queue_families.size());

   u32 max_queues = 0;
   u32 queue_index = 0;
   for (const auto& info : queue_families) {
      const auto queue_count = info.queueCount;
      if (queue_count > max_queues) {
         max_queues = queue_count;
      }
      if (info.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
         gs().graphics_queue_index = queue_index;
      }
      if (info.queueFlags & VK_QUEUE_TRANSFER_BIT) {
         if (gs().transfer_queue_index == INVALID_QUEUE_ID || !(info.queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
            gs().transfer_queue_index = queue_index;
         }
      }
      ++queue_index;
   }

   if (gs().graphics_queue_index == INVALID_QUEUE_ID || gs().transfer_queue_index == INVALID_QUEUE_ID)
      return std::unexpected(render_core::Status::Unsupported);

   std::vector<float> queue_priorities{};
   queue_priorities.resize(max_queues);
   std::ranges::fill(queue_priorities, 1.0f);

   u32 index = 0;
   auto device_queue_create_info_it = device_queue_create_infos.begin();
   for (const auto& info : queue_families) {
      device_queue_create_info_it->sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
      device_queue_create_info_it->queueCount = info.queueCount;
      device_queue_create_info_it->queueFamilyIndex = index;
      device_queue_create_info_it->pQueuePriorities = queue_priorities.data();
      ++device_queue_create_info_it;
      ++index;
   }

   std::vector vulkan_device_extensions{
      VK_KHR_SWAPCHAIN_EXTENSION_NAME,
      VK_KHR_PUSH_DESCRIPTOR_EXTENSION_NAME,
      VK_KHR_DRAW_INDIRECT_COUNT_EXTENSION_NAME,
      "VK_KHR_shader_non_semantic_info",
   };

   u32 extension_property_count = 0;
   vk().enumerate_device_extension_properties(*picked_device, nullptr, &extension_property_count, nullptr);

   std::vector<VkExtensionProperties> extension_properties(extension_property_count);
   vk().enumerate_device_extension_properties(*picked_device, nullptr, &extension_property_count, extension_properties.data());

   for (const auto& property : extension_properties) {
      const std::string extension_name{property.extensionName};
      if (extension_name == "VK_KHR_portability_subset") {
         vulkan_device_extensions.emplace_back("VK_KHR_portability_subset");
         break;
      }
   }

   VkPhysicalDeviceVulkan14Features vulkan14_features{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES};
   vulkan14_features.maintenance5 = true;

   VkPhysicalDeviceFeatures2 device_features{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2};
   device_features.features.sampleRateShading = true;
   device_features.features.logicOp = true;
   device_features.features.fillModeNonSolid = true;
   device_features.features.wideLines = true;
   device_features.features.samplerAnisotropy = true;
   device_features.features.shaderInt64 = true;
   device_features.features.pipelineStatisticsQuery = true;
   device_features.features.textureCompressionBC = true;
   device_features.features.tessellationShader = true;
   vulkan14_features.pNext = &device_features;

   VkPhysicalDeviceVulkan13Features vulkan13_features{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
   vulkan13_features.dynamicRendering = true;
   device_features.pNext = &vulkan13_features;

   VkPhysicalDeviceVulkan12Features vulkan12_features{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES};
   vulkan12_features.hostQueryReset = true;
   vulkan12_features.scalarBlockLayout = true;
   vulkan12_features.bufferDeviceAddress = true;
   vulkan12_features.drawIndirectCount = true;
   vulkan12_features.runtimeDescriptorArray = true;
   vulkan13_features.pNext = &vulkan12_features;

   VkPhysicalDeviceVulkan11Features vulkan11_features{VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES};
   vulkan11_features.variablePointers = true;
   vulkan11_features.variablePointersStorageBuffer = true;
   vulkan11_features.shaderDrawParameters = true;
   vulkan12_features.pNext = &vulkan11_features;

   // void** last_features_ptr = &vulkan11_features.pNext;

   VkDeviceCreateInfo device_info{};
   device_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
   device_info.pNext = &vulkan14_features;
   device_info.queueCreateInfoCount = static_cast<uint32_t>(device_queue_create_infos.size());
   device_info.pQueueCreateInfos = device_queue_create_infos.data();
   device_info.enabledExtensionCount = static_cast<u32>(vulkan_device_extensions.size());
   device_info.ppEnabledExtensionNames = vulkan_device_extensions.data();

   VkDevice device;
   if (const auto res = vk().create_device(*picked_device, &device_info, alloc_cbs(), &device); res != VK_SUCCESS) {
      return std::unexpected(map_vulkan_result(res));
   }

   gs().device = std::make_unique<Device>(*picked_device, device);

   return render_core::OK;
}

void destroy_device()
{
   if (gs().device == nullptr)
      return;

   gs().device.reset();
}

render_core::EmptyResult intialize_vma_allocator()
{
   gs().vma_vulkan_functions.vkGetInstanceProcAddr = vk().get_instance_proc_addr;
   gs().vma_vulkan_functions.vkGetDeviceProcAddr = vk().get_device_proc_addr;
   gs().vma_vulkan_functions.vkGetPhysicalDeviceProperties = vk().get_physical_device_properties;
   gs().vma_vulkan_functions.vkGetPhysicalDeviceMemoryProperties = vk().get_physical_device_memory_properties;
   gs().vma_vulkan_functions.vkAllocateMemory = vk().allocate_memory;
   gs().vma_vulkan_functions.vkFreeMemory = vk().free_memory;
   gs().vma_vulkan_functions.vkMapMemory = vk().map_memory;
   gs().vma_vulkan_functions.vkUnmapMemory = vk().unmap_memory;
   gs().vma_vulkan_functions.vkFlushMappedMemoryRanges = vk().flush_mapped_memory_ranges;
   gs().vma_vulkan_functions.vkInvalidateMappedMemoryRanges = vk().invalidate_mapped_memory_ranges;
   gs().vma_vulkan_functions.vkBindBufferMemory = vk().bind_buffer_memory;
   gs().vma_vulkan_functions.vkBindImageMemory = vk().bind_image_memory;
   gs().vma_vulkan_functions.vkGetBufferMemoryRequirements = vk().get_buffer_memory_requirements;
   gs().vma_vulkan_functions.vkGetImageMemoryRequirements = vk().get_image_memory_requirements;
   gs().vma_vulkan_functions.vkCreateBuffer = vk().create_buffer;
   gs().vma_vulkan_functions.vkDestroyBuffer = vk().destroy_buffer;
   gs().vma_vulkan_functions.vkCreateImage = vk().create_image;
   gs().vma_vulkan_functions.vkDestroyImage = vk().destroy_image;
   gs().vma_vulkan_functions.vkCmdCopyBuffer = vk().cmd_copy_buffer;

   VmaAllocatorCreateInfo allocator_info{};
   allocator_info.physicalDevice = gs().device->physical();
   allocator_info.device = gs().device->logical();
   allocator_info.pAllocationCallbacks = alloc_cbs();
   allocator_info.pVulkanFunctions = &gs().vma_vulkan_functions;
   allocator_info.instance = gs().instance;
   allocator_info.vulkanApiVersion = VK_API_VERSION_1_4;

   if (const auto res = vmaCreateAllocator(&allocator_info, &gs().vma_allocator); res != VK_SUCCESS)
      return std::unexpected(map_vulkan_result(res));

   return render_core::OK;
}

void destroy_vma_allocator()
{
   if (gs().vma_allocator == nullptr)
      return;

   vmaDestroyAllocator(gs().vma_allocator);
}

}// namespace

render_core::EmptyResult initialize_backend(desktop::IDisplay* display)
{
   if (!init_dt())
      return std::unexpected(render_core::Status::NoSystemModule);

   if (const auto res = initialize_instance(display); !res.has_value()) {
      clear_dt();
      return res;
   }

   if (!init_instance_dt()) {
      destroy_instance();
      clear_dt();
      return std::unexpected(render_core::Status::NoSystemModule);
   }

#if TG_VULKAN_ENABLE_VALIDATION
   if (const auto res = initialize_debug_messenger(); !res.has_value()) {
      destroy_instance();
      clear_dt();
      return res;
   }
#endif

   if (const auto res = initialize_device(display); !res.has_value()) {
      destroy_debug_messenger();
      destroy_instance();
      clear_dt();
      return res;
   }

   if (!init_device_dt()) {
      destroy_device();
      destroy_debug_messenger();
      destroy_instance();
      clear_dt();
      return std::unexpected(render_core::Status::NoSystemModule);
   }

   if (const auto res = intialize_vma_allocator(); !res.has_value()) {
      destroy_device();
      destroy_debug_messenger();
      destroy_instance();
      clear_dt();
      return res;
   }

   gs().queue_manager = std::make_unique<QueueManager>();
   gs().pipeline_cache = std::make_unique<PipelineCache>();
   gs().descriptor_set_layout_cache = std::make_unique<DescriptorSetLayoutCache>();
   gs().general_descriptor_allocator = std::make_unique<DescriptorAllocator>();

   return render_core::OK;
}

render_core::IDevice& get_device()
{
   return *gs().device;
}

void destroy_backend()
{
   gs().general_descriptor_allocator.reset();
   gs().descriptor_set_layout_cache.reset();
   gs().pipeline_cache.reset();
   gs().queue_manager.reset();
   destroy_vma_allocator();
   destroy_device();
   destroy_debug_messenger();
   destroy_instance();
   clear_dt();
}

}// namespace triglav::vulkan_backend
