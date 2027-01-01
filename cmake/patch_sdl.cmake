# Our changes to SDL 3.4.20's Vulkan renderer, made at configure time (CMakeLists.txt includes this): full screen on a Radeon
# (issue 30). An SDL whose text differs stops the configure: look at each change again then. Always from SDL's own text, kept
# beside it: a build folder from before a change here gets it too.
set(file "${sdl3_SOURCE_DIR}/src/gpu/vulkan/SDL_gpu_vulkan.c")
if(NOT EXISTS "${file}.orig")
    file(COPY_FILE "${file}" "${file}.orig")
endif()
file(READ "${file}.orig" text)
function(change from to)
    string(FIND "${text}" "${from}" first)
    string(FIND "${text}" "${from}" last REVERSE)
    if(first EQUAL -1 OR NOT first EQUAL last)
        message(FATAL_ERROR "patch_sdl.cmake: not once in ${file}:\n${from}")
    endif()
    string(REPLACE "${from}" "${to}" text "${text}")
    set(text "${text}" PARENT_SCOPE)
endfunction()

# 1. A failed acquire made a new swapchain and tried again in the same call, for as long as the driver refused: the window
#    froze, and the whole game with it if the call held the renderer's lock (window.c), with nothing in the log. And if the
#    new swapchain failed too, the next frame acquired from none: a crash in the driver. Now this frame is skipped and the
#    next call makes the swapchain, as for a lost surface.
change([==[
        // If acquisition is invalid, let's try to recreate
        Uint32 recreateSwapchainResult = VULKAN_INTERNAL_RecreateSwapchain(renderer, windowData);
        if (!recreateSwapchainResult) {
            return false;
        } else if (recreateSwapchainResult == VULKAN_INTERNAL_TRY_AGAIN) {
            // Edge case, texture is filled in with NULL but not an error
            return true;
        }
]==] [==[
        // abyssport: the next call makes the new swapchain, not a loop here
        static int told;
        if (told < 10) {
            told += 1;
            SDL_Log("swapchain: acquire %s", acquireResult == VK_TIMEOUT ? "VK_TIMEOUT" : VkErrorMessages(acquireResult));
        }
        windowData->needsSwapchainRecreate = true;
        return true;
]==])
#    And a driver that never answers, waited for without end: the same freeze. After a second it counts as a refusal.
change([==[
            SDL_MAX_UINT64,
            windowData->imageAvailableSemaphore[windowData->frameCounter],
]==] [==[
            1000000000, // abyssport: nanoseconds
            windowData->imageAvailableSemaphore[windowData->frameCounter],
]==])

# 2. AMD's driver may take the screen for itself when a window covers it: VK_EXT_full_screen_exclusive tells it not to.
#    RECOMP_FULLSCREEN_EXCLUSIVE=0 tells every driver, =1 none.
change([==[
    Uint8 EXT_texture_compression_astc_hdr;
} VulkanExtensions;
]==] [==[
    Uint8 EXT_texture_compression_astc_hdr;
    // abyssport: needs VK_KHR_get_surface_capabilities2
    Uint8 EXT_full_screen_exclusive;
} VulkanExtensions;

// abyssport: vulkan_win32.h's, which would bring windows.h in
typedef struct FullScreenExclusiveInfo
{
    VkStructureType sType;
    void *pNext;
    int fullScreenExclusive;
} FullScreenExclusiveInfo;
static bool surfaceCapabilities2;
]==])
change("    // Only needed for MoltenVK!\n" "    // abyssport: only needed for EXT_full_screen_exclusive
    surfaceCapabilities2 = SupportsInstanceExtension(
        VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME,
        availableExtensions,
        extensionCount);

    // Only needed for MoltenVK!\n")
change("instanceExtensionCount + 4 + extraInstanceExtensionCount" "instanceExtensionCount + 5 + extraInstanceExtensionCount")
change([==[
    if (renderer->supportsPortabilityEnumeration) {
        *nextInstanceExtensionNamePtr++]==] [==[
    if (surfaceCapabilities2) {
        *nextInstanceExtensionNamePtr++ = VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME;
        instanceExtensionCount++;
    }

    if (renderer->supportsPortabilityEnumeration) {
        *nextInstanceExtensionNamePtr++]==])
change("    return (supports->KHR_swapchain &&\n" "    supports->EXT_full_screen_exclusive &= surfaceCapabilities2;
    return (supports->KHR_swapchain &&\n")
change([==[
    vulkanResult = renderer->vkCreateSwapchainKHR(
]==] [==[
    FullScreenExclusiveInfo exclusive = { VK_STRUCTURE_TYPE_SURFACE_FULL_SCREEN_EXCLUSIVE_INFO_EXT, NULL, 2 }; // abyssport: VK_FULL_SCREEN_EXCLUSIVE_DISALLOWED_EXT
    const char *exclusiveChoice = SDL_getenv("RECOMP_FULLSCREEN_EXCLUSIVE");
    if (renderer->supports.EXT_full_screen_exclusive &&
        (exclusiveChoice && *exclusiveChoice ? *exclusiveChoice == '0' : renderer->physicalDeviceProperties.properties.vendorID == 0x1002)) {
        static bool told;
        if (!told) {
            told = true;
            SDL_Log("swapchain: exclusive full screen refused");
        }
        swapchainCreateInfo.pNext = &exclusive;
    }
    vulkanResult = renderer->vkCreateSwapchainKHR(
]==])
change("else CHECK(EXT_texture_compression_astc_hdr)\n" "else CHECK(EXT_texture_compression_astc_hdr) else CHECK(EXT_full_screen_exclusive)\n")
change([==[
        supports->EXT_texture_compression_astc_hdr);
]==] [==[
        supports->EXT_texture_compression_astc_hdr +
        supports->EXT_full_screen_exclusive);
]==])
change([==[
    CHECK(EXT_texture_compression_astc_hdr)
#undef CHECK
]==] [==[
    CHECK(EXT_texture_compression_astc_hdr)
    CHECK(EXT_full_screen_exclusive)
#undef CHECK
]==])

file(READ "${file}" before)
if(NOT "${before}" STREQUAL "${text}")
    file(WRITE "${file}" "${text}")
endif()
