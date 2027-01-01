# ac1 - ReXGlue Recompiled Project
#
# SDK boilerplate lives in generated/rexglue.cmake.

cmake_minimum_required(VERSION 3.25)
project(ac1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(generated/rexglue.cmake)

# Sources
set(AC1_SOURCES
    src/main.cpp
)

if(WIN32)
    add_executable(ac1 WIN32 ${AC1_SOURCES})
else()
    add_executable(ac1 ${AC1_SOURCES})
endif()

if(REXGLUE_PLATFORM_SWITCH)
    rexglue_setup_target(ac1 GPU_PLUGINS xenos)
else()
    rexglue_setup_target(ac1)
endif()

# Enable SSSE3 for the x86-64 host runtime.
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    target_compile_options(rexcore PRIVATE -mssse3)
endif()

if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|AMD64|amd64)$")
    target_compile_options(rexaudio PRIVATE -mssse3)
endif()

# Nintendo Switch build
if(REXGLUE_PLATFORM_SWITCH)
    rexglue_switch_add_deko3d(ac1)

    set(AC1_NRO_ICON_ARGS "")
    if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/branding/icon.jpg")
        set(AC1_NRO_ICON_ARGS
            ICON "${CMAKE_CURRENT_SOURCE_DIR}/branding/icon.jpg")
    endif()

    rexglue_switch_add_nro(ac1
        NAME "AC1-NX"
        AUTHOR "themperr0r"
        VERSION "0.1.1"
        ${AC1_NRO_ICON_ARGS})
endif()

if(REXGLUE_PLATFORM_SWITCH)
    target_sources(ac1 PRIVATE
        src/gpu/ac1_graphics_system.cpp
        src/gpu/ac1_command_processor.cpp
    )
endif()

if(REXGLUE_PLATFORM_SWITCH)
    target_sources(ac1 PRIVATE
        src/gpu/translator/ac1_translator.cpp
    )

    target_include_directories(ac1 PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/xenos-translator
    )
endif()

# Optional autosave diagnostic instrumentation.
option(AC1_AUTOSAVE_PROBE "Enable autosave diagnostics" OFF)

if(AC1_AUTOSAVE_PROBE)
    set(PROBE_SOURCE
        "${CMAKE_CURRENT_SOURCE_DIR}/generated/default/ac1_recomp.161.cpp")

    set_property(SOURCE "${PROBE_SOURCE}"
        PROPERTY SKIP_PRECOMPILE_HEADERS ON)

    set_property(SOURCE "${PROBE_SOURCE}"
        APPEND PROPERTY COMPILE_OPTIONS
        "-include"
        "${CMAKE_CURRENT_SOURCE_DIR}/audit/autosave/probe.h")
endif()

option(AC1_CALLBACK_TRACE "Bounded callback lifetime trace" OFF)
if(AC1_CALLBACK_TRACE)
    if(NOT REXGLUE_PLATFORM_SWITCH OR AC1_AUTOSAVE_PROBE)
        message(FATAL_ERROR "Use Switch with AC1_AUTOSAVE_PROBE=OFF for this trace")
    endif()
    foreach(unit IN ITEMS 32 34 42 50 59 74 77 92 100 104 110 120 127 128 133 136 161 173 174 45)
        set(unit_path "${CMAKE_CURRENT_SOURCE_DIR}/generated/default/ac1_recomp.${unit}.cpp")
        set_property(SOURCE "${unit_path}" PROPERTY SKIP_PRECOMPILE_HEADERS ON)
        set_property(SOURCE "${unit_path}" APPEND PROPERTY COMPILE_OPTIONS
            "-include" "${CMAKE_CURRENT_SOURCE_DIR}/audit/callback_deep/probe.h")
    endforeach()
endif()
