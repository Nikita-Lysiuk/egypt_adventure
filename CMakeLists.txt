cmake_minimum_required(VERSION 3.10)

project(EgyptAdventure)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include_directories(${CMAKE_SOURCE_DIR}/src)

if (EMSCRIPTEN)
    # The game relies on try/catch; Emscripten disables exception catching by default.
    add_compile_options(-fexceptions)
endif()

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_library(EgyptAdventureLib ${SOURCES}
        src/utils/EventManager.cpp
        src/utils/EventManager.hpp
        src/commands/InteractCommand.cpp
        src/commands/InteractCommand.hpp
        src/commands/InventoryCommand.cpp
        src/commands/InventoryCommand.hpp
        src/commands/AmuletsMenuCommand.cpp
        src/commands/AmuletsMenuCommand.hpp
        src/items/TutankhamunsCrown.cpp
        src/items/TutankhamunsCrown.hpp)

add_executable(EgyptAdventure src/main.cpp)
target_link_libraries(EgyptAdventure PRIVATE EgyptAdventureLib)

if (EMSCRIPTEN)
    # Browser build (EA-1): rendered by xterm.js, see web/.
    set_target_properties(EgyptAdventure PROPERTIES
        OUTPUT_NAME egypt_adventure
        RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/web/dist)
    target_link_options(EgyptAdventure PRIVATE
        -fexceptions
        -sASYNCIFY
        -sASYNCIFY_STACK_SIZE=1048576
        -sSTACK_SIZE=5MB
        -sALLOW_MEMORY_GROWTH=1
        -sMODULARIZE=1
        -sEXPORT_NAME=createEgyptAdventure
        -sENVIRONMENT=web
        -sEXIT_RUNTIME=1
        -sEXPORTED_RUNTIME_METHODS=FS
        --preload-file ${CMAKE_SOURCE_DIR}/assets/configs@/assets/configs)
else()
    add_executable(battle_test "test/battleTest.cpp"
            src/utils/BattleSystem.hpp)
    target_link_libraries(battle_test PRIVATE EgyptAdventureLib)

    add_executable(map_test "test/mapTest.cpp"
        src/map/MapGenerator.hpp)
    target_link_libraries(map_test PRIVATE EgyptAdventureLib)

    add_test(NAME MapTest COMMAND map_test)
    add_test(NAME BattleTest COMMAND battle_test)
endif()

if (WIN32)
    target_link_libraries(EgyptAdventureLib winmm)
endif()