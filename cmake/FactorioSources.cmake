include_guard(GLOBAL)

set(FACTORIO_HOST_SOURCES
    src/main.cpp
    src/support/logger.cpp
    src/support/profiler.cpp
)

set(FACTORIO_GAME_LIB_SOURCES
    src/game.cpp
    src/support/config.cpp
    src/support/logger.cpp
    src/support/renderer.cpp
    src/floor/floor.cpp
    src/floor/room.cpp
    src/floor/floorGen.cpp
    src/hero/hero.cpp
    src/floor/roomDesign.cpp
    src/enemies/enemies.cpp
    src/enemies/pathFinding/pathFinding.cpp
    src/support/support.cpp
    src/support/profiler.cpp
)

set(FACTORIO_ALL_SOURCES
    ${FACTORIO_HOST_SOURCES}
    ${FACTORIO_GAME_LIB_SOURCES}
)
