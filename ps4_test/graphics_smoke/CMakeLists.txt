cmake_minimum_required(VERSION 3.20)

project(PS4PigletSmoke LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(NOT DEFINED OO_PS4_TOOLCHAIN OR OO_PS4_TOOLCHAIN STREQUAL "")
    message(FATAL_ERROR "Configure with -DOO_PS4_TOOLCHAIN=<OpenOrbis toolchain root>")
endif()

get_filename_component(OO_PS4_TOOLCHAIN "${OO_PS4_TOOLCHAIN}" REALPATH)
set(OO_PS4_BIN "${OO_PS4_TOOLCHAIN}/bin/linux")
set(OO_PS4_CREATE_FSELF "${OO_PS4_BIN}/create-fself")
if(NOT EXISTS "${OO_PS4_CREATE_FSELF}")
    message(FATAL_ERROR "OpenOrbis create-fself not found: ${OO_PS4_CREATE_FSELF}")
endif()

add_executable(ps4_gpu_smoke src/main.c)
set_target_properties(ps4_gpu_smoke PROPERTIES SUFFIX ".elf")
target_link_libraries(ps4_gpu_smoke PRIVATE
    c
    kernel
    ScePigletv2VSH
    SceSysmodule
    SceSystemService
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")

set(OO_PS4_OELF "${CMAKE_CURRENT_BINARY_DIR}/ps4_gpu_smoke.oelf")
set(OO_PS4_EBOOT "${CMAKE_CURRENT_BINARY_DIR}/eboot.bin")
add_custom_command(
    OUTPUT "${OO_PS4_OELF}" "${OO_PS4_EBOOT}"
    COMMAND "${CMAKE_COMMAND}" -E env
        "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
        "${OO_PS4_CREATE_FSELF}"
        "-in=$<TARGET_FILE:ps4_gpu_smoke>"
        "-out=${OO_PS4_OELF}"
        "--eboot=${OO_PS4_EBOOT}"
        "--paid=0x3800000000000011"
    DEPENDS ps4_gpu_smoke
    VERBATIM)
add_custom_target(ps4_gpu_smoke_self ALL DEPENDS "${OO_PS4_OELF}" "${OO_PS4_EBOOT}")

add_custom_target(ps4_gpu_smoke_pkg
    COMMAND bash "${CMAKE_CURRENT_SOURCE_DIR}/package.sh"
        "${OO_PS4_TOOLCHAIN}"
        "${CMAKE_CURRENT_BINARY_DIR}"
        "${OO_PS4_EBOOT}"
    DEPENDS ps4_gpu_smoke_self
    VERBATIM)
