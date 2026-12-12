# ==============================================================================
# Pokémon Stadium Recomp — Phase 6.A: CMake toolchain for RT64 (PS4 / Orbis)
# ==============================================================================
#
# DERIVED FROM ps4_test/ps4-toolchain.cmake (the one used for the root app build).
# It is a separate file on purpose: the RT64 build needs flags the root app build
# does not carry yet, and the root build must not change while Phase 6 is being
# proven.
#
# Differences from ps4-toolchain.cmake, each with the evidence that put it here:
#
#   1. OO_PS4_TOOLCHAIN defaults to the orbis-sdk-v1 bundle's sdk/ (the tree Phase
#      5.3E proved on console: FW 13.50 + GoldHEN 2.4b18.14). Still overridable via
#      -DOO_PS4_TOOLCHAIN=... or $ENV{OO_PS4_TOOLCHAIN}.
#   2. The four platform macros are all defined (__ORBIS__ canonical + __PS4__ +
#      PS4 + ORBIS) because the bundle's SDL_platform.h and parts of the SDK key
#      off different ones (see orbis-compat/cmake/ps4-openorbis.cmake).
#   3. Baseline CPU is Jaguar: -march=btver2 -mno-avx. The console part is a
#      Jaguar core; the GTA4 port on this same toolchain died on AVX codegen
#      (SIGILL) that never showed up on the host.
#   4. -fvisibility=hidden, matching RT64's own CMAKE_CXX_VISIBILITY_PRESET.
#   5. -D_BSD_SOURCE=1 and the libc++-first include order (plus orbis_prefix.h)
#      are the bundle's load-bearing recipes: the SDK libc is musl, and behind the
#      wrong include order libc++'s <cmath>/<atomic> either fail outright or
#      silently bind std::abs(float) to the integer overload. -D_GNU_SOURCE=1 is
#      what the SDK's own pthread.h requires before it will declare
#      pthread_setname_np (it is behind #ifdef _GNU_SOURCE there).
#   6. --no-rosegment on the link line (Phase 5.3E lesson): the Orbis loader
#      rounds PT_LOAD up to 0x1000 and maps raw p_vaddr, so a non-page-aligned
#      extra PT_LOAD makes the console refuse the image ("Cannot start the
#      application").
#   7. Links through the clang driver with -fuse-ld=lld instead of invoking
#      ld.lld directly: upstream CMake targets put -Wl,--whole-archive in their
#      INTERFACE link options (the bundle's ps4-vkloader does) and those are
#      driver flags. The linker is still ld.lld and the script is still link.x.
#
# NOT done here on purpose:
#   * -Werror is NOT forced. RT64's CMakeLists.txt adds -Wall -Wextra -Werror on
#     its own for clang; if a specific warning trips the cross build, pass
#     -DCMAKE_CXX_FLAGS=-Wno-error=<warning> rather than muting the whole
#     toolchain.
#   * link.x is the BUNDLE's script (${OO_PS4_TOOLCHAIN}/link.x). link.x is read
#     by the linker (--script) and never linked; it drives segment layout.
# ==============================================================================

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_VERSION 1)
set(CMAKE_SYSTEM_PROCESSOR x86_64)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES OO_PS4_TOOLCHAIN ORBIS_COMPAT_DIR)

# Tempest/upstream platform switch and the rest of this repo's CMake key off PS4.
set(PS4 TRUE)

# ------------------------------------------------------------------ toolchain root
if(NOT DEFINED OO_PS4_TOOLCHAIN)
    if(DEFINED ENV{OO_PS4_TOOLCHAIN})
        set(OO_PS4_TOOLCHAIN "$ENV{OO_PS4_TOOLCHAIN}")
    else()
        set(OO_PS4_TOOLCHAIN "$ENV{HOME}/orbis-sdk-v1/sdk")
        message(STATUS "ps4-rt64: OO_PS4_TOOLCHAIN defaulting to the orbis-sdk-v1 bundle: ${OO_PS4_TOOLCHAIN}")
    endif()
