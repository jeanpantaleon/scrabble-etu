#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "position.hpp"
#include "points.hpp"

#include <iostream>
#include <sstream>

/**
 * @brief Vérifie si un lettre à une position forme bien un mot
 * @param board Le board sur lequel on vérifie
 * @param gaddag Le gaddag depuis lequel on va vérifier les noeuds
 * @param position La position qu'on veut vérifier
 * @param lettre La lettre qu'on veut poser à vérifier
 * @param sens Sur quel sens on va vérifier
 * @warning Le sens_vertical est censé être le sens perpendiculaire au sens dans lequel on rajoute le mot
 */
bool position_correcte(Board board, Gaddag gaddag, Position position, char lettre, orientation sens)
{
	Position position_actuelle = position;
	Noeud* noeud_actuel = gaddag.racine;
  bool plus_passe = false;
  bool trouve = false;
  bool fini = false;
  
	Noeud* prochain_noeud;

  int compte = 0;

  char lettre_actuelle = lettre;

  while(!fini) {
    if(lettre_actuelle == 0)
    {
      if(plus_passe) {
        if(noeud_actuel->terminal || compte == 1){
          trouve = true;
        }
        fini = true;
      } else {
        prochain_noeud = gaddag.recherche_char('+', noeud_actuel);
        if(prochain_noeud)
        {
          noeud_actuel = prochain_noeud;
          position_actuelle = position;
          plus_passe = true;
          sens == vertical ? position_actuelle.y++ : position_actuelle.x++;
        } else {
          fini = true;
        }
      }
    } else {
        prochain_noeud = gaddag.recherche_char(lettre_actuelle, noeud_actuel);
        if(prochain_noeud)
        {
          if(plus_passe) {
            sens == vertical ? position_actuelle.y++ : position_actuelle.x++;
          } else {
            sens == vertical ? position_actuelle.y-- : position_actuelle.x--;
          }
          compte++;
          noeud_actuel = prochain_noeud;
        } else {
          fini = true;
        }
    }

    lettre_actuelle = board(position_actuelle.y, position_actuelle.x).letter;
  }
  return trouve;
	/**
	 * Reprends la grande boucle avec juste l'étape de "rajouter les états selon les lettres à jouer" en moins
	 */
}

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

  Gaddag gaddag = Gaddag();
  gaddag.chargerDict("./data/dico.txt");

  printf("Dictionnaire chargé.\n");

  printf("Création du sac de lettre\n");
  SacDeLettres sac_de_lettres = SacDeLettres();

  printf("Création du joueur.\n");
  Joueur joueur = Joueur();
  joueur.piocher(sac_de_lettres);

  printf("Le joueur a les lettres : ");

  for(int i = 0; i < joueur.chevalet.size(); i++) {
    Noeud * prochain_noeud = gaddag.recherche_char(joueur.chevalet[i].caractere, gaddag.racine);
    if(prochain_noeud == nullptr) continue;
    std::cout << &(prochain_noeud)->valeur << " ";
  }
  std::cout << std::endl;

  std::vector<Etat> etats_finaux = {};

  for (Position spot_valide : spots_valides) {

    std::vector<Etat> pile_etat = {};
    
    Etat etat_init;
    etat_init.case_jouee = spot_valide;
    etat_init.spot_initial = etat_init.case_jouee;
    etat_init.lettres_jouees = {};
    etat_init.lettres_restantes = joueur.chevalet;
    etat_init.noeud_courant = gaddag.racine;

    Etat etat_init_vertical = etat_init;
    etat_init_vertical.sens = vertical;

    pile_etat.push_back(etat_init);
    pile_etat.push_back(etat_init_vertical);

    Spot sp;
    Etat etat_courant;
    Etat nouvel_etat;
    Noeud * noeud_tmp_gaddag;

    while (pile_etat.size() > 0)
    {
      etat_courant = pile_etat.back();
      pile_etat.pop_back();
      nouvel_etat = etat_courant;
      sp = b(etat_courant.case_jouee.y, etat_courant.case_jouee.x);

        if(etat_courant.est_terminal() && sp.letter == 0)
        {
          etats_finaux.push_back(etat_courant);
        }

        if(sp.letter != 0)
        {
        noeud_tmp_gaddag = gaddag.recherche_char(sp.letter, etat_courant.noeud_courant);
        if(noeud_tmp_gaddag)
        {
            nouvel_etat.lettres_jouees.push_back(sp.letter);
            nouvel_etat.noeud_courant = noeud_tmp_gaddag;
            nouvel_etat.avance();
            nouvel_etat.points += p.charToLettre(sp.letter).points;
            pile_etat.push_back(nouvel_etat);
        }
        }
        else
        {
        noeud_tmp_gaddag = gaddag.recherche_char('+', etat_courant.noeud_courant);
        if(noeud_tmp_gaddag)
        {
            nouvel_etat.update('+', noeud_tmp_gaddag);
            pile_etat.push_back(nouvel_etat);
            nouvel_etat = etat_courant;
        }
        for (int i = 0; i < etat_courant.lettres_restantes.size(); i++)
        {
            if(etat_courant.lettres_restantes[i].caractere == '?') {
              for(char c = 'A'; c <= 'Z'; i++) {
                noeud_tmp_gaddag = gaddag.recherche_char(c, etat_courant.noeud_courant);
                if(noeud_tmp_gaddag)
                {
                  nouvel_etat.lettres_jouees.push_back(c);
                  nouvel_etat.noeud_courant = noeud_tmp_gaddag;
                  nouvel_etat.points += sp.bonus.apply_letter(etat_courant.lettres_restantes[i].points);
                  nouvel_etat.lettres_restantes.erase(nouvel_etat.lettres_restantes.begin()+i);
                  nouvel_etat.avance();
                  if(position_correcte(b, gaddag, etat_courant.case_jouee, c, !etat_courant.sens))
                    pile_etat.push_back(nouvel_etat);
                  nouvel_etat = etat_courant;
                }
              }
            } else {
              noeud_tmp_gaddag = gaddag.recherche_char(etat_courant.lettres_restantes[i].caractere, etat_courant.noeud_courant);
              if(noeud_tmp_gaddag)
              {
                nouvel_etat.lettres_jouees.push_back(etat_courant.lettres_restantes[i].caractere);
                nouvel_etat.noeud_courant = noeud_tmp_gaddag;
                nouvel_etat.points += sp.bonus.apply_letter(etat_courant.lettres_restantes[i].points);
                nouvel_etat.lettres_restantes.erase(nouvel_etat.lettres_restantes.begin()+i);
                nouvel_etat.avance();
                if(position_correcte(b, gaddag, etat_courant.case_jouee, etat_courant.lettres_restantes[i].caractere, !etat_courant.sens))
                  pile_etat.push_back(nouvel_etat);
                nouvel_etat = etat_courant;
              }
            }
        }
      }
    }
  }  

  Etat meilleur_etat;
  
  for(int i = 0; i < etats_finaux.size(); i++)
  {
    if(meilleur_etat.points < etats_finaux[i].points)
      meilleur_etat = etats_finaux[i];
  }

  meilleur_etat.afficher_coup();

  meilleur_etat.appliquer_etat(b);

  std::cout << b << std::endl;

  return 0;
}
