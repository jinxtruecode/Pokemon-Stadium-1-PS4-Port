set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR x86_64)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
list(APPEND CMAKE_TRY_COMPILE_PLATFORM_VARIABLES OO_PS4_TOOLCHAIN)

if(NOT DEFINED OO_PS4_TOOLCHAIN)
    if(DEFINED ENV{OO_PS4_TOOLCHAIN})
        set(OO_PS4_TOOLCHAIN "$ENV{OO_PS4_TOOLCHAIN}")
    else()
        message(FATAL_ERROR "Set OO_PS4_TOOLCHAIN to the OpenOrbis toolchain root.")
    endif()
endif()
get_filename_component(OO_PS4_TOOLCHAIN "${OO_PS4_TOOLCHAIN}" REALPATH)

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

set(CMAKE_C_COMPILER "${OO_PS4_CLANG}")
set(CMAKE_CXX_COMPILER "${OO_PS4_CLANGXX}")
set(CMAKE_C_COMPILER_TARGET x86_64-pc-freebsd12-elf)
set(CMAKE_CXX_COMPILER_TARGET x86_64-pc-freebsd12-elf)
set(CMAKE_SYSROOT "${OO_PS4_TOOLCHAIN}")
set(CMAKE_AR "${OO_PS4_LLVM_AR}")
set(CMAKE_RANLIB "${OO_PS4_LLVM_RANLIB}")
set(CMAKE_LINKER "${OO_PS4_LLD}")

set(PSR_QUOTE [=["]=])
set(CMAKE_C_FLAGS_INIT
    "-fPIC -funwind-tables -D_POSIX_C_SOURCE=200809L -isystem ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/include${PSR_QUOTE}")
set(CMAKE_CXX_FLAGS_INIT
    "-fPIC -funwind-tables -D_POSIX_C_SOURCE=200809L -isystem ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/include${PSR_QUOTE} -isystem ${PSR_QUOTE}${OO_PS4_TOOLCHAIN}/include/c++/v1${PSR_QUOTE}")

string(JOIN " " OO_PS4_LINK_OPTIONS
    -m elf_x86_64
    -pie
    --script "${OO_PS4_TOOLCHAIN}/link.x"
    --eh-frame-hdr
    "-L${OO_PS4_TOOLCHAIN}/lib")
set(CMAKE_C_LINK_EXECUTABLE
    "\"${OO_PS4_LLD}\" <OBJECTS> -o <TARGET> ${OO_PS4_LINK_OPTIONS} <LINK_LIBRARIES>")
set(CMAKE_CXX_LINK_EXECUTABLE
    "\"${OO_PS4_LLD}\" <OBJECTS> -o <TARGET> ${OO_PS4_LINK_OPTIONS} <LINK_LIBRARIES>")

set(CMAKE_FIND_ROOT_PATH "${OO_PS4_TOOLCHAIN}")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)
