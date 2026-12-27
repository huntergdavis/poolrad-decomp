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
