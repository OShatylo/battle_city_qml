cmake_minimum_required(VERSION 3.16)

project(battle_city
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS
    Core
    Gui
    Qml
    Quick
    Multimedia
)

qt_standard_project_setup()

qt_add_executable(${PROJECT_NAME}
    src/main.cpp
    src/shape.cpp
    include/shape.hpp
    src/game.cpp
    include/game.hpp
    include/enums/direction.hpp
    include/enums/shapetype.hpp
    qml.qrc
)

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Qml
    Qt6::Quick
    Qt6::Multimedia
)

#option(BUILD_TESTING "Build tests" OFF)
#include(CTest)
#if(BUILD_TESTING)
#    find_package(Qt6 REQUIRED COMPONENTS Test)
#    qt_add_executable(test_name
#    
#    )
#    target_include_directories(game_collision_test PRIVATE include)
#    target_link_libraries(game_collision_test PRIVATE Qt6::Core Qt6::Gui Qt6::Qml Qt6::Test)
#    add_test(NAME game_collision COMMAND game_collision_test)
#endif()
