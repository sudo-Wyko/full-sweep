cmake_minimum_required(VERSION 4.0)
project("fs" LANGUAGES CXX)

set((CMAKE_CXX_STANDARD 17))
set((CMAKE_CXX_STANDARD_REQUIRED ON))

find_package(raylib 4.0 REQUIRED)

add_executable(${PROJECT_NAME}
    src/main.cpp
    Game/game.cpp
    Card/card.cpp
    Grid/grid.cpp
    CardAtlas/cardatlas.cpp
    Solver/solver.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE raylib)
