#pragma once
#include <vulkan/vulkan.h>
#include <android/native_window.h>
namespace SpiderWii {
class VulkanRenderer {
public:
    bool InitSurface(ANativeWindow* window);
    void DestroySurface();
    void RenderFrame(float pulsePhase);
private:
    ANativeWindow* m_window = nullptr;
    VkInstance m_instance = VK_NULL_HANDLE;
    VkSurfaceKHR m_surface = VK_NULL_HANDLE;
    VkPhysicalDevice m_physicalDevice = VK_NULL_HANDLE;
    VkDevice m_device = VK_NULL_HANDLE;
    VkQueue m_graphicsQueue = VK_NULL_HANDLE;
    VkSwapchainKHR m_swapchain = VK_NULL_HANDLE;
    VkCommandPool m_cmdPool = VK_NULL_HANDLE;
    VkCommandBuffer m_cmdBuffer = VK_NULL_HANDLE;
    VkSemaphore m_imageAvailable = VK_NULL_HANDLE;
    VkSemaphore m_renderFinished = VK_NULL_HANDLE;
    uint32_t m_queueFamilyIndex = 0, m_imageCount = 0;
    VkImage* m_swapchainImages = nullptr;
};
}
