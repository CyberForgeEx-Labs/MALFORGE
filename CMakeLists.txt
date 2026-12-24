cmake_minimum_required(VERSION 3.16)

project(MALFORGE C)

# Every sample is a standalone Windows console program with its own main().
# We build one executable per source file so they can be built and run
# independently on Windows with either MSVC or MinGW-w64.

if(NOT WIN32)
    message(FATAL_ERROR "MALFORGE samples target Windows only.")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/W3 /D_CRT_SECURE_NO_WARNINGS)
else()
    add_compile_options(-Wall -Wno-unknown-pragmas)
endif()

if(MINGW)
    # Legacy MinGW.org (GCC 6.3 from C:/MinGW) ships an older w32api without
    # <winternl.h> or several post-XP declarations/imports. The compatibility
    # header is a no-op on MinGW-w64/MSVC. __USE_MINGW_ANSI_STDIO makes the
    # C runtime's printf understand standard %llu/%zu length modifiers.
    add_compile_definitions(__USE_MINGW_ANSI_STDIO=1)
    add_compile_options(-include "${CMAKE_CURRENT_SOURCE_DIR}/compat/mingw_compat.h")
    include_directories(BEFORE "${CMAKE_CURRENT_SOURCE_DIR}/compat")
endif()

# Common system libraries used across the samples. Linking a library that a
# particular sample does not reference is harmless on Windows linkers.
set(MALFORGE_LIBS
    kernel32
    user32
    gdi32
    advapi32
    crypt32
    psapi
    shlwapi
    winmm
    ws2_32
    iphlpapi
    ole32
    oleaut32
    uuid
    rpcrt4
    netapi32
    mpr
    wininet
    ntdll
)

file(GLOB_RECURSE MALFORGE_SOURCES
    RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
)

# If the build tree lives inside the source tree (e.g. cmake -S . -B build), the
# recursive glob also picks up CMake's compiler-probe sources such as
# build/CMakeFiles/.../CMakeCCompilerId.c. Drop everything under the build dir.
file(RELATIVE_PATH _malforge_rel_bin "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_BINARY_DIR}")
if(NOT _malforge_rel_bin MATCHES "^\\.\\.")
    string(REGEX REPLACE "([][+.*?^$()])" "\\\\\\1" _malforge_rel_bin_re "${_malforge_rel_bin}")
    list(FILTER MALFORGE_SOURCES EXCLUDE REGEX "^${_malforge_rel_bin_re}(/|$)")
endif()

list(SORT MALFORGE_SOURCES)

set(_idx 0)
foreach(_src IN LISTS MALFORGE_SOURCES)
    math(EXPR _idx "${_idx} + 1")
    get_filename_component(_name "${_src}" NAME_WE)
    # Sanitise the target name: CMake target names may not contain spaces or
    # most punctuation. Prefix with the index to guarantee uniqueness.
    string(REGEX REPLACE "[^A-Za-z0-9_]" "_" _name_san "${_name}")
    set(_target "malforge_${_idx}_${_name_san}")

    add_executable(${_target} "${_src}")
    target_link_libraries(${_target} PRIVATE ${MALFORGE_LIBS})
    set_target_properties(${_target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
        OUTPUT_NAME "${_name_san}"
    )
endforeach()
