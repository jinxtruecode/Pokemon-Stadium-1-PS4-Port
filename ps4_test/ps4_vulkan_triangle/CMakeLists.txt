# Pokémon Stadium Recomp — Fase 5.3C: Vulkan Triangle Smoke Test
#
# Build using the orbis-sdk-v1 bundle:
#   cmake -S . -B /tmp/ps4-vulkan-triangle-20261127/build -G Ninja \
#     -DCMAKE_TOOLCHAIN_FILE=<bundle>/toolchain/orbis-sdk.cmake \
#     -DORBIS_KIT_DIR=<bundle>/orbis-compat \
#     -DORBIS_MESA_SRC=<bundle>/mesa
#   cmake --build /tmp/ps4-vulkan-triangle-20261127/build
#
cmake_minimum_required(VERSION 3.16)

project(ps4_vulkan_triangle C)

if(NOT DEFINED ORBIS_COMPAT_DIR OR NOT PS4)
  message(FATAL_ERROR
    "Configure with -DCMAKE_TOOLCHAIN_FILE=<bundle>/toolchain/orbis-sdk.cmake. "
    "This project targets PS4 via the orbis-sdk-v1 bundle.")
endif()

if(NOT ORBIS_MESA_SRC)
  if(DEFINED ENV{ORBIS_MESA_SRC})
    set(ORBIS_MESA_SRC "$ENV{ORBIS_MESA_SRC}")
  else()
    message(FATAL_ERROR
      "ORBIS_MESA_SRC is not set. Point it to the Mesa directory in the bundle (e.g. <bundle>/mesa).")
  endif()
endif()

if(NOT ORBIS_KIT_DIR)
  if(DEFINED ENV{ORBIS_KIT_DIR})
    set(ORBIS_KIT_DIR "$ENV{ORBIS_KIT_DIR}")
  else()
    message(FATAL_ERROR
      "ORBIS_KIT_DIR is not set. Point it to <bundle>/orbis-compat holding vkloader/.")
  endif()
endif()

get_filename_component(ORBIS_KIT_DIR "${ORBIS_KIT_DIR}" ABSOLUTE)
if(NOT EXISTS "${ORBIS_KIT_DIR}/vkloader/CMakeLists.txt")
  message(FATAL_ERROR
    "ORBIS_KIT_DIR=${ORBIS_KIT_DIR} holds no vkloader/. Point it at <bundle>/orbis-compat.")
endif()

# ---------------------------------------------------------------------------- Shaders
find_program(GLSLANG NAMES glslangValidator glslang)
if(GLSLANG)
  message(STATUS "glslangValidator found at: ${GLSLANG}")
  function(orbis_compile_spv stem)
    add_custom_command(
      OUTPUT  "${CMAKE_CURRENT_BINARY_DIR}/triangle_${stem}_spv.h"
      COMMAND "${GLSLANG}" -V "${CMAKE_CURRENT_SOURCE_DIR}/shaders/triangle.${stem}"
              --vn "triangle_${stem}_spv" -o "${CMAKE_CURRENT_BINARY_DIR}/triangle_${stem}_spv.h"
      DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/shaders/triangle.${stem}"
      COMMENT "glslang: shaders/triangle.${stem} -> triangle_${stem}_spv.h")
  endfunction()
  orbis_compile_spv(vert)
  orbis_compile_spv(frag)
  set(SHADER_HEADERS
    "${CMAKE_CURRENT_BINARY_DIR}/triangle_vert_spv.h"
    "${CMAKE_CURRENT_BINARY_DIR}/triangle_frag_spv.h")
else()
  message(STATUS "glslangValidator not found; using pre-generated SPIR-V headers from shaders/")
  set(SHADER_HEADERS
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/triangle_vert_spv.h"
    "${CMAKE_CURRENT_SOURCE_DIR}/shaders/triangle_frag_spv.h")
endif()

# ---------------------------------------------------------------------------- Target
add_executable(triangle
  src/triangle.c
  ${SHADER_HEADERS})

target_include_directories(triangle PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/shaders"
  "${CMAKE_CURRENT_BINARY_DIR}")

# Add ps4-vkloader from bundle overlay
add_subdirectory("${ORBIS_KIT_DIR}/vkloader" ps4-vkloader)
target_link_libraries(triangle PRIVATE ps4-vkloader)

# Verify types consistency
orbis_compat_verify()

# Create signed SELF (eboot.bin) with relative path to avoid absolute DT_SCE_FILENAME
add_custom_command(TARGET triangle POST_BUILD
  COMMAND "${CMAKE_COMMAND}" -E env "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
          "${OO_PS4_TOOLCHAIN}/bin/linux/create-fself"
          -in=$<TARGET_FILE_NAME:triangle>
          -out=$<TARGET_FILE_DIR:triangle>/triangle.oelf
          --eboot $<TARGET_FILE_DIR:triangle>/eboot.bin
          --paid 0x3800000000000011
  WORKING_DIRECTORY $<TARGET_FILE_DIR:triangle>
  COMMENT "Creating signed SELF eboot.bin with relative DT_SCE_FILENAME"
)
