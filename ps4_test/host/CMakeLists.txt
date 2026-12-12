cmake_minimum_required(VERSION 3.20)

project(PS4PlatformServicesHostTests LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

add_executable(ps4_platform_services_host_test
    platform_services_test.cpp
    "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/N64ModernRuntime/ultramodern/src/platform/ps4/input_mapping.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/N64ModernRuntime/ultramodern/src/platform/ps4/filesystem.cpp")
target_include_directories(ps4_platform_services_host_test PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/N64ModernRuntime/ultramodern/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/N64ModernRuntime/ultramodern/src/platform/ps4"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/N64ModernRuntime/thirdparty"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/N64ModernRuntime/thirdparty/concurrentqueue"
    "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/N64ModernRuntime/thirdparty/sse2neon")
add_test(NAME ps4_platform_services_host_test COMMAND ps4_platform_services_host_test)
