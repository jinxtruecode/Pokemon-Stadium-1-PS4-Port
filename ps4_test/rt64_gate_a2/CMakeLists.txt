# ==============================================================================
# Pokémon Stadium Recomp — Phase 6.A, Gate A2 probe (RT64 static lib on PS4)
# ==============================================================================
#
# Build (from the repo root):
#
#   cmake -S ps4_test/rt64_gate_a2 -B /tmp/rt64-gate-a2 -G Ninja \
#     -DCMAKE_TOOLCHAIN_FILE=$PWD/ps4_test/ps4-rt64-toolchain.cmake \
#     -DRT64_LIBRARY=/tmp/rt64-ps4-build/rt64.a \
#     -DCMAKE_BUILD_TYPE=Release
#   ninja -C /tmp/rt64-gate-a2
#
# Requires the Gate A1 artifact (librt64.a built with RT64_ORBIS_WINDOW_VULKAN=ON)
# and the orbis-sdk-v1 bundle. Nothing is packaged and nothing runs on the host:
# the console run is a separate step (ps4_test/package.sh adds sce_module).
# ==============================================================================
cmake_minimum_required(VERSION 3.16)

project(rt64_gate_a2 LANGUAGES C CXX)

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
# meson subproject's libz.a live; ORBIS_MESA_SRC is only kept for parity with the
# bundle toolchain's variables.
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
# The bundle's ps4-vkloader target CANNOT be linked into the same program as
# librt64.a: vkloader.c defines the non-generated global entry points
# (vkCreateInstance, vkGetInstanceProcAddr, vkEnumerateInstance*) and volk — which
# librt64.a implements — defines the same names as function pointers. ld.lld
# rejects the duplicate symbols. RT64 uses volk with the ICD hook
# (RT64::SetVulkanLoaderHook), so the loader shim is redundant here; the probe
# links RADV's archive directly, with the same interface ps4-vkloader carries
# (--whole-archive RADV, zlib for its shader disk cache, SceGnmDriver + SceVideoOut
# for the WSI arm).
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
add_executable(rt64_gate_a2
  main.cpp
  # Documented, deliberately-leaking stub for __cxa_thread_atexit_impl, which
  # OpenOrbis's musl does not provide and libc++ requires. It lives in the
  # bundle's optional/ precisely because it is only acceptable for a probe/test
  # binary (thread_local destructors never run). A shipping title needs the real
  # implementation; see orbis-compat/optional/orbis_thread_atexit_stub.c.
  "${ORBIS_KIT_DIR}/optional/orbis_thread_atexit_stub.c")

target_include_directories(rt64_gate_a2 PRIVATE
  # RT64's own headers FIRST: main.cpp includes vulkan/rt64_vulkan.h, which brings
  # volk and requires VK_NO_PROTOTYPES to win over any other vulkan.h on the line.
  "${RT64_SOURCE_DIR}/src"
  "${RT64_SOURCE_DIR}/src/contrib"
  "${RT64_SOURCE_DIR}/src/contrib/Vulkan-Headers/include"
  "${RT64_SOURCE_DIR}/src/contrib/VulkanMemoryAllocator/include")

target_compile_definitions(rt64_gate_a2 PRIVATE
  HLSL_CPU
  FFX_GCC)

# RADV first (--whole-archive: a driver linked into a title must have all of
# itself), then RT64's archive, then its SDK-side dependencies.
target_link_libraries(rt64_gate_a2 PRIVATE
  -Wl,--whole-archive "${RADV_ARCHIVE}" -Wl,--no-whole-archive
  "${ORBIS_ZLIB_ARCHIVE}"
  -lSceGnmDriver
  -lSceVideoOut
  "${RT64_LIBRARY}")

# Verify the orbis-compat headers are really reaching the compiler (the toolchain
# puts them ahead of the SDK; behind it the corrections compile and do nothing).
orbis_compat_verify()

# Signed SELF (eboot.bin). Relative -in on purpose: an absolute path leaks into
# DT_SCE_FILENAME and the console refuses the image (Phase 5.3E lesson).
add_custom_command(TARGET rt64_gate_a2 POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E env "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
          "${OO_PS4_TOOLCHAIN}/bin/linux/create-fself"
          -in=$<TARGET_FILE_NAME:rt64_gate_a2>
          -out=$<TARGET_FILE_DIR:rt64_gate_a2>/rt64_gate_a2.oelf
          --eboot $<TARGET_FILE_DIR:rt64_gate_a2>/eboot.bin
          --paid 0x3800000000000011
  WORKING_DIRECTORY $<TARGET_FILE_DIR:rt64_gate_a2>
  COMMENT "create-fself: rt64_gate_a2 -> eboot.bin (relative DT_SCE_FILENAME)"
)
