cmake_minimum_required (VERSION 3.15)
project ("firstgameproject")

# Добавьте источник в исполняемый файл этого проекта.
add_executable (firstgameproject "main.cpp" "player.h" "player.cpp" "map.h" "map.cpp" "monster.h" "monster.cpp" "chars.h" "chars.cpp" "ui.cpp" "ui.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET firstgameproject PROPERTY CXX_STANDARD 20)
endif()