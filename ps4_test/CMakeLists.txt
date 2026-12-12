cmake_minimum_required(VERSION 3.20)

project(OpenOrbisToolchainValidation LANGUAGES C CXX)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT DEFINED OO_PS4_TOOLCHAIN OR OO_PS4_TOOLCHAIN STREQUAL "")
    message(FATAL_ERROR "Configure with -DOO_PS4_TOOLCHAIN=$ENV{OO_PS4_TOOLCHAIN}")
endif()

get_filename_component(OO_PS4_TOOLCHAIN "${OO_PS4_TOOLCHAIN}" REALPATH)
foreach(required_file
        "${OO_PS4_TOOLCHAIN}/link.x"
        "${OO_PS4_TOOLCHAIN}/lib/crt1.o"
        "${OO_PS4_TOOLCHAIN}/lib/libc.a"
        "${OO_PS4_TOOLCHAIN}/lib/libc++.a"
        "${OO_PS4_TOOLCHAIN}/lib/libkernel.so"
        "${OO_PS4_TOOLCHAIN}/lib/libpthread.a"
        "${OO_PS4_TOOLCHAIN}/lib/libScePad.so"
        "${OO_PS4_TOOLCHAIN}/lib/libSceAudioOut.so"
        "${OO_PS4_TOOLCHAIN}/lib/libSceSaveData.so"
        "${OO_PS4_TOOLCHAIN}/lib/libSceUserService.so"
        "${OO_PS4_TOOLCHAIN}/lib/libSceVideoOut.so"
        "${OO_PS4_TOOLCHAIN}/lib/libSceGnmDriver.so")
    if(NOT EXISTS "${required_file}")
        message(FATAL_ERROR "Required OpenOrbis file not found: ${required_file}")
    endif()
endforeach()

set(OO_PS4_BIN "${OO_PS4_TOOLCHAIN}/bin/linux")
set(OO_PS4_C_COMPILER "${CMAKE_C_COMPILER}")
set(OO_PS4_CXX_COMPILER "${CMAKE_CXX_COMPILER}")
set(OO_PS4_LINKER "${CMAKE_LINKER}")
set(OO_PS4_CREATE_FSELF "${OO_PS4_BIN}/create-fself")
foreach(tool "${OO_PS4_CREATE_FSELF}")
    if(NOT EXISTS "${tool}")
        message(FATAL_ERROR "Required OpenOrbis tool not found: ${tool}")
    endif()
endforeach()

add_executable(ps4_test_c src/main.c)
add_executable(ps4_test_cpp src/main.cpp)
add_executable(ps4_test_exit_isolation EXCLUDE_FROM_ALL src/exit_isolation.cpp)
add_executable(ps4_test_exit_isolation2 EXCLUDE_FROM_ALL src/exit_isolation2.cpp)
add_executable(ps4_test_videoout_smoke EXCLUDE_FROM_ALL src/videoout_smoke.cpp)
add_executable(ps4_test_gnm_availability EXCLUDE_FROM_ALL
    src/gnm_availability_smoke.cpp)
add_executable(ps4_test_platform src/platform_probe.cpp)
set(PSR_PLATFORM PS4 CACHE STRING "Build the PS4 runtime service probe" FORCE)
add_subdirectory(
    "${CMAKE_CURRENT_SOURCE_DIR}/../lib/N64ModernRuntime/ultramodern"
    "${CMAKE_CURRENT_BINARY_DIR}/n64modern-ultramodern")
add_library(ps4_runtime_storage_integration OBJECT
    "${CMAKE_CURRENT_SOURCE_DIR}/../lib/N64ModernRuntime/librecomp/src/platform/ps4.cpp")
