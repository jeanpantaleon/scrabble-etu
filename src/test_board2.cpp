#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "position.hpp"
#include "points.hpp"
#include "joueur_auto.hpp"

#include <iostream>
#include <sstream>

int main() {
  Board b ;
  Points p;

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

  std::vector<Position> spots_valides;

  for (int y = 0; y < 15; y++)
  {
    for (int x = 0; x < 15; x++)
    {
      if(b(y, x).letter == 0)
      {
        if(b(y, x + 1).letter != 0 && x < 14)
        {
          spots_valides.push_back(Position(x,y));
        }
        else if(b(y, x - 1).letter != 0 && x > 0)
        {
          spots_valides.push_back(Position(x,y));
        }
        else if(b(y + 1, x).letter != 0 && y < 14)
        {
          spots_valides.push_back(Position(x,y));
        }
        else if(b(y - 1, x).letter != 0 && y > 0)
        {
          spots_valides.push_back(Position(x,y));
        }
      }
    }
  }
  

  printf("Spots chargés : %d\n", (int) spots_valides.size());

  Gaddag g = Gaddag();
  g.chargerDict("./data/dico.txt");

  printf("Dictionnaire chargé.\n");

  printf("Création du sac de lettre\n");
  SacDeLettres s = SacDeLettres();

  printf("Création du joueur.\n");
  JoueurAuto j = JoueurAuto();
  j.piocher(s);

  for(int i = 0; i < j.chevalet.size(); i++) {
    Noeud * prochain_noeud = g.recherche_char(j.chevalet[i].caractere, g.racine);
    if(prochain_noeud == nullptr) continue;
    printf(&(prochain_noeud)->valeur);
  }

  std::cout << std::endl;

  std::vector<Etat> pile_etat = {};
  std::vector<Etat> etats_finaux = {};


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
 int n = 16;
  Etat etat_init;
  etat_init.case_jouee = spots_valides[n];
  etat_init.spot_initial = etat_init.case_jouee;
  etat_init.lettres_jouees = {};
  etat_init.lettres_restantes = j.chevalet;
  etat_init.noeud_courant = g.racine;

  pile_etat.push_back(etat_init);

  Spot sp;
  Etat etat_courant;
  Etat nouvelle_etat;
  Noeud * noeud_tmp_gaddag;



  while (pile_etat.size() > 0)
  {
    etat_courant = pile_etat.back();
    pile_etat.pop_back();
    nouvelle_etat = etat_courant;
    sp = b(etat_courant.case_jouee.y, etat_courant.case_jouee.x);

    if(etat_courant.est_terminal())
    {
      etats_finaux.push_back(etat_courant);
    }

    if(sp.letter != 0)
    {
      noeud_tmp_gaddag = g.recherche_char(sp.letter, nouvelle_etat.noeud_courant);
      if(noeud_tmp_gaddag)
      {
        nouvelle_etat.lettres_jouees.push_back(sp.letter);
        nouvelle_etat.noeud_courant = noeud_tmp_gaddag;
        nouvelle_etat.avance();
        nouvelle_etat.points += sp.bonus.apply_letter(p.charToLettre(sp.letter).points);
        pile_etat.push_back(nouvelle_etat);
      }
    }
    else
    {
      noeud_tmp_gaddag = g.recherche_char('+', nouvelle_etat.noeud_courant);
      if(noeud_tmp_gaddag)
      {
        nouvelle_etat.lettres_jouees.push_back('+');
        nouvelle_etat.noeud_courant = noeud_tmp_gaddag;
        nouvelle_etat.case_jouee = nouvelle_etat.spot_initial;
        nouvelle_etat.invert = true;
        pile_etat.push_back(nouvelle_etat);
        nouvelle_etat = etat_courant;
      }
      for (int i = 0; i < etat_courant.lettres_restantes.size(); i++)
      {
        noeud_tmp_gaddag = g.recherche_char(etat_courant.lettres_restantes[i].caractere, nouvelle_etat.noeud_courant);
        if(noeud_tmp_gaddag)
        {
          nouvelle_etat.lettres_jouees.push_back(etat_courant.lettres_restantes[i].caractere);
          nouvelle_etat.noeud_courant = noeud_tmp_gaddag;
          nouvelle_etat.avance();
          nouvelle_etat.points += sp.bonus.apply_letter(etat_courant.lettres_restantes[i].points);
          nouvelle_etat.lettres_restantes.erase(nouvelle_etat.lettres_restantes.begin()+i);
          pile_etat.push_back(nouvelle_etat);
          nouvelle_etat = etat_courant;
        }
      }
    }
  }

  Etat meilleur;
  
  for(int i = 0; i < etats_finaux.size(); i++)
  {
    for(int j = 0; j < etats_finaux[i].lettres_jouees.size(); j++)
    {
      std::cout << etats_finaux[i].lettres_jouees[j];
    }
    if(meilleur.points < etats_finaux[i].points)
      meilleur = etats_finaux[i];
  }

  printf("Le meilleur coup va rapporter %d points\n", meilleur.points);

  bool plusse = false;
  int pos = 0;
  for(int i = 0; i < meilleur.lettres_jouees.size(); i++)
  {
    if(plusse) {
      b(meilleur.spot_initial.y, meilleur.spot_initial.x + (i - pos )).letter = meilleur.lettres_jouees[i];
    } else {
      if(meilleur.lettres_jouees[i] == '+') {
        plusse = true;
        pos = i;
      } else 
        b(meilleur.spot_initial.y, meilleur.spot_initial.x - i ).letter = meilleur.lettres_jouees[i];
    }
  }

  std::cout << b;

  // std::cout << b;
  std::cout << spots_valides[n].x << " " << spots_valides[n].y << " : " << int(b(spots_valides[n].y, spots_valides[n].x).bonus.letter_factor) << std::endl;

  return 0;
}
