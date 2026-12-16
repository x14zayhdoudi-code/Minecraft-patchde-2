#include <jni.h>

#include <android/log.h>
#include <vulkan/vulkan.h>

#include <sstream>
#include <string>
#include <vector>

namespace {
void appendExtensions(const char* label,
                      const std::vector<VkExtensionProperties>& extensions,
                      std::ostringstream& report) {
    report << label;
    for (const auto& extension : extensions) {
        report << extension.extensionName << "\n";
    }
}

bool hasExtension(const std::vector<VkExtensionProperties>& extensions,
                  const char* name) {
    for (const auto& extension : extensions) {
        if (std::string(extension.extensionName) == name) {
            return true;
        }
    }
    return false;
}
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_artx_raymobile_MainActivity_getVulkanCapabilities(
    JNIEnv* env,
    jobject /* this */
) {
    std::ostringstream report;

    VkApplicationInfo appInfo{
        VK_STRUCTURE_TYPE_APPLICATION_INFO,
        nullptr,
        "ArtX Ray",
        VK_MAKE_API_VERSION(0, 1, 0, 0),
        "ArtX Engine",
        VK_MAKE_API_VERSION(0, 1, 0, 0),
        VK_API_VERSION_1_1
    };
    VkInstanceCreateInfo instanceInfo{
        VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        nullptr,
        0,
        &appInfo,
        0,
        nullptr,
        0,
        nullptr
    };

    VkInstance instance = VK_NULL_HANDLE;
    VkResult result = vkCreateInstance(&instanceInfo, nullptr, &instance);
    if (result != VK_SUCCESS) {
        return env->NewStringUTF("تعذر إنشاء Vulkan.\nتحقق من تحديث نظام Android وواجهة GPU.");
    }

    uint32_t deviceCount = 0;
    result = vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
    if (result != VK_SUCCESS || deviceCount == 0) {
        vkDestroyInstance(instance, nullptr);
        return env->NewStringUTF("لم يتم العثور على أي محرك رسومي Vulkan.");
    }

    std::vector<VkPhysicalDevice> devices(deviceCount);
    vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());

    bool rayTracingSupported = false;
    bool accelerationStructureSupported = false;
    bool deferredOperationSupported = false;
    bool rtxPipelineSupported = false;

    VkPhysicalDeviceProperties properties{};
    for (VkPhysicalDevice device : devices) {
        vkGetPhysicalDeviceProperties(device, &properties);
        report << "الجهاز: " << properties.deviceName << "\n";
        report << "API: "
               << VK_API_VERSION_MAJOR(properties.apiVersion) << "."
               << VK_API_VERSION_MINOR(properties.apiVersion) << "."
               << VK_API_VERSION_PATCH(properties.apiVersion) << "\n";

        uint32_t extensionCount = 0;
        vkEnumerateDeviceExtensionProperties(device, nullptr, &extensionCount, nullptr);
        std::vector<VkExtensionProperties> extensions(extensionCount);
        vkEnumerateDeviceExtensionProperties(
            device, nullptr, &extensionCount, extensions.data()
        );

        accelerationStructureSupported =
            accelerationStructureSupported ||
            hasExtension(extensions, "VK_KHR_acceleration_structure");
        rtxPipelineSupported =
            rtxPipelineSupported ||
            hasExtension(extensions, "VK_KHR_ray_tracing_pipeline");
        deferredOperationSupported =
            deferredOperationSupported ||
            hasExtension(extensions, "VK_KHR_deferred_host_operations");
        rayTracingSupported =
            accelerationStructureSupported &&
            rtxPipelineSupported &&
            deferredOperationSupported;
    }

    report << "\nVulkan Ray Tracing: ";
    if (rayTracingSupported) {
        report << "مكفي وداعم\n";
    } else {
        report << "غير مدعوم\n";
    }

    report << "Acceleration Structure: "
           << (accelerationStructureSupported ? "نعم\n" : "لا\n");
    report << "Ray Tracing Pipeline: "
           << (rtxPipelineSupported ? "نعم\n" : "لا\n");
    report << "Deferred Operations: "
           << (deferredOperationSupported ? "نعم\n" : "لا\n");

    if (!rayTracingSupported) {
        report << "\nسيتم استخدام وضع إضاءة تقليدي.";
    }

    vkDestroyInstance(instance, nullptr);
    return env->NewStringUTF(report.str().c_str());
}
