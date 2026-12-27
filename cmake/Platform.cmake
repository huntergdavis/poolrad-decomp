# Platform interface (include/poolrad/platform.h): headless backend, demo core and test.
# No game code and no game data; see docs/integration/PLATFORM_API.md and src/platform/.
set(_poolrad_platform_warnings)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    set(_poolrad_platform_warnings -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow -Werror)
endif()

add_library(poolrad_platform_headless STATIC src/platform/headless.c)
target_include_directories(poolrad_platform_headless PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/platform)
target_compile_options(poolrad_platform_headless PRIVATE ${_poolrad_platform_warnings})

# Defines the pr_core_* symbols: never link it together with a real core.
add_library(poolrad_platform_demo_core STATIC src/platform/demo_core.c src/platform/input_map.c)
target_include_directories(poolrad_platform_demo_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(poolrad_platform_demo_core PRIVATE ${_poolrad_platform_warnings})

add_executable(poolrad_headless_demo src/platform/headless_demo_main.c)
target_link_libraries(poolrad_headless_demo PRIVATE poolrad_platform_headless poolrad_platform_demo_core)
target_compile_options(poolrad_headless_demo PRIVATE ${_poolrad_platform_warnings})

if(BUILD_TESTING)
    add_executable(poolrad_platform_api_contract_tests tests/platform/test_api_contract.c)
    target_include_directories(poolrad_platform_api_contract_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_compile_options(poolrad_platform_api_contract_tests PRIVATE ${_poolrad_platform_warnings})
    add_test(NAME poolrad_platform_api_contract_tests COMMAND poolrad_platform_api_contract_tests)
    find_package(Python3 COMPONENTS Interpreter QUIET)
    if(Python3_Interpreter_FOUND)
        add_test(NAME poolrad_platform_api_public_docs COMMAND ${Python3_EXECUTABLE}
            ${CMAKE_CURRENT_SOURCE_DIR}/tests/platform/test_api_public_docs.py)
    endif()

    add_executable(poolrad_platform_headless_review_tests tests/platform/test_headless_review.c)
    target_link_libraries(poolrad_platform_headless_review_tests PRIVATE
        poolrad_platform_headless poolrad_platform_demo_core)
    target_compile_options(poolrad_platform_headless_review_tests PRIVATE ${_poolrad_platform_warnings})
    foreach(case IN ITEMS deadline-reached deadline-wrap input-far default-pad configured-pad
                          parser-extra frame-pitch first-tone short-read short-write failed-close)
        add_test(NAME poolrad_platform_review_${case} COMMAND poolrad_platform_headless_review_tests ${case})
    endforeach()

    add_executable(poolrad_platform_headless_tests tests/platform/test_headless.c)
    target_link_libraries(poolrad_platform_headless_tests PRIVATE
        poolrad_platform_headless poolrad_platform_demo_core)
    target_compile_options(poolrad_platform_headless_tests PRIVATE ${_poolrad_platform_warnings})
    add_test(NAME poolrad_platform_headless_tests COMMAND poolrad_platform_headless_tests)
endif()

# SDL3 is the desktop/browser path. Keep SDL2 for Switch and desktop fallback.
# No SDL dependency is installed or fetched by the default build.
option(POOLRAD_PLATFORM_SDL3 "Build the SDL3 desktop/web adapter demo" OFF)
option(POOLRAD_PLATFORM_SDL "Build the SDL2 compatibility adapter demo" OFF)
option(POOLRAD_SDL3_EMSCRIPTEN_PORT "Opt in to Emscripten's SDL3 port" OFF)

set(_poolrad_sdl_host_sources src/platform/sdl/sdl_main.c src/platform/sdl/sdl_pad.c
    src/platform/sdl/sdl_audio.c)

function(poolrad_add_sdl_demo target)
    add_executable(${target} ${_poolrad_sdl_host_sources})
    target_link_libraries(${target} PRIVATE poolrad_platform_headless poolrad_platform_demo_core)
    target_compile_options(${target} PRIVATE ${_poolrad_platform_warnings})

    if(BUILD_TESTING AND UNIX AND NOT APPLE AND NOT CMAKE_CROSSCOMPILING)
        find_program(POOLRAD_XVFB_RUN xvfb-run)
        add_test(NAME ${target}_headless_parity
            COMMAND ${CMAKE_COMMAND} -DXVFB_RUN=${POOLRAD_XVFB_RUN}
                -DSDL_DEMO=$<TARGET_FILE:${target}>
                -DHEADLESS_DEMO=$<TARGET_FILE:poolrad_headless_demo>
                -DWORK_DIR=${CMAKE_CURRENT_BINARY_DIR}/${target}_parity
                -DSCRIPT=${CMAKE_CURRENT_SOURCE_DIR}/tests/platform/parity.script
                -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/platform/sdl_parity.cmake)
    endif()
endfunction()

function(poolrad_add_sdl_pad_test target library)
    if(BUILD_TESTING AND NOT CMAKE_CROSSCOMPILING)
        add_executable(${target} tests/platform/test_sdl_pads.c src/platform/sdl/sdl_pad.c)
        target_include_directories(${target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
            ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/sdl)
        target_link_libraries(${target} PRIVATE ${library})
        target_compile_options(${target} PRIVATE ${_poolrad_platform_warnings})
        if("${library}" STREQUAL "SDL3::SDL3")
            target_compile_definitions(${target} PRIVATE PR_USE_SDL3=1)
        endif()
        add_test(NAME ${target} COMMAND ${target})
        set_tests_properties(${target} PROPERTIES SKIP_RETURN_CODE 77)
    endif()
endfunction()

function(poolrad_add_sdl_native_tests version library)
    if(NOT BUILD_TESTING OR NOT UNIX OR APPLE OR CMAKE_CROSSCOMPILING)
        return()
    endif()
    set(host poolrad_sdl${version}_native_tests)
    set(pcm poolrad_sdl${version}_pcm_tests)
    add_executable(${host} tests/platform/test_sdl_native.c ${_poolrad_sdl_host_sources})
    target_link_libraries(${host} PRIVATE poolrad_platform_headless poolrad_platform_demo_core)
    target_compile_definitions(${host} PRIVATE PR_SDL_TEST_NATIVE=1)
    add_executable(${pcm} tests/platform/test_sdl_pcm.c src/platform/sdl/sdl_audio.c)
    foreach(target IN ITEMS ${host} ${pcm})
        target_include_directories(${target} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
            ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/sdl)
        target_link_libraries(${target} PRIVATE ${library})
        target_compile_options(${target} PRIVATE ${_poolrad_platform_warnings})
        if("${version}" STREQUAL "3")
            target_compile_definitions(${target} PRIVATE PR_USE_SDL3=1)
        endif()
    endforeach()

    add_test(NAME ${pcm} COMMAND ${pcm})
    set_tests_properties(${pcm} PROPERTIES TIMEOUT 10
        ENVIRONMENT "SDL_AUDIODRIVER=dummy;SDL_AUDIO_DRIVER=dummy")
    foreach(mode IN ITEMS dummy absent)
        if(mode STREQUAL "dummy")
            set(driver dummy)
        else()
            set(driver poolrad-intentionally-unavailable)
        endif()
        add_test(NAME ${host}_${mode} COMMAND ${host} --zoom 1
            --save ${CMAKE_CURRENT_BINARY_DIR}/${host}_${mode}_save)
        set_tests_properties(${host}_${mode} PROPERTIES TIMEOUT 10 ENVIRONMENT
            "SDL_VIDEODRIVER=dummy;SDL_VIDEO_DRIVER=dummy;SDL_RENDER_DRIVER=software;SDL_AUDIODRIVER=${driver};SDL_AUDIO_DRIVER=${driver};POOLRAD_TEST_AUDIO=${mode}")
    endforeach()
endfunction()

if(POOLRAD_PLATFORM_SDL3)
    poolrad_add_sdl_demo(poolrad_sdl3_demo)
    target_compile_definitions(poolrad_sdl3_demo PRIVATE PR_USE_SDL3=1)
    if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten" AND POOLRAD_SDL3_EMSCRIPTEN_PORT)
        target_compile_options(poolrad_sdl3_demo PRIVATE --use-port=sdl3)
        target_link_options(poolrad_sdl3_demo PRIVATE --use-port=sdl3)
    else()
        find_package(SDL3 3.2 CONFIG REQUIRED)
        target_link_libraries(poolrad_sdl3_demo PRIVATE SDL3::SDL3)
        poolrad_add_sdl_pad_test(poolrad_sdl3_pad_tests SDL3::SDL3)
        poolrad_add_sdl_native_tests(3 SDL3::SDL3)
    endif()
    if(CMAKE_SYSTEM_NAME STREQUAL "Emscripten")
        set_target_properties(poolrad_sdl3_demo PROPERTIES SUFFIX ".html")
    endif()
endif()

if(POOLRAD_PLATFORM_SDL)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(POOLRAD_SDL2 REQUIRED IMPORTED_TARGET sdl2>=2.0.12)
    poolrad_add_sdl_demo(poolrad_sdl_demo)
    target_link_libraries(poolrad_sdl_demo PRIVATE PkgConfig::POOLRAD_SDL2)
    poolrad_add_sdl_pad_test(poolrad_sdl2_pad_tests PkgConfig::POOLRAD_SDL2)
    poolrad_add_sdl_native_tests(2 PkgConfig::POOLRAD_SDL2)
endif()

option(POOLRAD_PLATFORM_LIBRETRO "Build the optional libretro platform demo core" OFF)
if(POOLRAD_PLATFORM_LIBRETRO)
    set(_poolrad_libretro_dir ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/libretro)
    add_library(poolrad_libretro MODULE
        src/platform/libretro/adapter.c src/platform/libretro/audio.c
        src/platform/libretro/files.c src/platform/libretro/input.c
        src/platform/demo_core.c src/platform/input_map.c)
    set_target_properties(poolrad_libretro PROPERTIES PREFIX "" C_VISIBILITY_PRESET hidden)
    target_include_directories(poolrad_libretro PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
    target_include_directories(poolrad_libretro SYSTEM PRIVATE ${_poolrad_libretro_dir})
    target_compile_options(poolrad_libretro PRIVATE ${_poolrad_platform_warnings})

    if(BUILD_TESTING AND UNIX AND NOT CMAKE_CROSSCOMPILING)
        add_executable(poolrad_libretro_frontend_tests tests/platform/test_libretro_frontend.c)
        target_link_libraries(poolrad_libretro_frontend_tests PRIVATE
            poolrad_platform_headless poolrad_platform_demo_core ${CMAKE_DL_LIBS})
        target_include_directories(poolrad_libretro_frontend_tests SYSTEM PRIVATE ${_poolrad_libretro_dir})
        target_compile_options(poolrad_libretro_frontend_tests PRIVATE ${_poolrad_platform_warnings})
        add_dependencies(poolrad_libretro_frontend_tests poolrad_libretro)
        add_test(NAME poolrad_libretro_frontend_parity COMMAND poolrad_libretro_frontend_tests
            $<TARGET_FILE:poolrad_libretro>
            ${CMAKE_CURRENT_SOURCE_DIR}/tests/platform/parity.script
            ${CMAKE_CURRENT_BINARY_DIR})
    endif()
endif()
