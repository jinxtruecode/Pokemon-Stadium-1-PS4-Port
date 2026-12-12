# ==============================================================================
# Pokémon Stadium Recomp — Phase 6.B, Gates B1 + B2 (RT64 device + pipelines)
# ==============================================================================
#
# Build (from the repo root):
#
#   cmake -S ps4_test/rt64_gate_b -B /tmp/rt64-gate-b-build -G Ninja \
#     -DCMAKE_TOOLCHAIN_FILE=$PWD/ps4_test/ps4-rt64-toolchain.cmake \
#     -DRT64_LIBRARY=/tmp/rt64-ps4-build/rt64.a \
#     -DCMAKE_BUILD_TYPE=Release
#   ninja -C /tmp/rt64-gate-b-build -j6
#
# Requires the Gate A1 artifact (librt64.a, SHA-256 3bc5e8ed…) and the
# orbis-sdk-v1 bundle. Nothing is packaged here and nothing runs on the host: the
# console run and the PKG belong to the CTO's session.
# ==============================================================================
cmake_minimum_required(VERSION 3.16)

project(rt64_gate_b LANGUAGES C CXX)

if(NOT PS4)
  message(FATAL_ERROR
    "Configure with -DCMAKE_TOOLCHAIN_FILE=<repo>/ps4_test/ps4-rt64-toolchain.cmake. "
    "This project targets PS4 (Orbis).")
endif()

# ------------------------------------------------------------------ bundle layout
get_filename_component(ORBIS_SDK_BUNDLE "${OO_PS4_TOOLCHAIN}" DIRECTORY)

if(NOT DEFINED ORBIS_KIT_DIR)
  if(DEFINED ENV{ORBIS_KIT_DIR})
    set(ORBIS_KIT_DIR "$ENV{ORBIS_KIT_DIR}")
  else()
    set(ORBIS_KIT_DIR "${ORBIS_SDK_BUNDLE}/orbis-compat")
  endif()
endif()
if(NOT EXISTS "${ORBIS_KIT_DIR}/cmake/orbis-compat.cmake")
  message(FATAL_ERROR "ORBIS_KIT_DIR=${ORBIS_KIT_DIR} holds no cmake/orbis-compat.cmake. Point it at <bundle>/orbis-compat.")
endif()

if(NOT DEFINED ORBIS_MESA_SRC)
  if(DEFINED ENV{ORBIS_MESA_SRC})
    set(ORBIS_MESA_SRC "$ENV{ORBIS_MESA_SRC}")
  else()
    set(ORBIS_MESA_SRC "${ORBIS_SDK_BUNDLE}/mesa")
  endif()
endif()

if(NOT DEFINED ORBIS_MESA_BUILD)
  if(DEFINED ENV{ORBIS_MESA_BUILD})
    set(ORBIS_MESA_BUILD "$ENV{ORBIS_MESA_BUILD}")
  else()
    set(ORBIS_MESA_BUILD "${ORBIS_MESA_SRC}/build-orbis")
  endif()
endif()

# RADV / Mesa roots. ORBIS_MESA_BUILD is where libvulkan_radeon.a and the zlib
# meson subproject's libz.a live.
set(ORBIS_MESA_SRC "${ORBIS_MESA_SRC}" CACHE PATH "Mesa bundle root (headers RADV was built against)")
set(ORBIS_MESA_BUILD "${ORBIS_MESA_BUILD}" CACHE PATH "Mesa cross build directory (libvulkan_radeon.a)")

# ------------------------------------------------------------------ Gate A1 input
if(NOT DEFINED RT64_LIBRARY)
  set(RT64_LIBRARY "/tmp/rt64-ps4-build/rt64.a")
endif()
if(NOT EXISTS "${RT64_LIBRARY}")
  message(FATAL_ERROR
    "librt64.a not found at '${RT64_LIBRARY}'. Build it first (Gate A1):\n"
    "  cmake -S lib/rt64 -B /tmp/rt64-ps4-build -G Ninja \\\n"
    "    -DCMAKE_TOOLCHAIN_FILE=<repo>/ps4_test/ps4-rt64-toolchain.cmake \\\n"
    "    -DRT64_STATIC=ON -DRT64_ORBIS_WINDOW_VULKAN=ON -DCMAKE_BUILD_TYPE=Release\n"
    "or pass -DRT64_LIBRARY=<path>.")
