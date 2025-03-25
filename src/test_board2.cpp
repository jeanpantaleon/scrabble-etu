#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "position.hpp"
#include "points.hpp"

#include <iostream>
#include <sstream>

int main() {
  Board b ;
  points p;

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

  printf("Dictionnaire chargé.\n");

  printf("Création du sac de lettre\n");
  sac_lettres s = sac_lettres();

  printf("Création du joueur.\n");
  joueur j = joueur();
  j.piocher(s);

  for(int i = 0; i < j.chevalet.size(); i++) {
    noeud * prochain_noeud = g.recherche_char(j.chevalet[i].caractere, g.racine);
    if(prochain_noeud == nullptr) continue;
    printf(&(prochain_noeud)->val);
  }

  std::cout << std::endl;

  std::vector<etat> pile_etat = {};
  std::vector<etat> etats_finaux = {};


  /**
   * Attention aux mots croisés (vertical et horizontal)
  */

  /**
   * à rajouter dans la structure
   * Rajouter direction (horizontale / verticale)
   * Rajouter check bool si le plus a été joué
   * spot init = point de départ de la recherche
  */

  /**
   * Si la case n'est pas vide, on vérifie s'il y a un noeud suivant qui a la lettre de la case : 
   * - On avance dans l'arbre et on sauvegarde l'état
   * Si la case est vide
   * - et qu'on a un noeud +, on revient au point de départ
   * - On joue une lettre (checker si noeud dsans gaddag et so oui 
   *   retirer du chevalet de l'état, avancée dans le gaddag et 
   *   dans l'espace du tableau)
  */

  /**
    * Si l'état est final
  */
  etat etat_init;
  etat_init.case_jouée = spots_valides[11];
  etat_init.spot_init = etat_init.case_jouée;
  etat_init.lettres_jouées = {};
  etat_init.lettre_a_jouer = j.chevalet;
  etat_init.noeud_courant = g.racine;

  pile_etat.push_back(etat_init);

  etat etat_courant;
  etat etat_temp;
  

  while (pile_etat.size() > 0)
  {
    etat_courant = pile_etat.back();
    pile_etat.pop_back();

    Spot sp = b(etat_courant.case_jouée.x, etat_courant.case_jouée.y);
    
    if(etat_courant.estValide())
    {
      etats_finaux.push_back(etat_courant);
    }

    etat_temp = etat_courant;
    if(sp.letter != 0)
    {
      if(etat_temp.dansDico(g, p.charToLettre(sp.letter), sp.bonus))
      {
        pile_etat.push_back(etat_temp);
        etat_temp = etat_courant;
      }
    }
    else
    {
      if(etat_temp.dansDico(g, lettre('+', 0), Bonus(1,1)))
      {
        pile_etat.push_back(etat_temp);
        etat_temp = etat_courant;
      }
      for(int i = 0; i < etat_courant.lettre_a_jouer.size(); i++)
      {
        if(etat_temp.dansDico(g,j.chevalet[i], sp.bonus))
        {
          pile_etat.push_back(etat_temp);
          etat_temp = etat_courant;
        }
      }
    }
  }
  
  for(int i = 0; i < etats_finaux.size(); i++)
  {
    for(int j = 0; j < etats_finaux[i].lettres_jouées.size(); j++)
    {
      std::cout << etats_finaux[i].lettres_jouées[j];
    }
    std::cout << " : " << etats_finaux[i].point << std::endl;
  }

  // std::cout << b;

  return 0 ;
}