target_include_directories(ps4_runtime_storage_integration PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/../lib/N64ModernRuntime/librecomp/include")
target_link_libraries(ps4_runtime_storage_integration PRIVATE ultramodern)
add_executable(ps4_runtime_services src/runtime_services_probe.cpp)
add_dependencies(ps4_runtime_services ps4_runtime_storage_integration)
set_target_properties(
    ps4_test_c ps4_test_cpp ps4_test_platform ps4_runtime_services
    PROPERTIES SUFFIX ".elf")
set_target_properties(
    ps4_test_exit_isolation ps4_test_exit_isolation2 ps4_test_videoout_smoke
    ps4_test_gnm_availability
    PROPERTIES SUFFIX ".elf")

target_link_libraries(ps4_test_c PRIVATE
    c
    kernel
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")
target_link_libraries(ps4_test_cpp PRIVATE
    c
    kernel
    c++
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")
target_link_libraries(ps4_test_exit_isolation PRIVATE
    c
    kernel
    c++
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")
target_link_libraries(ps4_test_exit_isolation2 PRIVATE
    c
    kernel
    c++
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")
target_link_libraries(ps4_test_videoout_smoke PRIVATE
    c
    kernel
    c++
    SceVideoOut
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")
target_link_libraries(ps4_test_gnm_availability PRIVATE
    c
    kernel
    c++
    SceGnmDriver
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")
target_link_libraries(ps4_test_platform PRIVATE
    c
    kernel
    pthread
    rt
    ScePad
    SceAudioOut
    SceVideoOut
    SceGnmDriver
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")
target_link_libraries(ps4_runtime_services PRIVATE
    c
    kernel
    c++
    ultramodern
    "${OO_PS4_TOOLCHAIN}/lib/crt1.o")

set(OO_PS4_ELF_OUTPUTS)
foreach(test_target ps4_test_c ps4_test_cpp ps4_test_platform ps4_runtime_services)
    set(test_elf_name "$<TARGET_FILE_NAME:${test_target}>")
    set(test_oelf "${CMAKE_CURRENT_BINARY_DIR}/${test_target}.oelf")
    set(test_eboot "${CMAKE_CURRENT_BINARY_DIR}/eboot_${test_target}.bin")
    add_custom_command(
        OUTPUT "${test_oelf}" "${test_eboot}"
        COMMAND "${CMAKE_COMMAND}" -E env
            "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
            "${OO_PS4_CREATE_FSELF}"
            "-in=${test_elf_name}"
            "-out=${test_oelf}"
            "--eboot=${test_eboot}"
            "--paid=0x3800000000000011"
        DEPENDS "${test_target}"
        WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
        VERBATIM)
    list(APPEND OO_PS4_ELF_OUTPUTS "${test_oelf}" "${test_eboot}")
endforeach()

add_custom_target(ps4_self ALL DEPENDS ${OO_PS4_ELF_OUTPUTS})

set(exit_isolation_oelf "${CMAKE_CURRENT_BINARY_DIR}/ps4_test_exit_isolation.oelf")
set(exit_isolation_eboot "${CMAKE_CURRENT_BINARY_DIR}/eboot_ps4_test_exit_isolation.bin")
add_custom_command(
    OUTPUT "${exit_isolation_oelf}" "${exit_isolation_eboot}"
    COMMAND "${CMAKE_COMMAND}" -E env
        "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
        "${OO_PS4_CREATE_FSELF}"
        "-in=$<TARGET_FILE_NAME:ps4_test_exit_isolation>"
        "-out=${exit_isolation_oelf}"
        "--eboot=${exit_isolation_eboot}"
        "--paid=0x3800000000000011"
    DEPENDS ps4_test_exit_isolation
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    VERBATIM)
add_custom_target(
    ps4_test_exit_isolation_self
    DEPENDS "${exit_isolation_oelf}" "${exit_isolation_eboot}")

set(exit_isolation2_oelf "${CMAKE_CURRENT_BINARY_DIR}/ps4_test_exit_isolation2.oelf")
set(exit_isolation2_eboot "${CMAKE_CURRENT_BINARY_DIR}/eboot_ps4_test_exit_isolation2.bin")
add_custom_command(
    OUTPUT "${exit_isolation2_oelf}" "${exit_isolation2_eboot}"
    COMMAND "${CMAKE_COMMAND}" -E env
        "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
        "${OO_PS4_CREATE_FSELF}"
        "-in=$<TARGET_FILE_NAME:ps4_test_exit_isolation2>"
        "-out=${exit_isolation2_oelf}"
        "--eboot=${exit_isolation2_eboot}"
        "--paid=0x3800000000000011"
    DEPENDS ps4_test_exit_isolation2
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    VERBATIM)
add_custom_target(
    ps4_test_exit_isolation2_self
    DEPENDS "${exit_isolation2_oelf}" "${exit_isolation2_eboot}")

set(videoout_smoke_oelf "${CMAKE_CURRENT_BINARY_DIR}/ps4_test_videoout_smoke.oelf")
set(videoout_smoke_eboot "${CMAKE_CURRENT_BINARY_DIR}/eboot_ps4_test_videoout_smoke.bin")
add_custom_command(
    OUTPUT "${videoout_smoke_oelf}" "${videoout_smoke_eboot}"
    COMMAND "${CMAKE_COMMAND}" -E env
        "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
        "${OO_PS4_CREATE_FSELF}"
        "-in=$<TARGET_FILE_NAME:ps4_test_videoout_smoke>"
        "-out=${videoout_smoke_oelf}"
        "--eboot=${videoout_smoke_eboot}"
        "--paid=0x3800000000000011"
    DEPENDS ps4_test_videoout_smoke
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    VERBATIM)
add_custom_target(
    ps4_test_videoout_smoke_self
    DEPENDS "${videoout_smoke_oelf}" "${videoout_smoke_eboot}")

set(gnm_availability_oelf
    "${CMAKE_CURRENT_BINARY_DIR}/ps4_test_gnm_availability.oelf")
set(gnm_availability_eboot
    "${CMAKE_CURRENT_BINARY_DIR}/eboot_ps4_test_gnm_availability.bin")
add_custom_command(
    OUTPUT "${gnm_availability_oelf}" "${gnm_availability_eboot}"
    COMMAND "${CMAKE_COMMAND}" -E env
        "OO_PS4_TOOLCHAIN=${OO_PS4_TOOLCHAIN}"
        "${OO_PS4_CREATE_FSELF}"
        "-in=$<TARGET_FILE_NAME:ps4_test_gnm_availability>"
        "-out=${gnm_availability_oelf}"
        "--eboot=${gnm_availability_eboot}"
        "--paid=0x3800000000000011"
    DEPENDS ps4_test_gnm_availability
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    VERBATIM)
add_custom_target(
    ps4_test_gnm_availability_self
    DEPENDS "${gnm_availability_oelf}" "${gnm_availability_eboot}")

add_custom_target(ps4_pkg
    COMMAND bash "${CMAKE_CURRENT_SOURCE_DIR}/package.sh"
        "${OO_PS4_TOOLCHAIN}"
        "${CMAKE_CURRENT_BINARY_DIR}"
        "${CMAKE_CURRENT_BINARY_DIR}/eboot_ps4_test_cpp.bin"
    VERBATIM)
add_dependencies(ps4_pkg ps4_self)
