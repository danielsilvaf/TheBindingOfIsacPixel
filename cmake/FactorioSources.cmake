include_guard(GLOBAL)

set(FACTORIO_HOST_SOURCES
    src/main.cpp
    src/support/logger.cpp
)

set(FACTORIO_GAME_LIB_SOURCES
    src/game.cpp
    src/support/config.cpp
    src/support/logger.cpp
    src/support/renderer.cpp
    src/map/map.cpp
    src/map/mapGen.cpp
    src/hero/hero.cpp
    src/map/roomDesign.cpp
    src/support/support.cpp
)

set(FACTORIO_ALL_SOURCES
    ${FACTORIO_HOST_SOURCES}
    ${FACTORIO_GAME_LIB_SOURCES}
)
