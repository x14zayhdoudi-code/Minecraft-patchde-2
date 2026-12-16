cmake_minimum_required(VERSION 3.22.1)
project(artx_ray)

add_library(artx_ray SHARED vulkan_capabilities.cpp)

find_library(android_log log)

target_include_directories(artx_ray PRIVATE ${CMAKE_SYSROOT}/usr/include)
target_link_libraries(artx_ray vulkan android ${android_log})
