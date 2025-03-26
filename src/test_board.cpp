#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "position.hpp"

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

    std::vector<Position> spots_valides;

    for (int i = 0; i < 15; i++)
    for (int j = 0; j < 15; j++)
    {
    if(b(i, j).letter == 0) {
        Spot s = b(i, j);
        if(i != 14 && b(i+1,j).letter != 0) {
        spots_valides.push_back(Position(j,i));
        continue;
        }
        if(i != 0 && b(i-1,j).letter != 0) {
        spots_valides.push_back(Position(j,i));
        continue;
        }
        if(j != 14 && b(i,j+1).letter != 0) {
        spots_valides.push_back(Position(j,i));
        continue;
        }
        if(j != 0 && b(i,j-1).letter != 0) {
        spots_valides.push_back(Position(j,i));
        continue;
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
    Joueur j = Joueur();
    j.piocher(s);

    for(int i = 0; i < j.chevalet.size(); i++) {
        Noeud * prochain_noeud = g.recherche_char(j.chevalet[i].caractere, g.racine);
        if(prochain_noeud == nullptr) continue;
        printf(&(prochain_noeud)->valeur);
    }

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
    * L'état initial est supposé être composé de :
    * - position courante = case de départ (l'une des cases de spots_valides, et
    * pour tout tester, on va mettre plein d'état initiaux)
    * - lettres qu'on peut encore jouer (du coup toutes celles du chevalet)
    * - noeud courant du gaddag = racine
    */
    Etat etat_init;
    etat_init.case_jouee = spots_valides[14];
    printf("%d;%d\n", etat_init.case_jouee.x, etat_init.case_jouee.y);
    etat_init.lettres_jouees = {};
    etat_init.lettres_restantes = j.chevalet;
    etat_init.noeud_courant = g.racine;

    pile_etat.push_back(etat_init);

    Etat etat_temp;
    while(pile_etat.size() > 0) {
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
        etat_temp = pile_etat.back();
        pile_etat.pop_back();

        if(etat_temp.est_terminal()) {
            etats_finaux.push_back(etat_temp);
        }

        Spot sp = b(etat_temp.case_jouee.y, etat_temp.case_jouee.x);
        if(sp.letter != 0) // La position est occupée
        {
            Noeud* noeud = g.recherche_char(sp.letter, etat_temp.noeud_courant);
            if(noeud) // Si on a bien un noeud suivant qui est la lettre
            {
                Etat nouvel_etat = etat_temp;
                nouvel_etat.avance();
                nouvel_etat.noeud_courant = noeud;
                nouvel_etat.lettres_jouees.push_back(sp.letter);

                pile_etat.push_back(nouvel_etat);
            }
        } else // La position est vide
        {
            Noeud* noeud_plus = g.recherche_char('+', etat_temp.noeud_courant);
            if(noeud_plus)
            {
                Etat nouvel_etat = etat_temp;
                nouvel_etat.case_jouee = nouvel_etat.spot_initial;
                nouvel_etat.invert = true;
                nouvel_etat.avance();
                nouvel_etat.noeud_courant = noeud_plus;
                nouvel_etat.lettres_jouees.push_back('+');

                pile_etat.push_back(nouvel_etat);
            }
            Noeud* noeud_suivant;
            for(int i = 0; i < etat_temp.lettres_restantes.size(); i++)
            {
                noeud_suivant = g.recherche_char(etat_temp.lettres_restantes[i].caractere, etat_temp.noeud_courant);
                if(noeud_suivant)
                {
                    Etat nouvel_etat = etat_temp;
                    nouvel_etat.noeud_courant = noeud_suivant;
                    nouvel_etat.avance();
                    nouvel_etat.lettres_jouees.push_back(etat_temp.lettres_restantes[i].caractere);
                    nouvel_etat.lettres_restantes.erase(nouvel_etat.lettres_restantes.begin() + i);

                    pile_etat.push_back(nouvel_etat);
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
      std::cout << " : " << etats_finaux[i].points << std::endl;
      if(etats_finaux[i].points == 24)
        meilleur = etats_finaux[i];
    }

    printf("Meileur etat rapporte %d points\n", meilleur.points);

  
  return 0 ;
}
