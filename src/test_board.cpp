#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "position.hpp"
#include "points.hpp"
#include "joueur_auto.hpp"
#include "joueur_manuel.hpp"
#include "tas_binaire.tpp"

#include <iostream>
#include <sstream>

int tour = 0;

int main() {
  Board board ;
  Points p;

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

  // board.load(ss) ;

  std::cout << board << std::endl ;

  printf("Chargement de tous les spots valables pour être étudiés\n");

  std::vector<Position> spots_valides = board.list_Spots();


  printf("Spots chargés : %d\n", (int) spots_valides.size());

  printf("Chargement du dictionnaire...\n");
  Gaddag gaddag = Gaddag();
  gaddag.chargerDict("./data/dico.txt");
  printf("Dictionnaire chargé.\n");

  printf("Création du sac de lettre\n");
  SacDeLettres sac_de_lettres = SacDeLettres();

  printf("Création du joueur.\n");
  JoueurAuto joueurAuto = JoueurAuto(7, facile);
  JoueurAuto joueurAuto2 = JoueurAuto(7, facile);
  JoueurAuto joueurAuto3 = JoueurAuto(7, moyen);
  JoueurAuto joueurAuto4 = JoueurAuto(7, difficile);

  printf("Joueur manuel\n");
  JoueurManuel joueurManuel = JoueurManuel();

  std::vector<Joueur *> joueurs;
  joueurs.push_back(&joueurAuto);
  joueurs.push_back(&joueurAuto2);
  joueurs.push_back(&joueurAuto3);
  joueurs.push_back(&joueurAuto4);

  std::string entree;
  do {
    std::cout << "Rentrez la commande: ";
    std::cin >> entree;
    if(entree == "j" || entree == "jouer") {

      Joueur * joueur_actuel;
      while(sac_de_lettres.sac.size() > 0) {
        joueur_actuel = joueurs[tour % joueurs.size()];
        joueur_actuel->piocher(sac_de_lettres);
        bool coup_joue;
        do { 
          coup_joue = joueur_actuel->jouer(board, gaddag);
        } while (coup_joue != true);
        board.afficher();
        tour++;
      }
    } else if(entree == "help" || entree == "h") {
      printf("\nVoici les commandes disponible:\n");
      printf("- jouer (j): faire jouer un coup au robot\n");
      printf("- stop: arrêter le programme\n");
      printf("- show (sh): afficher la planche\n");
      printf("- help (h): affiche ce menu\n");
    } else if(entree == "show" || entree == "sh") {
      board.afficher();
    }
  } while(sac_de_lettres.sac.size() > 0 && (entree != "stop") && toutLeMondePeuxJouer(joueurs));

  return 0;
}