endif()
get_filename_component(OO_PS4_TOOLCHAIN "${OO_PS4_TOOLCHAIN}" REALPATH)
set(OO_PS4_TOOLCHAIN "${OO_PS4_TOOLCHAIN}" CACHE PATH "OpenOrbis SDK root (orbis-sdk-v1 bundle: <bundle>/sdk)")

# ------------------------------------------------------------------ orbis-compat
# The overlay that corrects the SDK's pthread declarations and supplies its
# missing headers. Its include/ must come AHEAD of the SDK's own include/.
if(NOT DEFINED ORBIS_COMPAT_DIR)
    if(DEFINED ENV{ORBIS_COMPAT_DIR})
        set(ORBIS_COMPAT_DIR "$ENV{ORBIS_COMPAT_DIR}")
    else()
        get_filename_component(_ps4_rt64_bundle "${OO_PS4_TOOLCHAIN}" DIRECTORY)
        set(ORBIS_COMPAT_DIR "${_ps4_rt64_bundle}/orbis-compat")
    endif()
endif()
get_filename_component(ORBIS_COMPAT_DIR "${ORBIS_COMPAT_DIR}" REALPATH)
set(ORBIS_COMPAT_DIR "${ORBIS_COMPAT_DIR}" CACHE PATH "orbis-compat overlay (orbis-sdk-v1 bundle: <bundle>/orbis-compat)")

set(ORBIS_COMPAT_INCLUDE_DIR "${ORBIS_COMPAT_DIR}/include")
set(ORBIS_COMPAT_LIBRARY "${ORBIS_COMPAT_DIR}/build/liborbis-compat.a")

find_program(OO_PS4_CLANG NAMES clang-18 clang REQUIRED)
find_program(OO_PS4_CLANGXX NAMES clang++-18 clang++ REQUIRED)
find_program(OO_PS4_LLD NAMES ld.lld-18 ld.lld REQUIRED)
find_program(OO_PS4_LLVM_AR NAMES llvm-ar-18 llvm-ar REQUIRED)
find_program(OO_PS4_LLVM_RANLIB NAMES llvm-ranlib-18 llvm-ranlib REQUIRED)

foreach(required_file
        "${OO_PS4_TOOLCHAIN}/include"
        "${OO_PS4_TOOLCHAIN}/include/c++/v1"
        "${OO_PS4_TOOLCHAIN}/lib/crt1.o"
        "${OO_PS4_TOOLCHAIN}/lib/libc.a"
        "${OO_PS4_TOOLCHAIN}/lib/libc++.a"
        "${OO_PS4_TOOLCHAIN}/lib/libkernel.so"
        "${OO_PS4_TOOLCHAIN}/link.x")
    if(NOT EXISTS "${required_file}")
        message(FATAL_ERROR "Required OpenOrbis file not found: ${required_file}")
    endif()
endforeach()

if(NOT EXISTS "${ORBIS_COMPAT_INCLUDE_DIR}/orbis_prefix.h")
    message(FATAL_ERROR
        "orbis-compat not found at '${ORBIS_COMPAT_DIR}' (no include/orbis_prefix.h). "
        "Point -DORBIS_COMPAT_DIR= at <bundle>/orbis-compat.")
endif()

set(PS4_TARGET_TRIPLE x86_64-pc-freebsd12-elf)

set(CMAKE_C_COMPILER "${OO_PS4_CLANG}")
set(CMAKE_CXX_COMPILER "${OO_PS4_CLANGXX}")
set(CMAKE_C_COMPILER_TARGET ${PS4_TARGET_TRIPLE})
set(CMAKE_CXX_COMPILER_TARGET ${PS4_TARGET_TRIPLE})
set(CMAKE_SYSROOT "${OO_PS4_TOOLCHAIN}")
set(CMAKE_AR "${OO_PS4_LLVM_AR}")
set(CMAKE_RANLIB "${OO_PS4_LLVM_RANLIB}")
set(CMAKE_LINKER "${OO_PS4_LLD}")

