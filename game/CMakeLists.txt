cmake_minimum_required(VERSION 3.18)
project(poolrad_linux LANGUAGES C)

option(POOLRAD_SDL2 "Build the interactive SDL2 player as well as headless" ON)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(root "${CMAKE_CURRENT_SOURCE_DIR}/..")
set(runtime "${root}/src/game")

# Only the native runtime. Other files in these directories may be research
# units, tests or alternative implementations with overlapping symbols.
set(runtime_sources
    combat/actions.c
    combat/aftermath.c
    combat/aim.c
    combat/attack.c
    combat/battle.c
    combat/damage.c
    combat/facing.c
    combat/menu.c
    combat/movement.c
    combat/placement.c
    combat/sight.c
    combat/slots.c
    combat/stats.c
    combat/tactics.c
    combat/targets.c
    combat/terrain.c
    combat/walls.c
    common/bridge.c
    common/combat_state.c
    common/game_texts.c
    common/state.c
    display/battle.c
    display/bitmap.c
    display/blit.c
    display/camp.c
    display/combatmap.c
    display/flight.c
    display/frames.c
    display/keys.c
    display/lists.c
    display/map.c
    display/menus.c
    display/messages.c
    display/party.c
    display/pixels.c
    display/portraits.c
    display/prompts.c
    display/scenes.c
    display/sheet.c
    display/strings.c
    display/text.c
    display/tiles.c
    display/video.c
    display/walls.c
    economy/money.c
    economy/pool.c
    economy/shop.c
    economy/temple.c
    economy/treasure.c
    encounters/display.c
    encounters/effects.c
    encounters/encounter.c
    encounters/flow.c
    encounters/monsters.c
    encounters/party.c
    encounters/prompts.c
    encounters/script.c
    encounters/state.c
    encounters/values.c
    encounters/variables.c
    encounters/word_slots.c
    map/directions.c
    map/doors.c
    map/geometry.c
    map/movement.c
    map/state.c
    party/camp.c
    party/character.c
    party/checks.c
    party/creation_state.c
    party/equipment.c
    party/inventory.c
    party/load.c
    party/loot.c
    party/order.c
    party/rest.c
    party/roster.c
    party/stats.c
    platform/channels.c
    platform/files.c
    platform/input.c
    platform/runtime.c
    platform/sound.c
    platform/startup.c
    platform/video.c
    save/save.c
    save/world.c
    shared/ecl.c
    shared/gameplay.c
    shared/records.c
    shared/saves.c
    shared/shared.c
    spells/area.c
    spells/attributes.c
    spells/avoidance.c
    spells/blessing.c
    spells/casting.c
    spells/checks.c
    spells/choices.c
    spells/control.c
    spells/damage.c
    spells/disease.c
    spells/dispatch.c
    spells/drain.c
    spells/effects.c
    spells/evasion.c
    spells/handlers.c
    spells/healing.c
    spells/items.c
    spells/notices.c
    spells/paralysis.c
    spells/poison.c
    spells/recovery.c
    spells/resistance.c
    spells/speed.c
    spells/spellbook.c
    spells/state.c
    spells/strength.c
    spells/study.c
    spells/target_picker.c
    spells/triggers.c
    spells/wards.c
)
list(TRANSFORM runtime_sources PREPEND "${runtime}/")
foreach(source IN LISTS runtime_sources)
    if(NOT EXISTS "${source}")
        message(FATAL_ERROR "Incomplete native runtime: missing ${source}")
    endif()
endforeach()

# Keep the game's normal archive semantics: the linker selects referenced units.
add_library(game_runtime STATIC ${runtime_sources})
set_target_properties(game_runtime PROPERTIES OUTPUT_NAME poolrad)
target_include_directories(game_runtime PRIVATE "${runtime}/include")

add_library(game_device OBJECT
    src/core.c
    src/device_files.c
    src/device_input_time.c
    src/device_runtime.c
    src/device_sound.c
    src/device_tables.c
    src/device_video.c
    src/r1_save_io.c
    src/r1_tables.c
    "${root}/src/platform/headless.c"
    "${root}/src/platform/input_map.c"
)
target_include_directories(game_device PUBLIC
    "${runtime}/include" "${runtime}" "${runtime}/common"
    "${root}/include" "${root}/src/platform"
)

add_executable(poolrad-headless src/main.c)
target_link_libraries(poolrad-headless PRIVATE game_device game_runtime)

if(POOLRAD_SDL2)
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2>=2.0.12)
    add_executable(poolrad
        src/main.c
        "${root}/src/platform/sdl/sdl_audio.c"
        "${root}/src/platform/sdl/sdl_pad.c"
    )
    target_include_directories(poolrad PRIVATE "${root}/src/platform/sdl")
    target_compile_definitions(poolrad PRIVATE PR_USE_SDL2=1 POOLRAD_BUILD_VERSION="Linux")
    target_link_libraries(poolrad PRIVATE game_device game_runtime PkgConfig::SDL2)
endif()
