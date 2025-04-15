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
#include <fstream>

int tour = 0;

int main() {
  Board board ;
  Points p;

  /**
   * Changer ici pour rack et board
   */

  std::stringstream ss ;
  ss << "CAIEU......HIEZ..N........A.....N....BEAGLE...BOF.......O.....MARGOTERAI....JE....O...R.....E.C..U..........PUNTS...........M..E........V..U..L........I..L..L........E....AETITES...TRENDYS........S............................";
  board.load(ss) ;
  board.afficher();

  std::string rack = "QERFSAAE";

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
  JoueurAuto joueurAuto = JoueurAuto();

  joueurAuto.chevalet.clear();
  for (char c : rack) {
    if(c != '\0')
        joueurAuto.chevalet.push_back(p.charToLettre(c));
  }

  joueurAuto.afficherChevalet();

  printf("Joueur manuel\n");
  JoueurManuel joueurManuel = JoueurManuel();

  joueurAuto.jouer(board, gaddag);

  board.afficher();

  joueurAuto.piocher(sac_de_lettres);

  std::stringstream s_rack;
  for (Lettre c : joueurAuto.chevalet) {
    s_rack << c.caractere;
  }

    std::ofstream sortie("sortie.txt");
    if (sortie.is_open()) {
        sortie << "État final du plateau :\n";
        board.save(sortie);
        sortie << s_rack.str();
        sortie.close();
        std::cout << "État final du plateau écrit dans sortie.txt\n";
    } else {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier sortie.txt\n";
    }

    ss ;
    ss << "CAIEU......HIEZ..N........A.....N....BEAGLE...BOF.......O.....MARGOTERAI....JE....O...R.....E.C..U..........PUNTS...........M..E........V..U..L........I..L..L.FERAS..E....AETITES...TRENDYS........S............................";
    board.load(ss) ;
    //board.afficher();

  return 0;
}
