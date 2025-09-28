#pragma execution_character_set("utf-8")
#include <Windows.h>
#define VK_USE_PLATFORM_WIN32_KHR
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>

#include <map>
#include <iostream>
#include <stdexcept>
#include <cstdlib>
#include <vector>
#include <optional>
#include <set>
#include <limits> // Necessary for std::numeric_limits
#include <cstdint> // Necessary for uint32_t
#include <algorithm> // Necessary for std::clamp
#include <fstream>


class 你好播放 {
public:
    void 启动() {
        初始化窗口();
        初始化Vulkan();//createInstance
        主循环();
        释放();
    }

private:
    const int MAX_FRAMES_IN_FLIGHT = 2;

    static VKAPI_ATTR VkBool32 VKAPI_CALL 调试回调(
        VkDebugUtilsMessageSeverityFlagBitsEXT 消息严重性,
        VkDebugUtilsMessageTypeFlagsEXT 消息类型,
        const VkDebugUtilsMessengerCallbackDataEXT* 回调数据,
        void* 用户数据) {
        switch (消息严重性)
        {
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
            std::cerr << "[诊断]";
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
            std::cerr << "[普通]";
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
            std::cerr << "[警告]";
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
            std::cerr << "[严重]";
            break;
        default:
            std::cerr << "[异常]";
            break;
        }
        switch (消息类型)
        {
        case VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT:
            std::cerr << "[通常]";
            break;
        case VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT:
            std::cerr << "[违规]";
            break;
        case VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT:
            std::cerr << "[次等]";
            break;
        default:
            std::cerr << "[异常]";
            break;
        }
        std::cerr << "验证层: " << 回调数据->pMessage << std::endl;

        return VK_FALSE;
    }

    GLFWwindow* 窗口;//window
    VkInstance 实例;//instance
    const uint32_t 宽 = 800;//WIDTH 
    const uint32_t 高 = 600;//HEIGHT 

    const std::vector<const char*> 验证层 = {//validationLayers
        "VK_LAYER_KHRONOS_validation"
    };
    VkDebugUtilsMessengerEXT 调试消息;//debugMessenger

    VkPhysicalDevice 显卡设备 = VK_NULL_HANDLE;//physicalDevice 

    VkDevice 设备 = VK_NULL_HANDLE;//device
    VkQueue 图形队列;//graphicsQueue

    VkSurfaceKHR 窗口表面;//surface
    VkQueue 显示队列;//presentQueue

    const std::vector<const char*> 显卡扩展 = {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME
    };

    VkSwapchainKHR 替换链;//swapChain
    std::vector<VkImage> 替换链图像表;//swapChainImages
    VkFormat 替换链图像格式;
    VkExtent2D 替换链范围;

    std::vector<VkImageView> 替换链图像视图;//swapChainImageViews

    VkRenderPass 渲染通道;//renderPass

    VkPipelineLayout 管道布局; //pipelineLayout

    VkPipeline 图形管道;//graphicsPipeline

    std::vector<VkFramebuffer> 替换链缓冲区;

    VkCommandPool 命令池;
    std::vector<VkCommandBuffer> 命令缓冲区;

    std::vector<VkSemaphore>   图像可用信号;//imageAvailableSemaphore
    std::vector<VkSemaphore>  渲染完成信号;//renderFinishedSemaphore
    std::vector<VkFence>   ‌进行中栅栏;//inFlightFence

	bool 帧缓冲区大小已调整 = false;//framebufferResized

    uint32_t 当前帧 = 0;//currentFrame
#ifdef NDEBUG
    const bool 启用验证层 = false;//enableValidationLayers 
#else
    const bool 启用验证层 = true;//enableValidationLayers 
#endif // NDEBUG
    //initWindow
    void 初始化窗口() {
        glfwInit();
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
        窗口 = glfwCreateWindow(宽, 高, "Vulkan测试播放", nullptr, nullptr);
   
        glfwSetWindowUserPointer(窗口, this);
        glfwSetFramebufferSizeCallback(窗口, 帧缓冲区大小回调);
    }
    //initVulkan
    void 初始化Vulkan() {
        创建实例();//createInstance
        设置调试消息();//setupDebugMessenger
        创建窗口表面();//createSurface
        设置物理设备();//pickPhysicalDevice
        创建逻辑设备();//createLogicalDevice
        创建替换链();//createSwapChain
        创建图像视图();//createImageViews
        创建渲染过程();//createRenderPass
        创建图形管道();//createGraphicsPipeline
        创建帧缓冲区();//createFramebuffers
        创建命令池(); //createCommandPool
        创建命令缓冲区();//createCommandBuffer
        创建同步对象();//createSyncObjects
    }
    //mainLoop
    void 主循环() {
        while (!glfwWindowShouldClose(窗口)) {
            glfwPollEvents();
            画帧();//drawFrame
        }

        vkDeviceWaitIdle(设备);
    }
    //cleanup
    void 释放() {
        清理替换链();

        vkDestroyPipeline(设备, 图形管道, nullptr);
        vkDestroyPipelineLayout(设备, 管道布局, nullptr);
        vkDestroyRenderPass(设备, 渲染通道, nullptr);

        for (size_t i = 0; i < 替换链图像表.size(); i++) {
            vkDestroySemaphore(设备, 图像可用信号[i], nullptr);
            vkDestroySemaphore(设备, 渲染完成信号[i], nullptr);
        }
        for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
            vkDestroyFence(设备, ‌进行中栅栏[i], nullptr);
        }

        vkDestroyCommandPool(设备, 命令池, nullptr);

