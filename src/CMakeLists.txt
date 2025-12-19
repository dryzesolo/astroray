cmake_minimum_required(VERSION 3.10)

include_directories(
    ${CMAKE_SOURCE_DIR}/Graph_lib
)

add_executable(astroray_game
    main.cpp
    ship.cpp
    bullet.cpp
    asteroid.cpp
    ${CMAKE_SOURCE_DIR}/Graph_lib/Graph.cpp
    ${CMAKE_SOURCE_DIR}/Graph_lib/GUI.cpp
    ${CMAKE_SOURCE_DIR}/Graph_lib/Window.cpp
)


find_package(FLTK REQUIRED)
target_link_libraries(astroray_game ${FLTK_LIBRARIES})

set_target_properties(astroray_game PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)
