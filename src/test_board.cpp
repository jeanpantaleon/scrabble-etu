#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"

#include <iostream>
#include <sstream>

int main() {
  Board b ;

  std::cout << b << std::endl ;

  std::stringstream ss ;
  ss << "..............." << std::endl ;
  ss << "..............." << std::endl ;
  ss << "..............." << std::endl ;
  ss << "..............." << std::endl ;
  ss << "..............." << std::endl ;
  ss << "..............." << std::endl ;
  ss << "..............." << std::endl ;
  ss << "....PROJET....." << std::endl ;
  ss << ".......O......." << std::endl ;
  ss << ".......U......." << std::endl ;
  ss << ".......E......." << std::endl ;
  ss << ".......U......." << std::endl ;
  ss << ".....SCRABBLE.." << std::endl ;
  ss << "..............." << std::endl ;
  ss << "..............." << std::endl ;

  b.load(ss) ;

  std::cout << b << std::endl ;

  sac_lettres s = sac_lettres();

  s.shuffle();  
  std::cout << s << std::endl;

  gaddag g = gaddag();

  g.chargerDict("./data/dico.txt");
  
  std::cout << g.rechercher("ABRICOTIER") << std::endl;
  std::cout << g.rechercher("ABRICOT") << std::endl;
  std::cout << g.rechercher("BLOUBIBOULGA") << std::endl;
  std::cout << g.rechercher("CACA") << std::endl;
  
  return 0 ;
}