endif()

if(NOT DEFINED RT64_SOURCE_DIR)
  set(RT64_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../lib/rt64")
endif()
get_filename_component(RT64_SOURCE_DIR "${RT64_SOURCE_DIR}" ABSOLUTE)

# ------------------------------------------------------------------ orbis-compat
include("${ORBIS_KIT_DIR}/cmake/orbis-compat.cmake")
orbis_compat_locate()

# ------------------------------------------------------------------ RADV (ICD)
# Same reasoning as ps4_test/rt64_gate_a2/CMakeLists.txt: the bundle's ps4-vkloader
# CANNOT be linked next to librt64.a (vkloader.c defines vkCreateInstance /
# vkGetInstanceProcAddr / vkEnumerateInstance* as functions, volk defines the same
# names as pointers). RT64 uses volk with the ICD hook, so the probe links RADV's
# archive directly with the interface ps4-vkloader carries.
set(RADV_ARCHIVE "${ORBIS_MESA_BUILD}/src/amd/vulkan/libvulkan_radeon.a")
if(NOT EXISTS "${RADV_ARCHIVE}")
  message(FATAL_ERROR
    "no RADV archive at ${RADV_ARCHIVE}. Pass -DORBIS_MESA_BUILD=<bundle>/mesa/build-orbis.")
endif()

file(GLOB ORBIS_ZLIB_ARCHIVE "${ORBIS_MESA_BUILD}/subprojects/zlib-*/libz.a")
if(NOT ORBIS_ZLIB_ARCHIVE)
  message(FATAL_ERROR
    "no libz.a under ${ORBIS_MESA_BUILD}/subprojects/zlib-*/ — RADV imports deflate/inflate/crc32.")
endif()

# ------------------------------------------------------------------ target
add_executable(rt64_gate_b
  main.cpp
  # Generated from shaders/store.comp.hlsl with RT64's vendored DXC and its
  # file_to_c (see the header of that .hlsl for the exact commands).
  shaders/store_comp_spv.c
  # Documented, deliberately-leaking stub for __cxa_thread_atexit_impl, which
  # OpenOrbis's musl does not provide and libc++ requires. Fine for a probe;
  # a shipping title needs the real implementation.
  "${ORBIS_KIT_DIR}/optional/orbis_thread_atexit_stub.c")

target_include_directories(rt64_gate_b PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}"
  # RT64's own headers FIRST: main.cpp includes vulkan/rt64_vulkan.h, which brings
  # volk and requires VK_NO_PROTOTYPES to win over any other vulkan.h on the line.
  "${RT64_SOURCE_DIR}/src"
  "${RT64_SOURCE_DIR}/src/contrib"
  "${RT64_SOURCE_DIR}/src/contrib/Vulkan-Headers/include"
  "${RT64_SOURCE_DIR}/src/contrib/VulkanMemoryAllocator/include")

target_compile_definitions(rt64_gate_b PRIVATE
  HLSL_CPU
  FFX_GCC)

# RADV first (--whole-archive), then RT64's archive, then the SDK-side pieces.
target_link_libraries(rt64_gate_b PRIVATE
  -Wl,--whole-archive "${RADV_ARCHIVE}" -Wl,--no-whole-archive
  "${ORBIS_ZLIB_ARCHIVE}"
  -lSceGnmDriver
  -lSceVideoOut
  "${RT64_LIBRARY}")

# Verify the orbis-compat headers are really reaching the compiler.
orbis_compat_verify()

# Signed SELF (eboot.bin). Relative -in on purpose: an absolute path leaks into
# DT_SCE_FILENAME and the console refuses the image (Phase 5.3E lesson).
add_custom_command(TARGET rt64_gate_b POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E env "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
          "${OO_PS4_TOOLCHAIN}/bin/linux/create-fself"
          -in=$<TARGET_FILE_NAME:rt64_gate_b>
          -out=$<TARGET_FILE_DIR:rt64_gate_b>/rt64_gate_b.oelf
          --eboot $<TARGET_FILE_DIR:rt64_gate_b>/eboot.bin
          --paid 0x3800000000000011
  WORKING_DIRECTORY $<TARGET_FILE_DIR:rt64_gate_b>
  COMMENT "create-fself: rt64_gate_b -> eboot.bin (relative DT_SCE_FILENAME)"
)