        vkDestroyDevice(设备, nullptr);

        if (启用验证层) {
            销毁调试工具消息_外部(实例, 调试消息, nullptr);
        }

        vkDestroySurfaceKHR(实例, 窗口表面, nullptr);
        vkDestroyInstance(实例, nullptr);

        glfwDestroyWindow(窗口);

        glfwTerminate();
    }

    //createInstance
    void 创建实例() {
        if (启用验证层 && !检查验证层支持()) {
            throw std::runtime_error("validation layers requested, but not available!");
        }

        VkApplicationInfo 应用信息{};//appInfo
        应用信息.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
        应用信息.pApplicationName = "你好！";
        应用信息.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
        应用信息.pEngineName = "没有引擎";
        应用信息.engineVersion = VK_MAKE_VERSION(1, 0, 0);
        应用信息.apiVersion = VK_API_VERSION_1_0;

        auto 扩展 = 获取需要的拓展();

        VkInstanceCreateInfo 创建信息{};//createInfo
        创建信息.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
        创建信息.pApplicationInfo = &应用信息;

        创建信息.flags |= VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR;

        创建信息.enabledExtensionCount = static_cast<uint32_t>(扩展.size());
        创建信息.ppEnabledExtensionNames = 扩展.data();

        VkDebugUtilsMessengerCreateInfoEXT 创建调试信息{};
        if (启用验证层) {
            创建信息.enabledLayerCount = static_cast<uint32_t>(验证层.size());
            创建信息.ppEnabledLayerNames = 验证层.data();

            填充调试消息创建信息(创建调试信息);
            创建信息.pNext = (VkDebugUtilsMessengerCreateInfoEXT*)&创建调试信息;
        }
        else {
            创建信息.enabledLayerCount = 0;

            创建信息.pNext = nullptr;
        }

        if (vkCreateInstance(&创建信息, nullptr, &实例) != VK_SUCCESS) {
            throw std::runtime_error("创建实例失败！");
        }
    }

    void 设置调试消息() {
        if (!启用验证层) return;

        VkDebugUtilsMessengerCreateInfoEXT 创建信息{};
        填充调试消息创建信息(创建信息);

        if (创建调试工具消息_外部(实例, &创建信息, nullptr, &调试消息) != VK_SUCCESS) {
            throw std::runtime_error("设置调试消息失败！");
        }

    }

    bool 检查验证层支持() {
        uint32_t 层数;
        vkEnumerateInstanceLayerProperties(&层数, nullptr);

        std::vector<VkLayerProperties> 可用图层(层数);
        vkEnumerateInstanceLayerProperties(&层数, 可用图层.data());

        for (const char* 层名 : 验证层) {
            bool 找到图层 = false;

            for (const auto& 图层属性 : 可用图层) {
                if (strcmp(层名, 图层属性.layerName) == 0) {
                    找到图层 = true;
                    break;
                }
            }

            if (!找到图层) {
                return false;
            }
        }

        return true;
    }

    std::vector<const char*> 获取需要的拓展() {//显卡的功能列表
        uint32_t 支持的扩展数量 = 0;//Vulkan所使用的显卡功能数量
        vkEnumerateInstanceExtensionProperties(nullptr, &支持的扩展数量, nullptr);
        std::vector<VkExtensionProperties> 支持的扩展(支持的扩展数量);
        vkEnumerateInstanceExtensionProperties(nullptr, &支持的扩展数量, 支持的扩展.data());

        uint32_t glfw扩展数量 = 0;
        const char** glfw扩展组 = glfwGetRequiredInstanceExtensions(&glfw扩展数量);

        std::vector<const char*> 已支持的扩展;
        std::vector<const char*> 不支持的扩展;
        for (uint32_t i = 0; i < glfw扩展数量; i++) {
            if (检查扩展是否支持(支持的扩展, glfw扩展组[i])) {
                已支持的扩展.emplace_back(glfw扩展组[i]);
            }
            else {
                不支持的扩展.emplace_back(glfw扩展组[i]);
            }
        }
        if (检查扩展是否支持(支持的扩展, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME)) {
            已支持的扩展.emplace_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
        }
        else {
            不支持的扩展.emplace_back(VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
        }

        已支持的扩展.push_back(VK_EXT_DEBUG_UTILS_EXTENSION_NAME);

        std::cout << "已支持的拓展:\n";
        for (const auto& 拓展 : 已支持的扩展) {
            std::cout << '\t' << 拓展 << '\n';
        }

        std::cout << "不支持的拓展:\n";
        for (const auto& 拓展 : 不支持的扩展) {
            std::cout << '\t' << 拓展 << '\n';
        }
        return 已支持的扩展;
    }
    bool 检查扩展是否支持(std::vector<VkExtensionProperties> 支持列表, const char* 当前扩展) {
        for (auto& 扩展 : 支持列表) {
            if (strcmp(扩展.extensionName, 当前扩展) == 0)return true;
        }
        return false;
    }

    VkResult 创建调试工具消息_外部(VkInstance 实例, const VkDebugUtilsMessengerCreateInfoEXT* 创建信息, const VkAllocationCallbacks* 分配器, VkDebugUtilsMessengerEXT* 调试消息) {
        auto 函数 = (PFN_vkCreateDebugUtilsMessengerEXT)vkGetInstanceProcAddr(实例, "vkCreateDebugUtilsMessengerEXT");
        if (函数 != nullptr) {
            return 函数(实例, 创建信息, 分配器, 调试消息);
        }
        else {
            return VK_ERROR_EXTENSION_NOT_PRESENT;
        }
    }
    void 销毁调试工具消息_外部(VkInstance 实例, VkDebugUtilsMessengerEXT 调试消息, const VkAllocationCallbacks* 分配器) {
        auto 函数 = (PFN_vkDestroyDebugUtilsMessengerEXT)vkGetInstanceProcAddr(实例, "vkDestroyDebugUtilsMessengerEXT");
        if (函数 != nullptr) {
            函数(实例, 调试消息, 分配器);
        }
    }
    void 填充调试消息创建信息(VkDebugUtilsMessengerCreateInfoEXT& createInfo) {
        createInfo = {};
        createInfo.sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
        createInfo.messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
        createInfo.messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
        createInfo.pfnUserCallback = 调试回调;
    }

    void 设置物理设备() {
        uint32_t 显卡数量 = 0;
        vkEnumeratePhysicalDevices(实例, &显卡数量, nullptr);
        if (显卡数量 == 0) {
            throw std::runtime_error("未找到支持Vulkan的GPU！");
        }
        std::vector<VkPhysicalDevice> 显卡列表(显卡数量);
        vkEnumeratePhysicalDevices(实例, &显卡数量, 显卡列表.data());

        for (const auto& 显卡 : 显卡列表) {
            if (适合的显卡(显卡)) {
                显卡设备 = 显卡;
                break;
            }
        }
        //std::multimap<int, VkPhysicalDevice> 候选列表;

        //for (const auto& 显卡 : 显卡列表) {
        //    int 评分 = 适合的显卡(显卡);
        //    候选列表.insert(std::make_pair(评分, 显卡));
        //}

        //if (候选列表.rbegin()->first > 0) {
        //    显卡设备 = 候选列表.rbegin()->second;
        //}
        if (显卡设备 == VK_NULL_HANDLE) {
            throw std::runtime_error("找不到合适的GPU！");
        }
    }
    bool 适合的显卡(VkPhysicalDevice 显卡) {
        队列系列索引 索引 = 查询队列系列(显卡);

        bool 支持的扩展 = 检查显卡扩展支持(显卡);

        bool 替换链满足 = false;
        if (支持的扩展) {
            替换链支持详细信息 替换链支持 = 查询替换链支持(显卡);
            替换链满足 = !替换链支持.格式.empty() && !替换链支持.显示模式.empty();
        }

        return 索引.已完成() && 支持的扩展 && 替换链满足;
    }
    //int 适合的显卡(VkPhysicalDevice 显卡) {
    //    VkPhysicalDeviceFeatures 显卡特性;
    //    vkGetPhysicalDeviceFeatures(显卡, &显卡特性);
    //    if (!显卡特性.geometryShader) {
    //        return 0;
    //    }

    //    VkPhysicalDeviceProperties 显卡属性;
    //    vkGetPhysicalDeviceProperties(显卡,&显卡属性);

    //    int 评分 = 0;

    //    if (显卡属性.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
    //        评分 += 1000;
    //    }

    //    评分 += 显卡属性.limits.maxImageDimension2D;

    //    return 评分;
    //}

    struct 队列系列索引 {//QueueFamilyIndices 
        std::optional<uint32_t> 图形系列;
        std::optional<uint32_t> 显示系列;

        bool 已完成() {
            return 图形系列.has_value() && 显示系列.has_value();
        }
    };
    队列系列索引 查询队列系列(VkPhysicalDevice 显卡) {
        队列系列索引 索引;

        uint32_t 队列系列数量 = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(显卡, &队列系列数量, nullptr);

        std::vector<VkQueueFamilyProperties> 队列系列(队列系列数量);
        vkGetPhysicalDeviceQueueFamilyProperties(显卡, &队列系列数量, 队列系列.data());

        int i = 0;
        for (const auto& 系列 : 队列系列) {
            if (系列.queueFlags & VK_QUEUE_GRAPHICS_BIT) {
                索引.图形系列 = i;
            }
            VkBool32 支持显示 = false;
            vkGetPhysicalDeviceSurfaceSupportKHR(显卡, i, 窗口表面, &支持显示);
            if (支持显示) {
                索引.显示系列 = i;
            }
            if (索引.已完成()) {
                break;
            }
            i++;
        }

        return 索引;
    }

    void 创建逻辑设备() {
        队列系列索引 索引 = 查询队列系列(显卡设备);

        std::vector<VkDeviceQueueCreateInfo> 队列创建信息表;
        std::set<uint32_t> 唯一队列系列表 = { 索引.图形系列.value(),索引.显示系列.value() };

        float 队列优先级 = 1.0f;
        for (uint32_t 队列系列 : 唯一队列系列表) {

            VkDeviceQueueCreateInfo 队列创建信息{};
            队列创建信息.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
            队列创建信息.queueFamilyIndex = 队列系列;
            队列创建信息.queueCount = 1;
            队列创建信息.pQueuePriorities = &队列优先级;
            队列创建信息表.push_back(队列创建信息);
        }

        VkPhysicalDeviceFeatures 设备特性{};

        VkDeviceCreateInfo 创建信息{};
        创建信息.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;

        创建信息.queueCreateInfoCount = static_cast<uint32_t>(队列创建信息表.size());
        创建信息.pQueueCreateInfos = 队列创建信息表.data();

        创建信息.pEnabledFeatures = &设备特性;

        创建信息.enabledExtensionCount = static_cast<uint32_t>(显卡扩展.size());
        创建信息.ppEnabledExtensionNames = 显卡扩展.data();

        if (启用验证层) {
            创建信息.enabledLayerCount = static_cast<uint32_t>(验证层.size());
            创建信息.ppEnabledLayerNames = 验证层.data();
        }
        else {
            创建信息.enabledLayerCount = 0;
        }

        if (vkCreateDevice(显卡设备, &创建信息, nullptr, &设备)) {
            throw std::runtime_error("创建逻辑设备失败！");
        }

        vkGetDeviceQueue(设备, 索引.图形系列.value(), 0, &图形队列);

        if (索引.图形系列.value() == 索引.显示系列.value()) 显示队列 = 图形队列;
        else vkGetDeviceQueue(设备, 索引.显示系列.value(), 0, &显示队列);
    }

    void 创建窗口表面() {
        //VkWin32SurfaceCreateInfoKHR 表面信息{};
        //表面信息.sType = VK_STRUCTURE_TYPE_WIN32_SURFACE_CREATE_INFO_KHR;
        //表面信息.hwnd = glfwGetWin32Window(窗口);
        //表面信息.hinstance = GetModuleHandleA(nullptr);
        if (glfwCreateWindowSurface(实例, 窗口, nullptr, &窗口表面) != VK_SUCCESS) {
            throw std::runtime_error("无法创建窗口表面！");
        }
    }

    bool 检查显卡扩展支持(VkPhysicalDevice 显卡) {//checkDeviceExtensionSupport
        uint32_t 扩展数量;
        vkEnumerateDeviceExtensionProperties(显卡, nullptr, &扩展数量, nullptr);

        std::vector<VkExtensionProperties> 可用扩展(扩展数量);
        vkEnumerateDeviceExtensionProperties(显卡, nullptr, &扩展数量, 可用扩展.data());

        std::set<std::string> 依赖扩展(显卡扩展.begin(), 显卡扩展.end());

        for (const auto& 扩展 : 可用扩展) {
            依赖扩展.erase(扩展.extensionName);
        }

        return 依赖扩展.empty();
    }
    struct 替换链支持详细信息 {//SwapChainSupportDetails 
        VkSurfaceCapabilitiesKHR 功能;
        std::vector<VkSurfaceFormatKHR> 格式;
        std::vector<VkPresentModeKHR> 显示模式;
    };
    替换链支持详细信息 查询替换链支持(VkPhysicalDevice 显卡) {
        替换链支持详细信息 详情;

        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(显卡, 窗口表面, &详情.功能);

        uint32_t 格式数量;
        vkGetPhysicalDeviceSurfaceFormatsKHR(显卡, 窗口表面, &格式数量, nullptr);

        if (格式数量 != 0) {
            详情.格式.resize(格式数量);
            vkGetPhysicalDeviceSurfaceFormatsKHR(显卡, 窗口表面, &格式数量, 详情.格式.data());
        }

        uint32_t 显示模式数量;
        vkGetPhysicalDeviceSurfacePresentModesKHR(显卡, 窗口表面, &显示模式数量, nullptr);

        if (显示模式数量 != 0) {
            详情.显示模式.resize(显示模式数量);
            vkGetPhysicalDeviceSurfacePresentModesKHR(显卡, 窗口表面, &显示模式数量, 详情.显示模式.data());
        }
        return 详情;
    }
    VkSurfaceFormatKHR 选择替换表面格式(const std::vector<VkSurfaceFormatKHR>& 可用格式表) {//chooseSwapSurfaceFormat
        for (const auto& 可用格式 : 可用格式表) {
            if (可用格式.format == VK_FORMAT_B8G8R8A8_SRGB && 可用格式.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) {
                return 可用格式;
            }
        }
        return 可用格式表[0];
    }
    VkPresentModeKHR 选择替换显示模式(const std::vector<VkPresentModeKHR>& 可用显示模式表) {
        for (const auto& 可用显示模式 : 可用显示模式表) {
            if (可用显示模式 == VK_PRESENT_MODE_MAILBOX_KHR) {
                return 可用显示模式;
            }
        }
        return VK_PRESENT_MODE_FIFO_KHR;
    }
    VkExtent2D 选择替换范围(const VkSurfaceCapabilitiesKHR& 功能) {
        if (功能.currentExtent.width != (std::numeric_limits<uint32_t>::max)()) {
            return 功能.currentExtent;
        }
        else {
            int 宽, 高;
            glfwGetFramebufferSize(窗口, &宽, &高);

            VkExtent2D 实际范围 = {
                static_cast<uint32_t>(宽),
                static_cast<uint32_t>(高)
            };

            实际范围.width = std::clamp(实际范围.width, 功能.minImageExtent.width, 功能.maxImageExtent.width);
            实际范围.height = std::clamp(实际范围.height, 功能.minImageExtent.height, 功能.maxImageExtent.height);

            return 实际范围;
        }
    }
    void 创建替换链() {
        替换链支持详细信息 替换链支持 = 查询替换链支持(显卡设备);

        VkSurfaceFormatKHR 表面格式 = 选择替换表面格式(替换链支持.格式);
        VkPresentModeKHR 显示模式 = 选择替换显示模式(替换链支持.显示模式);
        VkExtent2D 范围 = 选择替换范围(替换链支持.功能);

        uint32_t 图像数量 = 替换链支持.功能.minImageCount + 1;

        if (替换链支持.功能.minImageCount > 0 && 图像数量 > 替换链支持.功能.maxImageCount) {
            图像数量 = 替换链支持.功能.maxImageCount;
        }

        VkSwapchainCreateInfoKHR 创建信息{};
        创建信息.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
        创建信息.surface = 窗口表面;

        创建信息.minImageCount = 图像数量;
        创建信息.imageFormat = 表面格式.format;
        创建信息.imageColorSpace = 表面格式.colorSpace;
        创建信息.imageExtent = 范围;
        创建信息.imageArrayLayers = 1;
        创建信息.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;

        队列系列索引 索引 = 查询队列系列(显卡设备);
        uint32_t 队列系列索引表[] = { 索引.图形系列.value(), 索引.显示系列.value() };

        if (索引.图形系列 != 索引.显示系列) {
            创建信息.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
            创建信息.queueFamilyIndexCount = 2;
            创建信息.pQueueFamilyIndices = 队列系列索引表;
        }
        else {
            创建信息.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
            创建信息.queueFamilyIndexCount = 0; // Optional
            创建信息.pQueueFamilyIndices = nullptr; // Optional
        }

        创建信息.preTransform = 替换链支持.功能.currentTransform;

        创建信息.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;

        创建信息.presentMode = 显示模式;
        创建信息.clipped = VK_TRUE;

        创建信息.oldSwapchain = VK_NULL_HANDLE;

        if (vkCreateSwapchainKHR(设备, &创建信息, nullptr, &替换链) != VK_SUCCESS) {
            throw std::runtime_error("创建交换链失败！");
        }

        vkGetSwapchainImagesKHR(设备, 替换链, &图像数量, nullptr);
        替换链图像表.resize(图像数量);
        vkGetSwapchainImagesKHR(设备, 替换链, &图像数量, 替换链图像表.data());

        替换链图像格式 = 表面格式.format;
        替换链范围 = 范围;
    }

    void 创建图像视图() {
        替换链图像视图.resize(替换链图像表.size());

        for (size_t i = 0; i < 替换链图像表.size(); i++) {
            VkImageViewCreateInfo 创建信息{};
            创建信息.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
            创建信息.image = 替换链图像表[i];

            创建信息.viewType = VK_IMAGE_VIEW_TYPE_2D;
            创建信息.format = 替换链图像格式;

            创建信息.components.r = VK_COMPONENT_SWIZZLE_IDENTITY;
            创建信息.components.g = VK_COMPONENT_SWIZZLE_IDENTITY;
            创建信息.components.b = VK_COMPONENT_SWIZZLE_IDENTITY;
            创建信息.components.a = VK_COMPONENT_SWIZZLE_IDENTITY;

            创建信息.subresourceRange.aspectMask = VK_IMAGE_ASPECT_COLOR_BIT;
            创建信息.subresourceRange.baseMipLevel = 0;
            创建信息.subresourceRange.levelCount = 1;
            创建信息.subresourceRange.baseArrayLayer = 0;
            创建信息.subresourceRange.layerCount = 1;

            if (vkCreateImageView(设备, &创建信息, nullptr, &替换链图像视图[i]) != VK_SUCCESS) {
                throw std::runtime_error("图形视图创建失败！");
            }
        }
    }

    void 创建图形管道() {
        auto vert着色器代码 = 读取文件("shaders/vert.spv");
        auto frag着色器代码 = 读取文件("shaders/frag.spv");

        VkShaderModule vert着色器模块 = 创建着色器模块(vert着色器代码);
        VkShaderModule frag着色器模块 = 创建着色器模块(frag着色器代码);

        VkPipelineShaderStageCreateInfo vert着色器阶段信息{};
        vert着色器阶段信息.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        vert着色器阶段信息.stage = VK_SHADER_STAGE_VERTEX_BIT;

        vert着色器阶段信息.module = vert着色器模块;
        vert着色器阶段信息.pName = "main";

        VkPipelineShaderStageCreateInfo frag着色器阶段信息{};
        frag着色器阶段信息.sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO;
        frag着色器阶段信息.stage = VK_SHADER_STAGE_FRAGMENT_BIT;
        frag着色器阶段信息.module = frag着色器模块;
        frag着色器阶段信息.pName = "main";

        VkPipelineShaderStageCreateInfo 着色器阶段[] = { vert着色器阶段信息,frag着色器阶段信息 };

        std::vector<VkDynamicState> 动态状态表 = {
            VK_DYNAMIC_STATE_VIEWPORT,
            VK_DYNAMIC_STATE_SCISSOR
        };

        VkPipelineDynamicStateCreateInfo 动态状态{};
        动态状态.sType = VK_STRUCTURE_TYPE_PIPELINE_DYNAMIC_STATE_CREATE_INFO;
        动态状态.dynamicStateCount = static_cast<uint32_t>(动态状态表.size());
        动态状态.pDynamicStates = 动态状态表.data();

        VkPipelineVertexInputStateCreateInfo 顶点输入信息{};
        顶点输入信息.sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO;
        顶点输入信息.vertexBindingDescriptionCount = 0;
        顶点输入信息.pVertexBindingDescriptions = nullptr;
        顶点输入信息.vertexAttributeDescriptionCount = 0;
        顶点输入信息.pVertexAttributeDescriptions = nullptr;

        VkPipelineInputAssemblyStateCreateInfo 输入组件{};
        输入组件.sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO;
        输入组件.topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP;
        输入组件.primitiveRestartEnable = VK_FALSE;

        VkViewport 视口{};
        视口.x = 0.0f;
        视口.y = 0.0f;
        视口.width = (float)替换链范围.width;
        视口.height = (float)替换链范围.height;
        视口.minDepth = 0.0f;
        视口.maxDepth = 1.0f;

        VkRect2D 裁剪{};
        裁剪.offset = { 0,0 };
        裁剪.extent = 替换链范围;

        VkPipelineViewportStateCreateInfo 视口状态{};
        视口状态.sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO;
        视口状态.viewportCount = 1;
        视口状态.pViewports = &视口;
        视口状态.scissorCount = 1;
        视口状态.pScissors = &裁剪;

        VkPipelineRasterizationStateCreateInfo 光栅器{};
        光栅器.sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO;
        光栅器.depthClampEnable = VK_FALSE;

        光栅器.rasterizerDiscardEnable = VK_FALSE;

        光栅器.polygonMode = VK_POLYGON_MODE_FILL;

        光栅器.lineWidth = 1.0f;

        光栅器.cullMode = VK_CULL_MODE_BACK_BIT;
        光栅器.frontFace = VK_FRONT_FACE_CLOCKWISE;

        光栅器.depthBiasEnable = VK_FALSE;
        光栅器.depthBiasConstantFactor = 0.0f;
        光栅器.depthBiasClamp = 0.0f;
        光栅器.depthBiasSlopeFactor = 0.0f;

        VkPipelineMultisampleStateCreateInfo 多重采样{};
        多重采样.sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO;
        多重采样.sampleShadingEnable = VK_FALSE;
        多重采样.rasterizationSamples = VK_SAMPLE_COUNT_1_BIT;
        多重采样.minSampleShading = 1.0f;
        多重采样.pSampleMask = nullptr;
        多重采样.alphaToCoverageEnable = VK_FALSE;
        多重采样.alphaToOneEnable = VK_FALSE;

        VkPipelineColorBlendAttachmentState 颜色混合附件{};
        颜色混合附件.colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT | VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
        颜色混合附件.blendEnable = VK_FALSE;
        颜色混合附件.srcColorBlendFactor = VK_BLEND_FACTOR_ONE; // Optional
        颜色混合附件.dstColorBlendFactor = VK_BLEND_FACTOR_ZERO; // Optional
        颜色混合附件.colorBlendOp = VK_BLEND_OP_ADD; // Optional
        颜色混合附件.srcAlphaBlendFactor = VK_BLEND_FACTOR_ONE; // Optional
        颜色混合附件.dstAlphaBlendFactor = VK_BLEND_FACTOR_ZERO; // Optional
        颜色混合附件.alphaBlendOp = VK_BLEND_OP_ADD; // Optional

        VkPipelineColorBlendStateCreateInfo 颜色混合{};
        颜色混合.sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO;
        颜色混合.logicOpEnable = VK_FALSE;
        颜色混合.logicOp = VK_LOGIC_OP_COPY; // Optional
        颜色混合.attachmentCount = 1;
        颜色混合.pAttachments = &颜色混合附件;
        颜色混合.blendConstants[0] = 0.0f; // Optional
        颜色混合.blendConstants[1] = 0.0f; // Optional
        颜色混合.blendConstants[2] = 0.0f; // Optional
        颜色混合.blendConstants[3] = 0.0f; // Optional

        VkPipelineLayoutCreateInfo 管道布局信息{};
        管道布局信息.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        管道布局信息.setLayoutCount = 0; // Optional
        管道布局信息.pSetLayouts = nullptr; // Optional
        管道布局信息.pushConstantRangeCount = 0; // Optional
        管道布局信息.pPushConstantRanges = nullptr; // Optional

        if (vkCreatePipelineLayout(设备, &管道布局信息, nullptr, &管道布局) != VK_SUCCESS) {
            throw std::runtime_error("创建管道布局失败!");
        }

        VkGraphicsPipelineCreateInfo 管道信息{};
        管道信息.sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO;
        管道信息.stageCount = 2;
        管道信息.pStages = 着色器阶段;

        管道信息.pVertexInputState = &顶点输入信息;
        管道信息.pInputAssemblyState = &输入组件;
        管道信息.pViewportState = &视口状态;
        管道信息.pRasterizationState = &光栅器;
        管道信息.pMultisampleState = &多重采样;
        管道信息.pDepthStencilState = nullptr; // Optional
        管道信息.pColorBlendState = &颜色混合;
        管道信息.pDynamicState = &动态状态;

        管道信息.layout = 管道布局;

        管道信息.renderPass = 渲染通道;
        管道信息.subpass = 0;

        管道信息.basePipelineHandle = VK_NULL_HANDLE; // Optional
        管道信息.basePipelineIndex = -1; // Optional

        if (vkCreateGraphicsPipelines(设备, VK_NULL_HANDLE, 1, &管道信息, nullptr, &图形管道) != VK_SUCCESS) {
            throw std::runtime_error("创建图形管道失败!");
        }


        vkDestroyShaderModule(设备, frag着色器模块,nullptr);
        vkDestroyShaderModule(设备, vert着色器模块,nullptr);
    }
    static std::vector<char> 读取文件(const std::string& 文件名称) {
        std::ifstream 文件(文件名称, std::ios::ate | std::ios::binary);

        if (!文件.is_open()) {
            throw std::runtime_error("打开文件失败!");
        }

        size_t 文件长度 = (size_t)文件.tellg();
        std::vector<char> 缓冲(文件长度);

        文件.seekg(0);
        文件.read(缓冲.data(), 文件长度);

        文件.close();

        return 缓冲;
    }
    VkShaderModule 创建着色器模块(const std::vector<char>& 代码) {
        VkShaderModuleCreateInfo 创建信息{};
        创建信息.sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO;
        创建信息.codeSize = 代码.size();
        创建信息.pCode = reinterpret_cast<const uint32_t*>(代码.data());

        VkShaderModule 着色器模块;
        if (vkCreateShaderModule(设备, &创建信息, nullptr, &着色器模块) != VK_SUCCESS) {
            throw std::runtime_error("创建着色器模块失败！");
        }

        return 着色器模块;
    }

    void 创建渲染过程() {
        VkAttachmentDescription 颜色附件{};
        颜色附件.format = 替换链图像格式;
        颜色附件.samples = VK_SAMPLE_COUNT_1_BIT;

        颜色附件.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        颜色附件.storeOp = VK_ATTACHMENT_STORE_OP_STORE;

        颜色附件.stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        颜色附件.stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;

        颜色附件.initialLayout = VK_IMAGE_LAYOUT_UNDEFINED;
        颜色附件.finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR;

        VkAttachmentReference 颜色附件参考{};
        颜色附件参考.attachment = 0;
        颜色附件参考.layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;

        VkSubpassDescription 次通道{};
        次通道.pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS;

        次通道.colorAttachmentCount = 1;
        次通道.pColorAttachments = &颜色附件参考;

        VkRenderPassCreateInfo 渲染通道信息{};
        渲染通道信息.sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO;
        渲染通道信息.attachmentCount = 1;
        渲染通道信息.pAttachments = &颜色附件;
        渲染通道信息.subpassCount = 1;
        渲染通道信息.pSubpasses = &次通道;

        VkSubpassDependency 依赖{};
        依赖.srcSubpass = VK_SUBPASS_EXTERNAL;
        依赖.dstSubpass = 0;

        依赖.srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        依赖.dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT; // 必须设置
        依赖.srcAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;
        依赖.dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT;         // 推荐设置

        渲染通道信息.dependencyCount = 1;
        渲染通道信息.pDependencies = &依赖;

        if (vkCreateRenderPass(设备, &渲染通道信息, nullptr, &渲染通道) != VK_SUCCESS) {
            throw std::runtime_error("创建渲染管道失败!");
        }
    }

    void 创建帧缓冲区() {
        替换链缓冲区.resize(替换链图像视图.size());

        for (size_t i = 0; i < 替换链缓冲区.size(); i++) {
            VkImageView 附件[] = {
                替换链图像视图[i]
            };

            VkFramebufferCreateInfo 缓冲区信息{};
            缓冲区信息.sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO;
            缓冲区信息.renderPass = 渲染通道;
            缓冲区信息.attachmentCount = 1;
            缓冲区信息.pAttachments = 附件;
            缓冲区信息.width = 替换链范围.width;
            缓冲区信息.height = 替换链范围.height;
            缓冲区信息.layers = 1;

            if (vkCreateFramebuffer(设备, &缓冲区信息, nullptr, &替换链缓冲区[i]) != VK_SUCCESS) {
                throw std::runtime_error("创建缓冲区失败!");
            }
        }
    }

    void 创建命令池() {
        队列系列索引 队列系列 = 查询队列系列(显卡设备);

        VkCommandPoolCreateInfo 池信息{};
        池信息.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        池信息.flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT;
        池信息.queueFamilyIndex = 队列系列.图形系列.value();

        if (vkCreateCommandPool(设备, &池信息, nullptr, &命令池) != VK_SUCCESS) {
            throw std::runtime_error("创建命令池失败!");
        }
    }

    void 创建命令缓冲区() {
        命令缓冲区.resize(MAX_FRAMES_IN_FLIGHT);

        VkCommandBufferAllocateInfo 分配信息{};
        分配信息.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        分配信息.commandPool = 命令池;
        分配信息.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
        分配信息.commandBufferCount = (uint32_t)命令缓冲区.size();

        if (vkAllocateCommandBuffers(设备, &分配信息, 命令缓冲区.data()) != VK_SUCCESS) {
            throw std::runtime_error("创建命令缓冲区失败!");
        }
    }
    void 记录命令缓冲区(VkCommandBuffer 命令缓冲区, uint32_t 图像索引) {
        VkCommandBufferBeginInfo 启动信息{};
        启动信息.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
        启动信息.flags = 0; // Optional
        启动信息.pInheritanceInfo = nullptr; // Optional

        if (vkBeginCommandBuffer(命令缓冲区, &启动信息) != VK_SUCCESS) {
            throw std::runtime_error("无法启动录制命令缓冲区！");
        }

        VkRenderPassBeginInfo 渲染通道信息{};
        渲染通道信息.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
        渲染通道信息.renderPass = 渲染通道;
        渲染通道信息.framebuffer = 替换链缓冲区[图像索引];

        渲染通道信息.renderArea.offset = { 0, 0 };
        渲染通道信息.renderArea.extent = 替换链范围;

        VkClearValue 纯净颜色 = { {{0.0f, 0.0f, 0.0f, 1.0f}} };
        渲染通道信息.clearValueCount = 1;
        渲染通道信息.pClearValues = &纯净颜色;

        vkCmdBeginRenderPass(命令缓冲区, &渲染通道信息, VK_SUBPASS_CONTENTS_INLINE);
    
        vkCmdBindPipeline(命令缓冲区, VK_PIPELINE_BIND_POINT_GRAPHICS, 图形管道);
    
        VkViewport 视口{};
        视口.x = 0.0f;
        视口.y = 0.0f;
        视口.width = static_cast<float>(替换链范围.width);
        视口.height = static_cast<float>(替换链范围.height);
        视口.minDepth = 0.0f;
        视口.maxDepth = 1.0f;
        vkCmdSetViewport(命令缓冲区, 0, 1, &视口);

        VkRect2D 裁剪{};
        裁剪.offset = { 0, 0 };
        裁剪.extent = 替换链范围;
        vkCmdSetScissor(命令缓冲区, 0, 1, &裁剪);

        vkCmdDraw(命令缓冲区, 6, 1, 0, 0);

        vkCmdEndRenderPass(命令缓冲区);

        if (vkEndCommandBuffer(命令缓冲区) != VK_SUCCESS) {
            throw std::runtime_error("无法记录命令缓冲区！");
        }
    }

    void 画帧() {
        vkWaitForFences(设备, 1, &‌进行中栅栏[当前帧], VK_TRUE, UINT64_MAX);

        uint32_t 图像索引;
        VkResult 结果= vkAcquireNextImageKHR(设备, 替换链, UINT64_MAX, 图像可用信号[当前帧], VK_NULL_HANDLE, &图像索引);
   
        if (结果 == VK_ERROR_OUT_OF_DATE_KHR || 结果 == VK_SUBOPTIMAL_KHR || 帧缓冲区大小已调整) {
			帧缓冲区大小已调整 = false;
            重新创建替换链();
            return;
        }else if(结果 != VK_SUCCESS){
            throw std::runtime_error("无法获取替换链图像!");
		}

        vkResetFences(设备, 1, &‌进行中栅栏[当前帧]);

        vkResetCommandBuffer(命令缓冲区[当前帧], 0);

        记录命令缓冲区(命令缓冲区[当前帧], 图像索引);

        VkSubmitInfo 提交信息{};
        提交信息.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO;

        VkSemaphore 等待信号[] = { 图像可用信号[当前帧] };
        VkPipelineStageFlags 等待阶段[] = { VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT };
        提交信息.waitSemaphoreCount = 1;
        提交信息.pWaitSemaphores = 等待信号;
        提交信息.pWaitDstStageMask = 等待阶段;

        提交信息.commandBufferCount = 1;
        提交信息.pCommandBuffers = &命令缓冲区[当前帧];

        VkSemaphore 信号[] = { 渲染完成信号[当前帧] };
        提交信息.signalSemaphoreCount = 1;
        提交信息.pSignalSemaphores = 信号;

        if (vkQueueSubmit(图形队列, 1, &提交信息, ‌进行中栅栏[当前帧]) != VK_SUCCESS) {
            throw std::runtime_error("未能提交绘图命令缓冲区!");
        }

        VkPresentInfoKHR 显示信息{};
        显示信息.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;

        显示信息.waitSemaphoreCount = 1;
        显示信息.pWaitSemaphores = 信号;

        VkSwapchainKHR 替换链表[] = { 替换链 };
        显示信息.swapchainCount = 1;
        显示信息.pSwapchains = 替换链表;
        显示信息.pImageIndices = &图像索引;

        显示信息.pResults = nullptr; // Optional

        结果 = vkQueuePresentKHR(显示队列, &显示信息);

        if (结果 == VK_ERROR_OUT_OF_DATE_KHR || 结果 == VK_SUBOPTIMAL_KHR || 帧缓冲区大小已调整) {
			帧缓冲区大小已调整 = false;
            重新创建替换链();
        }else if (结果 != VK_SUCCESS) {
            throw std::runtime_error("替换链显示失败!");
		}

		当前帧 = (当前帧 + 1) % MAX_FRAMES_IN_FLIGHT;
    }
    void 创建同步对象() {
        size_t 图像数量 = 替换链图像表.size();
		图像可用信号.resize(图像数量);
        渲染完成信号.resize(图像数量);
        ‌进行中栅栏.resize(MAX_FRAMES_IN_FLIGHT);

        VkSemaphoreCreateInfo 信号信息{};
        信号信息.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;

        VkFenceCreateInfo 栅栏信息{};
        栅栏信息.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO;
        栅栏信息.flags = VK_FENCE_CREATE_SIGNALED_BIT;

        for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
            if (vkCreateSemaphore(设备, &信号信息, nullptr, &图像可用信号[i]) != VK_SUCCESS ||
                vkCreateSemaphore(设备, &信号信息, nullptr, &渲染完成信号[i]) != VK_SUCCESS) {
                throw std::runtime_error("创建信号失败!");
            }
        }

        for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
            if (vkCreateFence(设备, &栅栏信息, nullptr, &‌进行中栅栏[i]) != VK_SUCCESS) {
                throw std::runtime_error("创建栅栏失败!");
            }
        }
    }

    void 重新创建替换链() {
        int 宽 = 0, 高 = 0;
        glfwGetFramebufferSize(窗口, &宽, &高);
        while (宽 == 0 || 高 == 0) {
            glfwGetFramebufferSize(窗口, &宽, &高);
            glfwWaitEvents();
        }

		vkDeviceWaitIdle(设备);

        清理替换链(); //cleanupSwapChain

		创建替换链();
        创建图像视图();
		创建帧缓冲区();
    }
    void 清理替换链() {
        for (auto 缓冲区 : 替换链缓冲区) {
            vkDestroyFramebuffer(设备, 缓冲区, nullptr);
        }
        for (auto 图像视图 : 替换链图像视图) {
            vkDestroyImageView(设备, 图像视图, nullptr);
        }
        vkDestroySwapchainKHR(设备, 替换链, nullptr);
	}
    static void 帧缓冲区大小回调(GLFWwindow* 窗口, int 宽, int 高) {
        auto 应用 = reinterpret_cast<你好播放*>(glfwGetWindowUserPointer(窗口));
        应用->帧缓冲区大小已调整 = true;
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    你好播放 接口;

    try {
        接口.启动();
    }
    catch (const std::exception& 异常) {
        std::cerr << 异常.what() << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}