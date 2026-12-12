/*
 * Pokémon Stadium Recomp — Fase 5.3C: Vulkan Triangle Smoke Test (RADV / PS4)
 *
 * Copyright (c) 2026 Mikołaj Mikołajczyk (orbis-porting-kit example)
 * Copyright (c) 2026 Pokémon Stadium Recomp Contributors
 * SPDX-License-Identifier: MIT
 *
 * Purpose:
 *   Validates Vulkan/RADV rendering and WSI presentation on PS4 using the
 *   orbis-sdk-v1 bundle (libvulkan_radeon.a + ps4-vkloader).
 *   Draws a solid centered triangle for 1024 frames and records presentation metrics.
 */

#include <orbis_prefix.h>

#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#include <vulkan/vulkan.h>
#include <orbis/libkernel.h>

#include "triangle_vert_spv.h"
#include "triangle_frag_spv.h"

#define TARGET_FRAMES 1024UL

static void say(const char *fmt, ...)
{
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf) - 2, fmt, ap);
    va_end(ap);
    strcat(buf, "\n");
    sceKernelDebugOutText(0, buf);
    fputs(buf, stdout);
    fflush(stdout);
}

static void must(VkResult r, const char *what)
{
    if (r != VK_SUCCESS) {
        say("triangle: [FATAL] %s failed with VkResult %d", what, (int)r);
        say("triangle: idling so debug logs can be inspected; exit via PS button");
        for (;;) {
            sleep(1);
        }
    }
    say("triangle: [OK] %s", what);
}