# __ORBIS__ is Sony's canonical macro for this console (the bundle's SDK code and
# upstream SDL test it). __PS4__ / PS4 / ORBIS stay defined because code outside
# this repo already keys off them.
set(PSR_QUOTE [=["]=])
set(PS4_COMMON_FLAGS
    "--target=${PS4_TARGET_TRIPLE} -fPIC -funwind-tables -D__ORBIS__ -D__PS4__ -DPS4 -DORBIS -D_BSD_SOURCE=1 -D_GNU_SOURCE=1 -D_POSIX_C_SOURCE=200809L -march=btver2 -mno-avx -fvisibility=hidden -isysroot ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}${PSR_QUOTE}")

set(CMAKE_C_FLAGS_INIT
    "${PS4_COMMON_FLAGS} -isystem ${PSR_QUOTE}${ORBIS_COMPAT_INCLUDE_DIR}${PSR_QUOTE} -isystem ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/include${PSR_QUOTE}")
# libc++'s directory FIRST, orbis-compat between it and the SDK, and the prefix
# header so the SDK's orbis/*.h find size_t (they do not include <stddef.h>).
set(CMAKE_CXX_FLAGS_INIT
    "${PS4_COMMON_FLAGS} -isystem ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/include/c++/v1${PSR_QUOTE} -isystem ${PSR_QUOTE}${ORBIS_COMPAT_INCLUDE_DIR}${PSR_QUOTE} -isystem ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/include${PSR_QUOTE} -include orbis_prefix.h")
set(CMAKE_ASM_FLAGS_INIT
    "${PS4_COMMON_FLAGS} -isystem ${PSR_QUOTE}${ORBIS_COMPAT_INCLUDE_DIR}${PSR_QUOTE} -isystem ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/include${PSR_QUOTE}")

# ------------------------------------------------------------------ link line
# The link goes through the clang driver with -fuse-ld=lld (the bundle's recipe),
# not through ld.lld invoked by hand. Reason: upstream CMake targets put
# -Wl,--whole-archive and friends in their INTERFACE link options (the bundle's
# ps4-vkloader does), and those are driver flags. The linker is still ld.lld, and
# the script is still the bundle's link.x.
set(PS4_LINK_FLAGS
    "-nostdlib -fuse-ld=lld -pie -Wl,-m,elf_x86_64 -Wl,--script=${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/link.x${PSR_QUOTE} -Wl,--eh-frame-hdr -Wl,--no-rosegment -L${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/lib${PSR_QUOTE}")

# orbis-compat interposers must be force-loaded and must sit AHEAD of -lc (its
# __mmap/backtrace replace the SDK's). Nothing references them until a crash, so
# --whole-archive is what makes them do anything at all.
if(EXISTS "${ORBIS_COMPAT_LIBRARY}")
    set(CMAKE_EXE_LINKER_FLAGS_INIT
        "${PS4_LINK_FLAGS} -Wl,--whole-archive ${PSR_QUOTE}${ORBIS_COMPAT_LIBRARY}${PSR_QUOTE} -Wl,--no-whole-archive")
else()
    message(WARNING "ps4-rt64: ${ORBIS_COMPAT_LIBRARY} not found; executables will link without the orbis-compat interposers")
    set(CMAKE_EXE_LINKER_FLAGS_INIT "${PS4_LINK_FLAGS}")
endif()

# crt1.o goes LAST, after the SDK libs — the order the SDK's own link rule uses.
set(CMAKE_C_STANDARD_LIBRARIES   "-lc -lkernel -lc++ ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/lib/crt1.o${PSR_QUOTE}")
set(CMAKE_CXX_STANDARD_LIBRARIES "${CMAKE_C_STANDARD_LIBRARIES}")

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

set(CMAKE_FIND_ROOT_PATH "${OO_PS4_TOOLCHAIN}")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
