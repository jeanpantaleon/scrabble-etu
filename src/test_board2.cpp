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

  for (int y = 0; y < 15; y++)
  {
    for (int x = 0; x < 15; x++)
    {
      if(b(y, x).letter == 0)
      {
        if(b(y, x + 1).letter != 0 && x < 14)
        {
          spots_valides.push_back(position(x,y));
        }
        else if(b(y, x - 1).letter != 0 && x > 0)
        {
          spots_valides.push_back(position(x,y));
        }
        else if(b(y + 1, x).letter != 0 && y < 14)
        {
          spots_valides.push_back(position(x,y));
        }
        else if(b(y - 1, x).letter != 0 && y > 0)
        {
          spots_valides.push_back(position(x,y));
        }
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
 int n = 16;
  etat etat_init;
  etat_init.case_jouée = spots_valides[n];
  etat_init.spot_init = etat_init.case_jouée;
  etat_init.lettres_jouées = {};
  etat_init.lettre_a_jouer = j.chevalet;
  etat_init.noeud_courant = g.racine;

  pile_etat.push_back(etat_init);

  Spot sp;
  etat etat_courant;
  etat nouvelle_etat;
  noeud * noeud_tmp_gaddag;

  while (pile_etat.size() > 0)
  {
    etat_courant = pile_etat.back();
    pile_etat.pop_back();
    nouvelle_etat = etat_courant;
    sp = b(etat_courant.case_jouée.y, etat_courant.case_jouée.x);

    if(etat_courant.estValide())
    {
      etats_finaux.push_back(etat_courant);
    }

    if(sp.letter != 0)
    {
      noeud_tmp_gaddag = g.recherche_char(sp.letter, nouvelle_etat.noeud_courant);
      if(noeud_tmp_gaddag)
      {
        nouvelle_etat.lettres_jouées.push_back(sp.letter);
        nouvelle_etat.noeud_courant = noeud_tmp_gaddag;
        nouvelle_etat.avance();
        nouvelle_etat.point += sp.bonus.apply_letter(p.charToLettre(sp.letter).points);
        pile_etat.push_back(nouvelle_etat);
      }
    }
    else
    {
      noeud_tmp_gaddag = g.recherche_char('+', nouvelle_etat.noeud_courant);
      if(noeud_tmp_gaddag)
      {
        nouvelle_etat.lettres_jouées.push_back('+');
        nouvelle_etat.noeud_courant = noeud_tmp_gaddag;
        nouvelle_etat.case_jouée = nouvelle_etat.spot_init;
        nouvelle_etat.invert = true;
        pile_etat.push_back(nouvelle_etat);
        nouvelle_etat = etat_courant;
      }
      for (int i = 0; i < etat_courant.lettre_a_jouer.size(); i++)
      {
        noeud_tmp_gaddag = g.recherche_char(etat_courant.lettre_a_jouer[i].caractere, nouvelle_etat.noeud_courant);
        if(noeud_tmp_gaddag)
        {
          nouvelle_etat.lettres_jouées.push_back(etat_courant.lettre_a_jouer[i].caractere);
          nouvelle_etat.noeud_courant = noeud_tmp_gaddag;
          nouvelle_etat.avance();
          nouvelle_etat.point += sp.bonus.apply_letter(etat_courant.lettre_a_jouer[i].points);
          nouvelle_etat.lettre_a_jouer.erase(nouvelle_etat.lettre_a_jouer.begin()+i);
          pile_etat.push_back(nouvelle_etat);
          nouvelle_etat = etat_courant;
        }
      }
    }
  }

  etat meilleur;
  
  for(int i = 0; i < etats_finaux.size(); i++)
  {
    for(int j = 0; j < etats_finaux[i].lettres_jouées.size(); j++)
    {
      std::cout << etats_finaux[i].lettres_jouées[j];
    }
    if(meilleur.point < etats_finaux[i].point)
      meilleur = etats_finaux[i];
  }

  printf("Le meilleur coup va rapporter %d points\n", meilleur.point);

  bool plusse = false;
  int pos = 0;
  for(int i = 0; i < meilleur.lettres_jouées.size(); i++)
  {
    if(plusse) {
      b(meilleur.spot_init.y, meilleur.spot_init.x + (i - pos )).letter = meilleur.lettres_jouées[i];
    } else {
      if(meilleur.lettres_jouées[i] == '+') {
        plusse = true;
        pos = i;
      } else 
        b(meilleur.spot_init.y, meilleur.spot_init.x - i ).letter = meilleur.lettres_jouées[i];
    }
  }

  std::cout << b;

  // std::cout << b;
  std::cout << spots_valides[n].x << " " << spots_valides[n].y << " : " << int(b(spots_valides[n].y, spots_valides[n].x).bonus.letter_factor);

  std::cout << g.rechercher("B+ATEAU");

  return 0;
}
