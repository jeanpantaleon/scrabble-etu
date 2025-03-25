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

    std::vector<position> spots_valides;

    for (int i = 0; i < 15; i++)
    for (int j = 0; j < 15; j++)
    {
    if(b(i, j).letter == 0) {
        Spot s = b(i, j);
        if(i != 14 && b(i+1,j).letter != 0) {
        spots_valides.push_back(position(j,i));
        continue;
        }
        if(i != 0 && b(i-1,j).letter != 0) {
        spots_valides.push_back(position(j,i));
        continue;
        }
        if(j != 14 && b(i,j+1).letter != 0) {
        spots_valides.push_back(position(j,i));
        continue;
        }
        if(j != 0 && b(i,j-1).letter != 0) {
        spots_valides.push_back(position(j,i));
        continue;
        }
    }
    }

    printf("Spots chargés : %d\n", (int) spots_valides.size());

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
    * L'état initial est supposé être composé de :
    * - position courante = case de départ (l'une des cases de spots_valides, et
    * pour tout tester, on va mettre plein d'état initiaux)
    * - lettres qu'on peut encore jouer (du coup toutes celles du chevalet)
    * - noeud courant du gaddag = racine
    */
    etat etat_init;
    etat_init.case_jouée = spots_valides[14];
    printf("%d;%d\n", etat_init.case_jouée.x, etat_init.case_jouée.y);
    etat_init.lettres_jouées = {};
    etat_init.lettre_a_jouer = j.chevalet;
    etat_init.noeud_courant = g.racine;

    pile_etat.push_back(etat_init);

    etat etat_temp;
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

        printf("salut salut\n");
        etat_temp = pile_etat.back();
        pile_etat.pop_back();

        if(etat_temp.estValide()) {
            etats_finaux.push_back(etat_temp);
        }

        Spot sp = b(etat_temp.case_jouée.y, etat_temp.case_jouée.x);
        if(sp.letter != 0) // La position est occupée
        {

            printf("Cet ca%c\n", sp.letter);
            noeud* noeud = g.recherche_char(sp.letter, etat_temp.noeud_courant);
            if(noeud) // Si on a bien un noeud suivant qui est la lettre
            {
                etat nouvel_etat(&etat_temp);
                nouvel_etat.avance();
                nouvel_etat.noeud_courant = noeud;
                nouvel_etat.lettres_jouées.push_back(sp.letter);

                pile_etat.push_back(nouvel_etat);
            }
        } else // La position est vide
        {
            noeud* noeud_plus = g.recherche_char('+', etat_temp.noeud_courant);
            if(noeud_plus)
            {
                etat nouvel_etat(&etat_temp);
                nouvel_etat.case_jouée = nouvel_etat.spot_init;
                nouvel_etat.invert = true;
                nouvel_etat.avance();
                nouvel_etat.noeud_courant = noeud_plus;
                nouvel_etat.lettres_jouées.push_back('+');

                pile_etat.push_back(nouvel_etat);
            }
            printf("Coucououu\n");
            noeud* noeud_suivant;
            for(int i = 0; i < etat_temp.lettre_a_jouer.size(); i++)
            {
                noeud_suivant = g.recherche_char(etat_temp.lettre_a_jouer[i].caractere, etat_temp.noeud_courant);
                if(noeud_suivant)
                {
                    etat nouvel_etat(&etat_temp);
                    nouvel_etat.noeud_courant = noeud_suivant;
                    nouvel_etat.avance();
                    nouvel_etat.lettres_jouées.push_back(etat_temp.lettre_a_jouer[i].caractere);
                    nouvel_etat.lettre_a_jouer.erase(nouvel_etat.lettre_a_jouer.begin() + i);

                    pile_etat.push_back(nouvel_etat);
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
      std::cout << " : " << etats_finaux[i].point << std::endl;
      if(etats_finaux[i].point == 24)
        meilleur = etats_finaux[i];
    }

    printf("Meileur etat rapporte %d points\n", meilleur.point);

  
  return 0 ;
}
