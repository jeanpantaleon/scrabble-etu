#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"
#include "etat.hpp"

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

  printf("Chargement de tous les spots valables pour être étudiés\n");

  std::vector<position> spots_valides;

  for (int i = 0; i < 15; i++)
  for (int j = 0; j < 15; j++)
  {
    if(b(i, j).letter == 0) {
      Spot s = b(i, j);
      if(i != 14 && b(i+1,j).letter != 0) {
        spots_valides.push_back(position(i,j));
        continue;
      }
      if(i != 0 && b(i-1,j).letter != 0) {
        spots_valides.push_back(position(i,j));
        continue;
      }
      if(j != 14 && b(i,j+1).letter != 0) {
        spots_valides.push_back(position(i,j));
        continue;
      }
      if(j != 0 && b(i,j-1).letter != 0) {
        spots_valides.push_back(position(i,j));
        continue;
      }
    }
  }

  printf("Spots chargés : %d\n", spots_valides.size());

  gaddag g = gaddag();
  g.chargerDict("./data/dico.txt");

  joueur j = joueur();


  std::cout << spots_valides.size() << std::endl;

  std::vector<etat> pile_etat = {};
  std::vector<etat> etats_finaux = {};

  etat etat_init;
  etat_init.case_jouée = position(0,0);
  etat_init.lettres_jouées = {};
  etat_init.lettre_a_jouer = j.chevalet;
  etat_init.noeud_courant = g.racine;

  pile_etat.push_back(etat_init);

  for(int i = 0; i < spots_valides.size(); i++) {

  }

  sac_lettres s = sac_lettres();
  
  /* std::cout << g.rechercher("ABRICOTIER") << std::endl;
  std::cout << g.rechercher("ABRICOT") << std::endl;
  std::cout << g.rechercher("RBA+ICOT") << std::endl;
  std::cout << g.rechercher("BLOUBIBOULGA") << std::endl;
  std::cout << g.rechercher("CACA") << std::endl; */
  
  return 0 ;
}
