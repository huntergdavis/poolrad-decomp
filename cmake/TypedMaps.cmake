option(POOLRAD_TYPED_MAPS "Use direct typed calls in the checked exploration route" OFF)
target_sources(poolrad_recovered PRIVATE src/game/map/map_route.c)
if(POOLRAD_TYPED_MAPS)
    target_compile_definitions(poolrad_recovered PRIVATE POOLRAD_TYPED_MAPS=1)
    target_sources(poolrad_recovered PRIVATE
        src/game/map/typed_geometry.c src/game/map/queries.c src/game/map/door_effects.c
        src/game/map/up_boundary.c src/game/map/pick_door.c src/game/map/wrapped_step.c
        src/game/map/exploration_keys.c src/game/map/movement_menu.c
        src/game/map/bound_door.c src/game/map/tile_step.c
        src/game/map/geometry_loader.c src/game/map/bash_scan.c
        src/game/map/party_step.c src/game/map/knock_slot.c)
endif()
