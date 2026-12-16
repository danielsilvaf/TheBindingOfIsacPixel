cmake_minimum_required(VERSION 3.11)
project(Factorio LANGUAGES CXX)

# Set CMake policy to handle version compatibility
if(POLICY CMP0077)
    cmake_policy(SET CMP0077 NEW)
endif()

# Force Debug build type
set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)

# Set C++ standard (C++20 for designated initializers and modern helpers)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# CMake compiler/debug flags module
include(cmake/FactorioCMakeFlags.cmake)

message(STATUS "Building Factorio in Debug mode with debug symbols")

# Set output directories
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Check if raylib submodule exists
if(EXISTS "${CMAKE_SOURCE_DIR}/lib/raylib/CMakeLists.txt")
    message(STATUS "Using raylib submodule")

    # Set raylib options
    set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
    # Required for hot-reload architecture: host and game DLL must share one raylib state
    set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)

    # Suppress warnings from raylib compilation
    set(CMAKE_POLICY_DEFAULT_CMP0077 NEW)
    if(NOT MSVC)
        # For GCC/Clang: suppress raylib warnings
        set(raylib_COMPILE_FLAGS "-w")  # Suppress all warnings for raylib
    endif()

    # Platform-specific raylib configuration
    if(WIN32)
        # For Windows - ensure console application
        set(SUPPORT_WINMM_DEFAULT ON CACHE BOOL "" FORCE)
    elseif(UNIX AND NOT APPLE)
        # For Linux/WSL - build raylib with minimal dependencies
        set(CUSTOMIZE_BUILD ON CACHE BOOL "" FORCE)
        set(USE_EXTERNAL_GLFW OFF CACHE BOOL "" FORCE)
    endif()

    # Add raylib subdirectory
    add_subdirectory(lib/raylib)

    # Suppress warnings from raylib target
    if(TARGET raylib AND NOT MSVC)
        target_compile_options(raylib PRIVATE -w)
        set_target_properties(raylib PROPERTIES COMPILE_FLAGS "-w")
    endif()

else()
    # Fallback to system-installed raylib
    message(STATUS "Raylib submodule not found. Looking for system-installed raylib...")
    find_package(raylib REQUIRED)
    if(NOT raylib_FOUND)
        message(FATAL_ERROR "Raylib not found! Please run: git submodule update --init --recursive")
    endif()
endif()

# Project target configuration modules
include(cmake/FactorioSources.cmake)
include(cmake/FactorioIncludes.cmake)
include(cmake/FactorioCMakeFlags.cmake)

# Hot-reload game library
add_library(FactorioGame SHARED ${FACTORIO_GAME_LIB_SOURCES})
target_compile_definitions(FactorioGame PRIVATE FACTORIO_GAME_DLL)
target_include_directories(FactorioGame PRIVATE ${FACTORIO_INCLUDE_DIRS})
target_link_libraries(FactorioGame raylib)

if(MINGW)
    # Bundle MinGW runtimes so the hot-reload DLL works outside MSYS2 shells.
    target_link_options(FactorioGame PRIVATE -static-libgcc)

    get_filename_component(MINGW_BIN_DIR "${CMAKE_CXX_COMPILER}" DIRECTORY)
    set(FACTORIO_MINGW_RUNTIME_DLLS
        libwinpthread-1.dll
        libgcc_s_seh-1.dll
        libstdc++-6.dll
    )

    foreach(runtime_dll IN LISTS FACTORIO_MINGW_RUNTIME_DLLS)
        set(runtime_src "${MINGW_BIN_DIR}/${runtime_dll}")
        if(EXISTS "${runtime_src}")
            add_custom_command(TARGET FactorioGame POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${runtime_src}"
                    "$<TARGET_FILE_DIR:FactorioGame>/${runtime_dll}"
                VERBATIM
            )
        endif()
    endforeach()
endif()

add_custom_command(TARGET FactorioGame POST_BUILD
    COMMAND ${CMAKE_COMMAND}
        -DINPUT_DLL=$<TARGET_FILE:FactorioGame>
        -P ${CMAKE_SOURCE_DIR}/cmake/GameLibPostBuild.cmake
    VERBATIM
)

# Host executable (loads FactorioGame at runtime)
add_executable(Factorio ${FACTORIO_HOST_SOURCES})
target_include_directories(Factorio PRIVATE ${FACTORIO_INCLUDE_DIRS})
target_link_libraries(Factorio raylib)

if(MINGW)
    foreach(runtime_dll IN LISTS FACTORIO_MINGW_RUNTIME_DLLS)
        set(runtime_src "${MINGW_BIN_DIR}/${runtime_dll}")
        if(EXISTS "${runtime_src}")
            add_custom_command(TARGET Factorio POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    "${runtime_src}"
                    "$<TARGET_FILE_DIR:Factorio>/${runtime_dll}"
                VERBATIM
            )
        endif()
    endforeach()
endif()

if(WIN32)
    set_target_properties(FactorioGame PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    target_link_libraries(Factorio winmm)
    target_link_libraries(FactorioGame winmm)
endif()

message(STATUS "Configured to build:")
message(STATUS "  - Factorio (host executable)")
message(STATUS "  - FactorioGame (hot-reload library)")
message(STATUS "Binaries will be placed in: ${CMAKE_BINARY_DIR}/bin")

include(CTest)
if(BUILD_TESTING)
    set(FACTORIO_TEST_SOURCES ${FACTORIO_GAME_LIB_SOURCES})
    list(REMOVE_ITEM FACTORIO_TEST_SOURCES src/game.cpp)
    add_executable(EnemyTest tests/enemy_test.cpp ${FACTORIO_TEST_SOURCES})
    target_include_directories(EnemyTest PRIVATE ${FACTORIO_INCLUDE_DIRS})
    target_link_libraries(EnemyTest PRIVATE raylib)
    add_test(NAME EnemyTest COMMAND EnemyTest)
endif()
