cmake_minimum_required(VERSION 3.31.5)
project(spiderwii_core LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(ANDROID_ABI STREQUAL "arm64-v8a")
    add_compile_options(-march=armv8-a+crypto+simd)
endif()

add_compile_definitions(
    VK_USE_PLATFORM_ANDROID_KHR
    VULKAN_HPP_NO_EXCEPTIONS
)

set(EMU_SOURCES
    jni/jni_bridge.cpp
    core/EmulatorCore.cpp
    cpu/BroadwayDecoder.cpp
    cpu/Arm64Jit.cpp
    memory/MemoryManager.cpp
    gpu/GxFifo.cpp
    gpu/VulkanRenderer.cpp
    audio/DspHle.cpp
    disc/WiiIsoReader.cpp
)

add_library(spiderwii_core SHARED ${EMU_SOURCES})

target_include_directories(spiderwii_core PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/cpu
    ${CMAKE_CURRENT_SOURCE_DIR}/memory
    ${CMAKE_CURRENT_SOURCE_DIR}/gpu
    ${CMAKE_CURRENT_SOURCE_DIR}/audio
    ${CMAKE_CURRENT_SOURCE_DIR}/disc
)

find_library(log-lib log)
find_library(android-lib android)
find_library(vulkan-lib vulkan)
find_library(aaudio-lib aaudio)

target_link_libraries(spiderwii_core PRIVATE
    ${log-lib}
    ${android-lib}
    ${vulkan-lib}
    ${aaudio-lib}
)
