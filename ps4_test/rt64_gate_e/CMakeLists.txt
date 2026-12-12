# ==============================================================================
# Pokémon Stadium Recomp — Phase 6.E, Gates E1 + E2 (real RT64 Application)
# ==============================================================================
#
# Build (from the repo root):
#
#   cmake -S ps4_test/rt64_gate_e -B /tmp/rt64-gate-e-build -G Ninja \
#     -DCMAKE_TOOLCHAIN_FILE=$PWD/ps4_test/ps4-rt64-toolchain.cmake \
#     -DRT64_LIBRARY=/tmp/rt64-ps4-build/rt64.a \
#     -DCMAKE_BUILD_TYPE=Release
#   ninja -C /tmp/rt64-gate-e-build -j6
#
# Requires the Gate A1 artifact (librt64.a built with RT64_ORBIS_WINDOW_VULKAN=ON)
# and the orbis-sdk-v1 bundle. Nothing is packaged here and nothing runs on the
# host: the console run and the PKG belong to the CTO's session.
# ==============================================================================
cmake_minimum_required(VERSION 3.16)

project(rt64_gate_e LANGUAGES C CXX)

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
# Same reasoning as rt64_gate_a2/b/c/d: the bundle's ps4-vkloader CANNOT be linked
# next to librt64.a (vkloader.c defines vkCreateInstance / vkGetInstanceProcAddr /
# vkEnumerateInstance* as functions, volk defines the same names as pointers).
# RT64 uses volk with the ICD hook, so the probe links RADV's archive directly with
# the interface ps4-vkloader carries.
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
add_executable(rt64_gate_e
  main.cpp
  # Documented, deliberately-leaking stub for __cxa_thread_atexit_impl, which
  # OpenOrbis's musl does not provide and libc++ requires. Fine for a probe;
  # a shipping title needs the real implementation.
  "${ORBIS_KIT_DIR}/optional/orbis_thread_atexit_stub.c")

target_include_directories(rt64_gate_e PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}"
  # RT64's own headers FIRST: main.cpp includes vulkan/rt64_vulkan.h, which brings
  # volk and requires VK_NO_PROTOTYPES to win over any other vulkan.h on the line.
  "${RT64_SOURCE_DIR}/src"
  "${RT64_SOURCE_DIR}/src/contrib"
  "${RT64_SOURCE_DIR}/src/contrib/Vulkan-Headers/include"
  "${RT64_SOURCE_DIR}/src/contrib/VulkanMemoryAllocator/include"
  "${RT64_SOURCE_DIR}/src/contrib/hlslpp/include")

target_compile_definitions(rt64_gate_e PRIVATE
  HLSL_CPU
  FFX_GCC)

# RT64's own static siblings. The probes up to Gate D never pulled the objects that
# need them (raster shader + zip loading); the real Application does.
get_filename_component(RT64_BUILD_DIR "${RT64_LIBRARY}" DIRECTORY)
set(RT64_RESPIRV_ARCHIVE "${RT64_BUILD_DIR}/src/contrib/re-spirv/libre-spirv.a")
set(RT64_ZSTD_ARCHIVE "${RT64_BUILD_DIR}/src/contrib/zstd/build/cmake/lib/libzstd.a")
foreach(rt64_sibling "${RT64_RESPIRV_ARCHIVE}" "${RT64_ZSTD_ARCHIVE}")
  if(NOT EXISTS "${rt64_sibling}")
    message(FATAL_ERROR
      "missing RT64 static sibling '${rt64_sibling}'. Rebuild librt64.a (Gate A1) in the same build tree.")
  endif()
endforeach()

# RADV first (--whole-archive), then RT64's archive, then the SDK-side pieces.
target_link_libraries(rt64_gate_e PRIVATE
  -Wl,--whole-archive "${RADV_ARCHIVE}" -Wl,--no-whole-archive
  "${ORBIS_ZLIB_ARCHIVE}"
  -lSceGnmDriver
  -lSceVideoOut
  # sceSystemServiceGetStatus: used by the probe's exit hygiene to notice when the
  # app is behind the PS menu and it must signal sceGnmSubmitDone.
  -lSceSystemService
  "${RT64_LIBRARY}"
  "${RT64_RESPIRV_ARCHIVE}"
  "${RT64_ZSTD_ARCHIVE}")

# zstd ships four weak *declarations* of its trace hooks on purpose (the
# application is meant to provide them). create-fself refuses to build a SELF when
# the ELF keeps a symbol with no library, so bind them to absolute zero: zstd
# guards every call with "(hook != NULL)", so tracing stays off and no prototype
# has to be guessed.
target_link_options(rt64_gate_e PRIVATE
  "-Wl,--defsym=ZSTD_trace_compress_begin=0"
  "-Wl,--defsym=ZSTD_trace_compress_end=0"
  "-Wl,--defsym=ZSTD_trace_decompress_begin=0"
  "-Wl,--defsym=ZSTD_trace_decompress_end=0")

# Verify the orbis-compat headers are really reaching the compiler.
orbis_compat_verify()

# Signed SELF (eboot.bin). Relative -in on purpose: an absolute path leaks into
# DT_SCE_FILENAME and the console refuses the image (Phase 5.3E lesson).
add_custom_command(TARGET rt64_gate_e POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E env "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
          "${OO_PS4_TOOLCHAIN}/bin/linux/create-fself"
          -in=$<TARGET_FILE_NAME:rt64_gate_e>
          -out=$<TARGET_FILE_DIR:rt64_gate_e>/rt64_gate_e.oelf
          --eboot $<TARGET_FILE_DIR:rt64_gate_e>/eboot.bin
          --paid 0x3800000000000011
  WORKING_DIRECTORY $<TARGET_FILE_DIR:rt64_gate_e>
  COMMENT "create-fself: rt64_gate_e -> eboot.bin (relative DT_SCE_FILENAME)"
)
