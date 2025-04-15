# Version minimale de CMake requise
cmake_minimum_required(VERSION 3.12)
project(scrabble)

# Sources
set(test_sources
  src/board.hpp
  src/board.cpp
  src/bonus.hpp
  src/bonus.cpp
  src/spot.hpp
  src/spot.cpp
  src/lettre.cpp
  src/lettre.hpp
  src/sac_lettres.cpp
  src/sac_lettres.hpp
  src/gaddag.cpp
  src/gaddag.hpp
  src/noeud.cpp
  src/noeud.hpp
  src/etat.hpp
  src/etat.cpp
  src/joueur.hpp
  src/joueur.cpp
  src/joueur_auto.hpp
  src/joueur_auto.cpp
  src/joueur_manuel.hpp
  src/joueur_manuel.cpp
  src/points.hpp
  src/tas_binaire.tpp
)

# Applications
add_executable(test_board ${test_sources} src/test_board.cpp)
add_executable(main_soutenance ${test_sources} src/main_soutenance.cpp)
add_executable(main ${test_sources} src/main.cpp)
add_executable(test_board2 ${test_sources} src/test_board2.cpp)

add_custom_target(run COMMAND ./test_board DEPENDS test_board)