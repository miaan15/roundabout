#include "core.h"

#define VK_USE_PLATFORM_WIN32_KHR
#include <vulkan/vulkan.h>

IN_VAR bool running = true;

IN LRESULT CALLBACK window_proc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
    if (msg == WM_CLOSE) {
        running = false;
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wparam, lparam);
}

int main() {
    // windows
    HINSTANCE hinstance = GetModuleHandleW(NULL);

    WNDCLASSW wndclass = {
        .lpfnWndProc    = window_proc,
        .hInstance      = hinstance,
        .hCursor        = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW),
        .hbrBackground  = NULL,
        .lpszClassName  = L"roundabout",
    };
    RegisterClassW(&wndclass);

    HWND hwnd = {0}; {
        DWORD wnd_exstyle   = 0;
        DWORD wnd_style     = WS_OVERLAPPEDWINDOW;

        RECT wnd_rect = { 0, 0, 1280, 720 };
        AdjustWindowRectEx(&wnd_rect, wnd_style, FALSE, wnd_exstyle);

        hwnd = CreateWindowExW(
            wnd_exstyle,
            L"roundabout",
            L"Roundabout",
            wnd_style,
            CW_USEDEFAULT, CW_USEDEFAULT,
            wnd_rect.right - wnd_rect.left,
            wnd_rect.bottom - wnd_rect.top,
            NULL,
            NULL,
            hinstance,
            NULL
        );
    }

    // vulkan
    VkApplicationInfo app_info = {
        .sType              = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName   = "Roundabout",
        .apiVersion         = VK_API_VERSION_1_0,
    };

    VkInstance instance = {0}; {
        const char* extensions[] = {
            VK_KHR_SURFACE_EXTENSION_NAME,
            VK_KHR_WIN32_SURFACE_EXTENSION_NAME
        };
        VkInstanceCreateInfo c_info = {
            .sType                      = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
            .pApplicationInfo           = &app_info,
            .enabledExtensionCount      = sizeof(extensions) / sizeof(const char*),
            .ppEnabledExtensionNames    = extensions,
        };
        if (vkCreateInstance(&c_info, NULL, &instance) != VK_SUCCESS) {
            log_error("Failed to create VkInstance");
            return 1;
        }
    }

    VkSurfaceKHR surface = {0}; {
        VkWin32SurfaceCreateInfoKHR c_info = {
            .sType      = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR,
            .hinstance  = hinstance,
            .hwnd       = hwnd,
        };
        if (vkCreateWin32SurfaceKHR(instance, &c_info, NULL, &surface) != VK_SUCCESS) {
            log_error("Failed to create VkSurface (Win32)");
            return 1;
        }
    }

    i32 queue_family = -1;
    VkPhysicalDevice gpu = {0}; {
        u32 gpu_num = 0;
        vkEnumeratePhysicalDevices(instance, &gpu_num, NULL);
        VkPhysicalDevice gpus[8];
        vkEnumeratePhysicalDevices(instance, &gpu_num, gpus);

        for (i32 i = 0; i < gpu_num; i++) {
            u32 queue_num = 0;
            vkGetPhysicalDeviceQueueFamilyProperties(gpus[i], &queue_num, NULL);
            VkQueueFamilyProperties queues[16];
            vkGetPhysicalDeviceQueueFamilyProperties(gpus[i], &queue_num, queues);

            for (i32 j = 0; j < queue_num; j++) {
                VkBool32 can_present = VK_FALSE;
                vkGetPhysicalDeviceSurfaceSupportKHR(gpus[i], j, surface, &can_present);

                bool has_compute_shader = queues[j].queueFlags & VK_QUEUE_COMPUTE_BIT;

                if (can_present && has_compute_shader) {
                    gpu             = gpus[i];
                    queue_family    = j;
                    break;
                }
            }
            if (queue_family != -1) { break; }
        }

        if (queue_family == -1) {
            log_error("No suitable GPU found");
            return 1;
        }
    }

    VkDevice device = {0}; {
        float this_is_nothing_about_whether_jon_is_lazy_or_not = 1;
        VkDeviceQueueCreateInfo queue_c_info = {
            .sType              = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
            .queueFamilyIndex   = queue_family,
            .queueCount         = 1,
            .pQueuePriorities   = &this_is_nothing_about_whether_jon_is_lazy_or_not,
        };

        const char* extensions[] = {
            VK_KHR_SWAPCHAIN_EXTENSION_NAME
        };

        VkDeviceCreateInfo device_c_info = {
            .sType                      = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
            .queueCreateInfoCount       = 1,
            .pQueueCreateInfos          = &queue_c_info,
            .enabledExtensionCount      = sizeof(extensions) / sizeof(const char*),
            .ppEnabledExtensionNames    = extensions,
        };

        if (vkCreateDevice(gpu, &device_c_info, NULL, &device) != VK_SUCCESS) {
            log_error("Failed to create VkDevice");
            return 1;
        }
    }

    VkSwapchainKHR swapchain = {0}; {
        VkSurfaceCapabilitiesKHR surface_capability;
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(gpu, surface, &surface_capability);

        u32 format_count = 0;
        vkGetPhysicalDeviceSurfaceFormatsKHR(gpu, surface, &format_count, NULL);
        VkSurfaceFormatKHR formats[64];
        vkGetPhysicalDeviceSurfaceFormatsKHR(gpu, surface, &format_count, formats);
        VkSurfaceFormatKHR format = formats[0];

        u32 image_num = surface_capability.minImageCount + 1;
        if (surface_capability.maxImageCount > 0 && image_num > surface_capability.maxImageCount) {
            image_num = surface_capability.maxImageCount;
        }

        VkSwapchainCreateInfoKHR c_info = {
            .sType              = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
            .surface            = surface,
            .minImageCount      = image_num,
            .imageFormat        = format.format,
            .imageColorSpace    = format.colorSpace,
            .imageExtent        = surface_capability.currentExtent,
            .imageArrayLayers   = 1,
            .imageUsage         = VK_IMAGE_USAGE_STORAGE_BIT,
            .imageSharingMode   = VK_SHARING_MODE_EXCLUSIVE,
            .preTransform       = surface_capability.currentTransform,
            .compositeAlpha     = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
            .presentMode        = VK_PRESENT_MODE_IMMEDIATE_KHR,
            .clipped            = VK_TRUE,
        };

        if (vkCreateSwapchainKHR(device, &c_info, NULL, &swapchain) != VK_SUCCESS) {
            log_error("Failed to create VkSwapchain");
            return 1;
        }
    }

    //
    ShowWindow(hwnd, SW_SHOW);

    // loop
    MSG msg;
    while (running) {
        while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE)) {
            DispatchMessageW(&msg);
        }
    }

    vkDestroySwapchainKHR(device, swapchain, NULL);
    vkDestroyDevice(device, NULL);
    vkDestroySurfaceKHR(instance, surface, NULL);
    vkDestroyInstance(instance, NULL);

    DestroyWindow(hwnd);

    return 0;
}
