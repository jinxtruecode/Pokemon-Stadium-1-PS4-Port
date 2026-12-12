# ==============================================================================
# Pokemon Stadium Recomp — PS4 (Orbis) game build — Gate F1
# ==============================================================================
#
# Self-contained build of the full game for the console. The desktop tree
# (root CMakeLists.txt, recomp-ui, disasm) is untouched.
#
#   cmake -S ps4_game -B /tmp/ps4-game-build -G Ninja \
#     -DCMAKE_TOOLCHAIN_FILE=<repo>/ps4_test/ps4-rt64-toolchain.cmake \
#     -DCMAKE_BUILD_TYPE=Release
#   ninja -C /tmp/ps4-game-build -j4
#
# The recompiled sources in generated/ must exist first (n64recomp against
# game.toml + baserom.z64); see the phase report for the command.
# ==============================================================================
cmake_minimum_required(VERSION 3.20)

project(ps4_game C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT PS4)
  message(FATAL_ERROR
    "Configure with -DCMAKE_TOOLCHAIN_FILE=<repo>/ps4_test/ps4-rt64-toolchain.cmake "
    "(PS4 must be defined by the toolchain).")
endif()

get_filename_component(REPO_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(RUNTIME_ROOT "${REPO_ROOT}/lib/N64ModernRuntime")

# orbis-compat helpers (orbis_compat_verify). The toolchain file exports the paths
# but does not include this module; the probes include it the same way.
include("${ORBIS_COMPAT_DIR}/cmake/orbis-compat.cmake")

if(NOT EXISTS "${REPO_ROOT}/generated/lookup.cpp")
  message(FATAL_ERROR
    "generated/ is missing. Generate the recompiled sources first:\n"
    "  /tmp/n64recomp-build/N64Recomp ${REPO_ROOT}/game.toml   (run from ${REPO_ROOT})")
endif()

# ------------------------------------------------------------------ runtime platform
# Must be set before add_subdirectory so ultramodern/librecomp pick the PS4 port.
set(PSR_PLATFORM PS4 CACHE STRING "Runtime platform: AUTO, WINDOWS, LINUX, or PS4" FORCE)

# ------------------------------------------------------------------ RT64 (Orbis)
set(RT64_STATIC ON CACHE BOOL "" FORCE)
set(RT64_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(RT64_ORBIS_WINDOW_VULKAN ON CACHE BOOL "" FORCE)
set(RT64_PSR_DEBUG_HOOKS 1 CACHE STRING "" FORCE)
add_compile_definitions(HLSL_CPU)
add_subdirectory("${REPO_ROOT}/lib/rt64" "${CMAKE_BINARY_DIR}/rt64")

# ------------------------------------------------------------------ N64ModernRuntime
# The PS4 tcc_recompiler.h stub must be visible to librecomp (overlays.cpp
# includes it); directory-scoped include so the subdirectories inherit it.
include_directories("${CMAKE_CURRENT_SOURCE_DIR}/tcc_stub")
add_subdirectory("${RUNTIME_ROOT}/ultramodern" "${CMAKE_BINARY_DIR}/ultramodern")
add_subdirectory("${RUNTIME_ROOT}/librecomp" "${CMAKE_BINARY_DIR}/librecomp")

# ------------------------------------------------------------------ recompiled game code
add_library(RecompiledFuncs STATIC)
# -O2 (Fase 6.I): o corte de tamanho agora vem da GERACAO, nao do otimizador.
# O gerador passou a registrar os entry points `static_*` interiores como
# dispatch entries (register_static_interior_dispatch_aliases), entao cada
# corpo e emitido uma vez: o C gerado caiu de 2.657 MB para 738 MB e o .text
# de 381 MB para 115,31 MB (span da imagem 439,25 -> 187,29 MiB). Com isso o
# -Oz (e o -flto do experimento 6.H) deixou de ser necessario: o codigo do
# jogo volta a -O2 pelo desempenho.
target_compile_options(RecompiledFuncs PRIVATE
  -O3
  -fno-strict-aliasing
  -Wno-unused-variable
  -Wno-implicit-function-declaration)
target_include_directories(RecompiledFuncs PRIVATE
  "${REPO_ROOT}/include"
  "${REPO_ROOT}/ps4_game"
  "${RUNTIME_ROOT}/ultramodern/include"
  "${RUNTIME_ROOT}/librecomp/include"
  "${RUNTIME_ROOT}/N64Recomp/include")
file(GLOB FUNC_C_SOURCES "${REPO_ROOT}/generated/*.c")
target_sources(RecompiledFuncs PRIVATE ${FUNC_C_SOURCES})

# ------------------------------------------------------------------ RADV (static ICD)
# Same link shape as ps4_test/rt64_gate_e: the bundle's ps4-vkloader cannot sit
# next to librt64.a (duplicate vk* symbols), so RADV's archive is linked directly
# with the interface the vkloader carries. RT64 uses volk + the ICD hook.
get_filename_component(ORBIS_SDK_BUNDLE "${OO_PS4_TOOLCHAIN}" DIRECTORY)
if(NOT DEFINED ORBIS_MESA_BUILD)
  set(ORBIS_MESA_BUILD "${ORBIS_SDK_BUNDLE}/mesa/build-orbis")
endif()
set(RADV_ARCHIVE "${ORBIS_MESA_BUILD}/src/amd/vulkan/libvulkan_radeon.a")
if(NOT EXISTS "${RADV_ARCHIVE}")
  message(FATAL_ERROR "no RADV archive at ${RADV_ARCHIVE} (pass -DORBIS_MESA_BUILD=...)")
endif()
file(GLOB ORBIS_ZLIB_ARCHIVE "${ORBIS_MESA_BUILD}/subprojects/zlib-*/libz.a")
if(NOT ORBIS_ZLIB_ARCHIVE)
  message(FATAL_ERROR "no libz.a under ${ORBIS_MESA_BUILD}/subprojects/zlib-*/")
endif()

# ------------------------------------------------------------------ game executable
add_executable(ps4_game
  main_ps4.cpp
  # Debug-server state without the server (desktop defines these in
  # src/main/debug_server.cpp, which is not part of the PS4 build).
  psr_ps4_dbg_state.cpp

  # Link shims: __libcpp_atomic_wait long->int forwarder (bundle's libc++.a
  # predates its headers' __cxx_contention_t) + psr_post_mortem_dump no-op.
  ps4_shims.cpp

  # --wrap targets (see the -Wl,--wrap lines below): pthread_create gets the
  # Conker-pattern trampoline (affinity 0x7F + 2 MiB stack floor) and
  # pthread_once a 4-byte CAS instead of the kernel's 16-byte flag handling.
  ps4_thread_wrap.cpp

  # clock_gettime gets the Conker RDTSC path: the Orbis kernel has no userspace
  # time page, so CLOCK_MONOTONIC (what std::chrono::steady_clock uses) is a
  # syscall otherwise. See ps4_clock_wrap.cpp.
  ps4_clock_wrap.cpp

  # Conker-style perf log: stage timers (ps4_perf_begin/end called from
  # src/main/rt64_render_context.cpp send_dl). Reports to klog + /data/psr_perf.log.
  ps4_perf.cpp

  # __cxa_thread_atexit_impl: libc++abi expects it from the platform; the
  # bundle ships the official stub (same one the gate probes link).
  "${OO_PS4_TOOLCHAIN}/../orbis-compat/optional/orbis_thread_atexit_stub.c"

  # PS4 stand-in for N64Recomp's libtcc runtime-JIT backend (it needs a Windows
  # DLL; the console build reports the tier as unavailable).
  tcc_recompiler_stub.cpp

  # Portable runner sources (desktop-only ones are excluded: main.cpp,
  # debug_server.cpp, post_mortem.cpp, ares_worker.cpp, recompui_launcher.cpp,
  # input_bindings.cpp, audio_host_probe.cpp, aspmain_replay/refint.cpp).
  "${REPO_ROOT}/src/main/rt64_render_context.cpp"
  "${REPO_ROOT}/src/main/register_overlays.cpp"
  "${REPO_ROOT}/src/main/rsp_aspmain_hook.cpp"
  "${REPO_ROOT}/src/main/transfer_pak.cpp"
  "${REPO_ROOT}/src/main/gb_audio.cpp"

  # Generated lookup table (get_entrypoint_address + function lookup).
  "${REPO_ROOT}/generated/lookup.cpp"

  # Recompiled RSP microcodes.
  "${REPO_ROOT}/rsp/aspMain.cpp"
  "${REPO_ROOT}/rsp/gbTowerMain.cpp"
  "${REPO_ROOT}/rsp/gbTowerColorMain.cpp"
  "${REPO_ROOT}/rsp/njpgdspMain.cpp"

  # PSR runtime glue (trace ring, error log, GDL snapshots).
  "${REPO_ROOT}/extras.c"

  # Overlay L3+R3: save info + Transfer Pak status via klog + /data/psr_osd.log.
  "${REPO_ROOT}/ps4_game/ps4_osd.cpp"
  "${REPO_ROOT}/ps4_game/ps4_osd_input.cpp"
  "${REPO_ROOT}/ps4_game/ps4_overlay_draw.cpp"
  # In-game menu settings (graphics/input/Transfer Pak) persisted in /data.
  "${REPO_ROOT}/ps4_game/ps4_settings.cpp"

  # Faint-freeze diagnosis: instrumented entry/exit and osRecvMesg timing
  # around the Pokemon faint animation (Phase 1 diagnostic only).
  "${REPO_ROOT}/ps4_game/trace_instrument.cpp")

target_include_directories(ps4_game PRIVATE
  "${REPO_ROOT}/include"
  "${REPO_ROOT}/ps4_game"
  # Must precede the runtime includes: supplies the PS4 tcc_recompiler.h stub.
  "${CMAKE_CURRENT_SOURCE_DIR}/tcc_stub"
  "${REPO_ROOT}/src/main"
  "${RUNTIME_ROOT}/ultramodern/include"
  "${RUNTIME_ROOT}/librecomp/include"
  "${RUNTIME_ROOT}/N64Recomp/include"
  "${REPO_ROOT}/lib/concurrentqueue"
  "${REPO_ROOT}/lib/SlotMap"
  "${REPO_ROOT}/lib/rt64/src"
  "${REPO_ROOT}/lib/rt64/src/contrib"
  "${REPO_ROOT}/lib/rt64/src/contrib/hlslpp/include"
  "${REPO_ROOT}/lib/rt64/src/contrib/Vulkan-Headers/include"
  "${REPO_ROOT}/lib/rt64/src/contrib/VulkanMemoryAllocator/include"
  "${REPO_ROOT}/lib/rt64/src/rhi"
  "${REPO_ROOT}/lib/rt64/src/render")

target_compile_options(ps4_game PRIVATE -fno-strict-aliasing)
target_compile_definitions(ps4_game PRIVATE NOMINMAX)

# zstd ships four weak trace hooks meant to be provided by the application;
# create-fself refuses an ELF that keeps a symbol with no library, so bind them
# to absolute zero (zstd checks each hook for NULL before calling).
target_link_options(ps4_game PRIVATE
  "-Wl,--defsym=ZSTD_trace_compress_begin=0"
  "-Wl,--defsym=ZSTD_trace_compress_end=0"
  "-Wl,--defsym=ZSTD_trace_decompress_begin=0"
  "-Wl,--defsym=ZSTD_trace_decompress_end=0")

target_link_libraries(ps4_game PRIVATE
  # Thread wrappers (ps4_thread_wrap.cpp): every reference to pthread_create in
  # the link — including libc++'s std::thread and the orbis-compat interposer's
  # own callers — lands on __wrap_pthread_create, whose __real_ lands on the
  # orbis-compat definition (it is force-loaded with --whole-archive above).
  -Wl,--wrap=pthread_create
  -Wl,--wrap=pthread_once
  -Wl,--wrap=clock_gettime
  -Wl,--whole-archive "${RADV_ARCHIVE}" -Wl,--no-whole-archive
  "${ORBIS_ZLIB_ARCHIVE}"
  -lSceGnmDriver
  -lSceVideoOut
  # NOT -lSceSystemService: the submitDone watchdog that used it was removed, and
  # the import is suspected of failing the loader on FW 13.50 (the game never
  # reached main with it linked). The game presents 60x/s, so RADV's WSI keeps the
  # submitDone handshake fresh on its own.
  RecompiledFuncs
  librecomp
  ultramodern
  rt64)

# Verify the orbis-compat headers really reach the compiler.
orbis_compat_verify()

# Signed SELF (eboot.bin); relative -in so no absolute path leaks into DT_SCE_FILENAME.
# Host tool selection: native Windows builds use the toolchain's windows
# create-fself.exe (if <sdk>/bin/windows lacks it, _build_pkg_windows.ps1
# copies the windows binaries from the OpenOrbis toolchain into the SDK).
if(CMAKE_HOST_WIN32)
  set(PSR_CREATE_FSELF "${OO_PS4_TOOLCHAIN}/bin/windows/create-fself.exe")
else()
  set(PSR_CREATE_FSELF "${OO_PS4_TOOLCHAIN}/bin/linux/create-fself")
endif()
add_custom_command(TARGET ps4_game POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E env "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
          "${PSR_CREATE_FSELF}"
          -in=$<TARGET_FILE_NAME:ps4_game>
          -out=$<TARGET_FILE_DIR:ps4_game>/ps4_game.oelf
          --eboot $<TARGET_FILE_DIR:ps4_game>/eboot.bin
          --paid 0x3800000000000011
  WORKING_DIRECTORY $<TARGET_FILE_DIR:ps4_game>
  COMMENT "create-fself: ps4_game -> eboot.bin (relative DT_SCE_FILENAME)")

# sljit (LiveRecomp, sistema de mods): o triple freebsd12 do clang define
# __FreeBSD__, que faz o sljit escolher o alocador FreeBSD (sys/procctl.h,
# ausente no sysroot do bundle). -U devolve o sljit ao alocador Posix (mmap).
if (TARGET LiveRecomp)
    target_compile_options(LiveRecomp PRIVATE -U__FreeBSD__)
endif()