static double get_time_sec(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

int main(void)
{
    say("================================================================");
    say("  Pokemon Stadium PS4 — Phase 5.3C: Vulkan Triangle Smoke Test  ");
    say("  Stack: Mesa RADV (orbis-sdk-v1) + ps4-vkloader + WSI VideoOut ");
    say("================================================================");

    /* 1. Instance creation */
    const char *inst_extensions[] = {
        "VK_KHR_surface",
        "VK_EXT_headless_surface"
    };
    uint32_t inst_ext_count = sizeof(inst_extensions) / sizeof(inst_extensions[0]);

    VkApplicationInfo app_info = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = "ps4_vulkan_triangle",
        .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
        .pEngineName = "StadiumRecompVulkanTest",
        .engineVersion = VK_MAKE_VERSION(1, 0, 0),
        .apiVersion = VK_API_VERSION_1_1,
    };

    VkInstanceCreateInfo inst_ci = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &app_info,
        .enabledExtensionCount = inst_ext_count,
        .ppEnabledExtensionNames = inst_extensions,
    };

    VkInstance instance = VK_NULL_HANDLE;
    must(vkCreateInstance(&inst_ci, NULL, &instance), "vkCreateInstance");

    /* 2. WSI Headless Surface creation */
    VkHeadlessSurfaceCreateInfoEXT surface_ci = {
        .sType = VK_STRUCTURE_TYPE_HEADLESS_SURFACE_CREATE_INFO_EXT,
    };
    VkSurfaceKHR surface = VK_NULL_HANDLE;
    must(vkCreateHeadlessSurfaceEXT(instance, &surface_ci, NULL, &surface), "vkCreateHeadlessSurfaceEXT");

    /* 3. Physical Device Enumeration & Selection */
    uint32_t phys_count = 0;
    must(vkEnumeratePhysicalDevices(instance, &phys_count, NULL), "vkEnumeratePhysicalDevices(count)");
    if (phys_count == 0) {
        say("triangle: [FATAL] No Vulkan physical devices found. RADV failed to initialize GPU.");
        for (;;) sleep(1);
    }
    say("triangle: found %u physical device(s)", phys_count);

    VkPhysicalDevice phys_devices[4];
    if (phys_count > 4) phys_count = 4;
    must(vkEnumeratePhysicalDevices(instance, &phys_count, phys_devices), "vkEnumeratePhysicalDevices(list)");
    VkPhysicalDevice phys_device = phys_devices[0];

    VkPhysicalDeviceProperties props;
    vkGetPhysicalDeviceProperties(phys_device, &props);
    say("triangle: GPU: '%s', Vulkan API: %u.%u.%u, Driver: 0x%08x, Type: %d",
        props.deviceName,
        VK_VERSION_MAJOR(props.apiVersion),
        VK_VERSION_MINOR(props.apiVersion),
        VK_VERSION_PATCH(props.apiVersion),
        props.driverVersion,
        (int)props.deviceType);

    /* 4. Find Queue Family supporting Graphics and Presentation */
    uint32_t qf_count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(phys_device, &qf_count, NULL);
    VkQueueFamilyProperties *qf_props = calloc(qf_count, sizeof(*qf_props));
    if (!qf_props) {
        say("triangle: out of memory allocating queue family properties");
        for (;;) sleep(1);
    }
    vkGetPhysicalDeviceQueueFamilyProperties(phys_device, &qf_count, qf_props);

    uint32_t graphics_queue_family = UINT32_MAX;
    for (uint32_t i = 0; i < qf_count; i++) {
        VkBool32 present_support = VK_FALSE;
        vkGetPhysicalDeviceSurfaceSupportKHR(phys_device, i, surface, &present_support);
        if ((qf_props[i].queueFlags & VK_QUEUE_GRAPHICS_BIT) && present_support) {
            graphics_queue_family = i;
            break;
        }
    }
    free(qf_props);

    if (graphics_queue_family == UINT32_MAX) {
        say("triangle: [FATAL] No queue family found supporting both graphics and present.");
        for (;;) sleep(1);
    }
    say("triangle: selected queue family %u for graphics & presentation", graphics_queue_family);

    /* 5. Logical Device & Queue */
    const float queue_priority = 1.0f;
    const char *dev_extensions[] = {
        "VK_KHR_swapchain"
    };
    uint32_t dev_ext_count = sizeof(dev_extensions) / sizeof(dev_extensions[0]);

    VkDeviceQueueCreateInfo queue_ci = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = graphics_queue_family,
        .queueCount = 1,
        .pQueuePriorities = &queue_priority,
    };

    VkDeviceCreateInfo device_ci = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queue_ci,
        .enabledExtensionCount = dev_ext_count,
        .ppEnabledExtensionNames = dev_extensions,
    };

    VkDevice device = VK_NULL_HANDLE;
    must(vkCreateDevice(phys_device, &device_ci, NULL, &device), "vkCreateDevice");

    VkQueue queue = VK_NULL_HANDLE;
    vkGetDeviceQueue(device, graphics_queue_family, 0, &queue);

    /* 6. Surface Capabilities, Formats, Extent */
    VkSurfaceCapabilitiesKHR caps;
    must(vkGetPhysicalDeviceSurfaceCapabilitiesKHR(phys_device, surface, &caps),
         "vkGetPhysicalDeviceSurfaceCapabilitiesKHR");

    uint32_t fmt_count = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(phys_device, surface, &fmt_count, NULL);
    if (fmt_count == 0) {
        say("triangle: [FATAL] No surface formats reported by WSI");
        for (;;) sleep(1);
    }
    VkSurfaceFormatKHR *formats = calloc(fmt_count, sizeof(*formats));
    vkGetPhysicalDeviceSurfaceFormatsKHR(phys_device, surface, &fmt_count, formats);
    const VkSurfaceFormatKHR chosen_fmt = formats[0];
    free(formats);

    VkExtent2D extent = caps.currentExtent;
    if (extent.width == UINT32_MAX || extent.width == 0) {
        extent.width = 1920;
        extent.height = 1080;
    }
    say("triangle: surface extent %ux%u, format %d, colorSpace %d",
        extent.width, extent.height, (int)chosen_fmt.format, (int)chosen_fmt.colorSpace);

    uint32_t desired_images = caps.minImageCount + 1;
    if (desired_images < 3) desired_images = 3; /* Request triple buffering */
    if (caps.maxImageCount > 0 && desired_images > caps.maxImageCount) {
        desired_images = caps.maxImageCount;
    }
    say("triangle: requesting swapchain image count: %u (min: %u, max: %u)",
        desired_images, caps.minImageCount, caps.maxImageCount);

    /* 7. Swapchain Creation */
    VkSwapchainCreateInfoKHR swapchain_ci = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface = surface,
        .minImageCount = desired_images,
        .imageFormat = chosen_fmt.format,
        .imageColorSpace = chosen_fmt.colorSpace,
        .imageExtent = extent,
        .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
        .preTransform = caps.currentTransform,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
        .presentMode = VK_PRESENT_MODE_FIFO_KHR, /* VSync FIFO presentation */
        .clipped = VK_TRUE,
    };

    VkSwapchainKHR swapchain = VK_NULL_HANDLE;
    must(vkCreateSwapchainKHR(device, &swapchain_ci, NULL, &swapchain), "vkCreateSwapchainKHR");

    uint32_t swapchain_img_count = 0;
    vkGetSwapchainImagesKHR(device, swapchain, &swapchain_img_count, NULL);
    VkImage *swapchain_images = calloc(swapchain_img_count, sizeof(*swapchain_images));
    vkGetSwapchainImagesKHR(device, swapchain, &swapchain_img_count, swapchain_images);
    say("triangle: swapchain created successfully with %u images", swapchain_img_count);

    /* 8. Render Pass */
    VkAttachmentDescription color_attachment = {
        .format = chosen_fmt.format,
        .samples = VK_SAMPLE_COUNT_1_BIT,
        .loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR,
        .storeOp = VK_ATTACHMENT_STORE_OP_STORE,
        .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
        .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
        .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
        .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
    };

    VkAttachmentReference color_ref = {
        .attachment = 0,
        .layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
    };

    VkSubpassDescription subpass = {
        .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
        .colorAttachmentCount = 1,
        .pColorAttachments = &color_ref,
    };

    VkRenderPassCreateInfo render_pass_ci = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = 1,
        .pAttachments = &color_attachment,
        .subpassCount = 1,
        .pSubpasses = &subpass,
    };

    VkRenderPass render_pass = VK_NULL_HANDLE;
    must(vkCreateRenderPass(device, &render_pass_ci, NULL, &render_pass), "vkCreateRenderPass");

    /* 9. Image Views and Framebuffers */
    VkImageView *image_views = calloc(swapchain_img_count, sizeof(*image_views));
    VkFramebuffer *framebuffers = calloc(swapchain_img_count, sizeof(*framebuffers));
    for (uint32_t i = 0; i < swapchain_img_count; i++) {
        VkImageViewCreateInfo iv_ci = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .image = swapchain_images[i],
            .viewType = VK_IMAGE_VIEW_TYPE_2D,
            .format = chosen_fmt.format,
            .subresourceRange = {
                .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
                .baseMipLevel = 0,
                .levelCount = 1,
                .baseArrayLayer = 0,
                .layerCount = 1,
            },
        };
        must(vkCreateImageView(device, &iv_ci, NULL, &image_views[i]), "vkCreateImageView");

        VkFramebufferCreateInfo fb_ci = {
            .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
            .renderPass = render_pass,
            .attachmentCount = 1,
            .pAttachments = &image_views[i],
            .width = extent.width,
            .height = extent.height,
            .layers = 1,
        };
        must(vkCreateFramebuffer(device, &fb_ci, NULL, &framebuffers[i]), "vkCreateFramebuffer");
    }

    /* 10. Shader Modules & Pipeline */
    VkShaderModuleCreateInfo vert_ci = {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = sizeof(triangle_vert_spv),
        .pCode = triangle_vert_spv,
    };
    VkShaderModuleCreateInfo frag_ci = {
        .sType = VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize = sizeof(triangle_frag_spv),
        .pCode = triangle_frag_spv,
    };
    VkShaderModule vert_module = VK_NULL_HANDLE;
    VkShaderModule frag_module = VK_NULL_HANDLE;
    must(vkCreateShaderModule(device, &vert_ci, NULL, &vert_module), "vkCreateShaderModule(vert)");
    must(vkCreateShaderModule(device, &frag_ci, NULL, &frag_module), "vkCreateShaderModule(frag)");

    VkPipelineShaderStageCreateInfo shader_stages[2] = {
        {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .stage = VK_SHADER_STAGE_VERTEX_BIT,
            .module = vert_module,
            .pName = "main",
        },
        {
            .sType = VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
            .stage = VK_SHADER_STAGE_FRAGMENT_BIT,
            .module = frag_module,
            .pName = "main",
        }
    };

    VkPipelineVertexInputStateCreateInfo vertex_input_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO,
    };

    VkPipelineInputAssemblyStateCreateInfo input_assembly_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,
        .topology = VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST,
    };

    VkViewport viewport = {
        .x = 0.0f,
        .y = 0.0f,
        .width = (float)extent.width,
        .height = (float)extent.height,
        .minDepth = 0.0f,
        .maxDepth = 1.0f,
    };

    VkRect2D scissor = {
        .offset = { 0, 0 },
        .extent = extent,
    };

    VkPipelineViewportStateCreateInfo viewport_state_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_VIEWPORT_STATE_CREATE_INFO,
        .viewportCount = 1,
        .pViewports = &viewport,
        .scissorCount = 1,
        .pScissors = &scissor,
    };

    VkPipelineRasterizationStateCreateInfo rasterization_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,
        .polygonMode = VK_POLYGON_MODE_FILL,
        .cullMode = VK_CULL_MODE_NONE,
        .frontFace = VK_FRONT_FACE_COUNTER_CLOCKWISE,
        .lineWidth = 1.0f,
    };

    VkPipelineMultisampleStateCreateInfo multisample_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_MULTISAMPLE_STATE_CREATE_INFO,
        .rasterizationSamples = VK_SAMPLE_COUNT_1_BIT,
    };

    VkPipelineColorBlendAttachmentState blend_attachment = {
        .colorWriteMask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                          VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT,
        .blendEnable = VK_FALSE,
    };

    VkPipelineColorBlendStateCreateInfo blend_state_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_COLOR_BLEND_STATE_CREATE_INFO,
        .attachmentCount = 1,
        .pAttachments = &blend_attachment,
    };

    VkPipelineLayoutCreateInfo layout_ci = {
        .sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
    };
    VkPipelineLayout pipeline_layout = VK_NULL_HANDLE;
    must(vkCreatePipelineLayout(device, &layout_ci, NULL, &pipeline_layout), "vkCreatePipelineLayout");

    VkGraphicsPipelineCreateInfo pipeline_ci = {
        .sType = VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,
        .stageCount = 2,
        .pStages = shader_stages,
        .pVertexInputState = &vertex_input_ci,
        .pInputAssemblyState = &input_assembly_ci,
        .pViewportState = &viewport_state_ci,
        .pRasterizationState = &rasterization_ci,
        .pMultisampleState = &multisample_ci,
        .pColorBlendState = &blend_state_ci,
        .layout = pipeline_layout,
        .renderPass = render_pass,
        .subpass = 0,
    };

    VkPipeline graphics_pipeline = VK_NULL_HANDLE;
    must(vkCreateGraphicsPipelines(device, VK_NULL_HANDLE, 1, &pipeline_ci, NULL, &graphics_pipeline),
         "vkCreateGraphicsPipelines");

    /* 11. Command Pool & Command Buffers */
    VkCommandPoolCreateInfo pool_ci = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
        .queueFamilyIndex = graphics_queue_family,
    };
    VkCommandPool cmd_pool = VK_NULL_HANDLE;
    must(vkCreateCommandPool(device, &pool_ci, NULL, &cmd_pool), "vkCreateCommandPool");

    VkCommandBuffer *cmd_buffers = calloc(swapchain_img_count, sizeof(*cmd_buffers));
    VkCommandBufferAllocateInfo cmd_alloc_ci = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool = cmd_pool,
        .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY,
        .commandBufferCount = swapchain_img_count,
    };
    must(vkAllocateCommandBuffers(device, &cmd_alloc_ci, cmd_buffers), "vkAllocateCommandBuffers");

    /* Pre-record command buffer for each swapchain image */
    for (uint32_t i = 0; i < swapchain_img_count; i++) {
        VkCommandBufferBeginInfo begin_ci = {
            .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
            .flags = VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT,
        };
        vkBeginCommandBuffer(cmd_buffers[i], &begin_ci);

        /* Deep blue background: (0.05, 0.05, 0.12, 1.0) */
        VkClearValue clear_color = {
            .color = { .float32 = { 0.05f, 0.05f, 0.12f, 1.0f } }
        };

        VkRenderPassBeginInfo rp_begin = {
            .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
            .renderPass = render_pass,
            .framebuffer = framebuffers[i],
            .renderArea = { .offset = { 0, 0 }, .extent = extent },
            .clearValueCount = 1,
            .pClearValues = &clear_color,
        };

        vkCmdBeginRenderPass(cmd_buffers[i], &rp_begin, VK_SUBPASS_CONTENTS_INLINE);
        vkCmdBindPipeline(cmd_buffers[i], VK_PIPELINE_BIND_POINT_GRAPHICS, graphics_pipeline);
        vkCmdDraw(cmd_buffers[i], 3, 1, 0, 0);
        vkCmdEndRenderPass(cmd_buffers[i]);
        vkEndCommandBuffer(cmd_buffers[i]);
    }

    /* 12. Semaphores for Synchronization */
    VkSemaphoreCreateInfo sem_ci = { .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO };
    VkSemaphore sem_acquired = VK_NULL_HANDLE;
    VkSemaphore sem_rendered = VK_NULL_HANDLE;
    must(vkCreateSemaphore(device, &sem_ci, NULL, &sem_acquired), "vkCreateSemaphore(acquired)");
    must(vkCreateSemaphore(device, &sem_ci, NULL, &sem_rendered), "vkCreateSemaphore(rendered)");

    /* 13. Render & Present Loop — 1024 frames */
    say("----------------------------------------------------------------");
    say("triangle: beginning 1024-frame smoke test execution...");
    say("----------------------------------------------------------------");

    uint64_t submitted_frames = 0;
    uint64_t presented_frames = 0;
    uint64_t acquire_errors   = 0;
    uint64_t submit_errors    = 0;
    uint64_t present_errors   = 0;

    double t_start = get_time_sec();

    for (uint64_t frame = 0; frame < TARGET_FRAMES; frame++) {
        uint32_t image_index = 0;
        VkResult r = vkAcquireNextImageKHR(device, swapchain, UINT64_MAX, sem_acquired, VK_NULL_HANDLE, &image_index);
        if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) {
            say("triangle: [ERROR] vkAcquireNextImageKHR -> %d at frame %llu", (int)r, (unsigned long long)frame);
            acquire_errors++;
            break;
        }

        VkPipelineStageFlags wait_stages = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
        VkSubmitInfo submit_info = {
            .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
            .waitSemaphoreCount = 1,
            .pWaitSemaphores = &sem_acquired,
            .pWaitDstStageMask = &wait_stages,
            .commandBufferCount = 1,
            .pCommandBuffers = &cmd_buffers[image_index],
            .signalSemaphoreCount = 1,
            .pSignalSemaphores = &sem_rendered,
        };

        r = vkQueueSubmit(queue, 1, &submit_info, VK_NULL_HANDLE);
        if (r != VK_SUCCESS) {
            say("triangle: [ERROR] vkQueueSubmit -> %d at frame %llu", (int)r, (unsigned long long)frame);
            submit_errors++;
            break;
        }
        submitted_frames++;

        VkPresentInfoKHR present_info = {
            .sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR,
            .waitSemaphoreCount = 1,
            .pWaitSemaphores = &sem_rendered,
            .swapchainCount = 1,
            .pSwapchains = &swapchain,
            .pImageIndices = &image_index,
        };

        r = vkQueuePresentKHR(queue, &present_info);
        if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) {
            say("triangle: [ERROR] vkQueuePresentKHR -> %d at frame %llu", (int)r, (unsigned long long)frame);
            present_errors++;
            break;
        }
        presented_frames++;

        /* Wait idle per frame for deterministic synchronization on WSI flip */
        vkQueueWaitIdle(queue);

        /* Progress reporting: powers of two and multiples of 100 */
        if (frame == 0 || ((frame + 1) & frame) == 0 || ((frame + 1) % 100) == 0 || (frame + 1) == TARGET_FRAMES) {
            double now = get_time_sec();
            double elapsed = now - t_start;
            double cur_fps = elapsed > 0.001 ? (double)presented_frames / elapsed : 0.0;
            say("triangle: frame %4llu / %4lu presented (elapsed: %6.2fs, avg FPS: %5.1f)",
                (unsigned long long)(frame + 1), (unsigned long)TARGET_FRAMES, elapsed, cur_fps);
        }
    }

    double t_end = get_time_sec();
    double total_time = t_end - t_start;
    double avg_fps = total_time > 0.001 ? (double)presented_frames / total_time : 0.0;

    say("================================================================");
    say("  Smoke Test Execution Summary:                                 ");
    say("================================================================");
    say("  Target frames:       %lu", TARGET_FRAMES);
    say("  Submitted frames:    %llu", (unsigned long long)submitted_frames);
    say("  Presented frames:    %llu", (unsigned long long)presented_frames);
    say("  Acquire errors:      %llu", (unsigned long long)acquire_errors);
    say("  Submit errors:       %llu", (unsigned long long)submit_errors);
    say("  Present errors:      %llu", (unsigned long long)present_errors);
    say("  Total elapsed time:  %.3f seconds", total_time);
    say("  Average FPS:         %.2f frames/sec", avg_fps);
    if (presented_frames == TARGET_FRAMES && acquire_errors == 0 && submit_errors == 0 && present_errors == 0) {
        say("  Result:              >>> SUCCESS: 1024 FRAMES PRESENTED <<<");
    } else {
        say("  Result:              >>> INCOMPLETE OR FAILED <<<");
    }
    say("================================================================");
    say("triangle: smoke test completed; idling display to preserve TV frame.");
    say("triangle: close application via the PlayStation button menu.");

    /* Do NOT return from main() to prevent OS abort CE-34878-0 */
    for (;;) {
        sleep(1);
    }

    return 0;
}
