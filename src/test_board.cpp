#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "position.hpp"
#include "points.hpp"
#include "joueur.hpp"
#include "TasBin.tpp"

#include <iostream>
#include <sstream>


int main() {
  Board board ;
  Points p;

  std::cout << board << std::endl ;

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

  Gaddag gaddag = Gaddag();
  gaddag.chargerDict("./data/dico.txt");

  printf("Dictionnaire chargé.\n");

  printf("Création du sac de lettre\n");
  SacDeLettres sac_de_lettres = SacDeLettres();

  printf("Création du joueur.\n");
  Joueur joueur = Joueur();
  /* joueur.piocher(sac_de_lettres);

  printf("Le joueur a les lettres : ");

  for(int i = 0; i < joueur.chevalet.size(); i++) {
    Noeud * prochain_noeud = gaddag.recherche_char(joueur.chevalet[i].caractere, gaddag.racine);
    if(prochain_noeud == nullptr) continue;
    std::cout << &(prochain_noeud)->valeur << " ";
  }
  std::cout << std::endl; */

  // std::vector<Etat> etats_finaux = {};

  // for (Position spot_valide : spots_valides) {

  //   std::vector<Etat> pile_etat = {};
    
  //   Etat etat_init;
  //   etat_init.case_jouee = spot_valide;
  //   etat_init.spot_initial = etat_init.case_jouee;
  //   etat_init.lettres_jouees = {};
  //   etat_init.lettres_restantes = joueur.chevalet;
  //   etat_init.noeud_courant = gaddag.racine;

  //   Etat etat_init_vertical = etat_init;
  //   etat_init_vertical.sens = vertical;

  //   pile_etat.push_back(etat_init);
  //   pile_etat.push_back(etat_init_vertical);

  //   Etat etat_courant;
  //   Etat nouvel_etat;

  //   while (pile_etat.size() > 0)
  //   {
  //     etat_courant = pile_etat.back();
  //     pile_etat.pop_back();

  //     if(board(etat_courant.case_jouee.y, etat_courant.case_jouee.x).letter != 0)
  //     {
  //       nouvel_etat = etat_courant.create_nouvel_etat(gaddag, board);
  //       if(nouvel_etat)
  //         pile_etat.push_back(nouvel_etat);
  //     }
  //     else
  //     {
  //       nouvel_etat = etat_courant.create_nouvel_etat(Lettre('+', 0), gaddag, board);
  //       if(nouvel_etat)
  //       {
  //         pile_etat.push_back(nouvel_etat);
  //         if(nouvel_etat.est_terminal())
  //           etats_finaux.push_back(nouvel_etat);
  //       }
        
  //       for (int i = 0; i < etat_courant.lettres_restantes.size(); i++)
  //       {
  //         if(etat_courant.lettres_restantes[i].caractere == '?') 
  //         {
  //           for(char c = 'A'; c <= 'Z'; c++) 
  //           {
  //             nouvel_etat = etat_courant.create_nouvel_etat(Lettre(c, 0), gaddag, board);
  //             if(nouvel_etat)
  //             {
  //               nouvel_etat.lettres_restantes.erase(nouvel_etat.lettres_restantes.begin()+i);
  //               if(position_correcte(board, gaddag, etat_courant.case_jouee, c, !etat_courant.sens))
  //               {
  //                 pile_etat.push_back(nouvel_etat);
  //                 if(nouvel_etat.est_terminal())
  //                   etats_finaux.push_back(nouvel_etat);
  //               }
  //             }
  //           }
  //         } 
  //         else 
  //         {
  //           nouvel_etat = etat_courant.create_nouvel_etat(etat_courant.lettres_restantes[i], gaddag, board);
  //           if(nouvel_etat)
  //           {
  //             nouvel_etat.lettres_restantes.erase(nouvel_etat.lettres_restantes.begin()+i);
  //             if(position_correcte(board, gaddag, etat_courant.case_jouee, etat_courant.lettres_restantes[i].caractere, !etat_courant.sens))
  //             {
  //               pile_etat.push_back(nouvel_etat);
  //               if(nouvel_etat.est_terminal())
  //                 etats_finaux.push_back(nouvel_etat);
  //             }
  //           }
  //         }
  //       }
  //     }
  //   }  
  // }

  // Etat meilleur_etat;
  
  // for(int i = 0; i < etats_finaux.size(); i++)
  // {
  //   if(meilleur_etat.points < etats_finaux[i].points)
  //     meilleur_etat = etats_finaux[i];
  // }

  /* Etat meilleur_etat = joueur.trouver_meilleur_coup(board, gaddag);

  meilleur_etat.afficher_coup();
  meilleur_etat.appliquer_etat(board);
  joueur.piocher(sac_de_lettres);

  meilleur_etat = joueur.trouver_meilleur_coup(board, gaddag);
  meilleur_etat.afficher_coup();
  meilleur_etat.appliquer_etat(board);
  joueur.piocher(sac_de_lettres);


  meilleur_etat = joueur.trouver_meilleur_coup(board, gaddag);
  meilleur_etat.afficher_coup();
  meilleur_etat.appliquer_etat(board);
  joueur.piocher(sac_de_lettres);


  std::cout << board << std::endl; */

  while(sac_de_lettres.sac.size() > 0) {
    joueur.piocher(sac_de_lettres);
    std::cout << "nb lettres dans le sac : " << sac_de_lettres.sac.size() << std::endl;
    Etat meilleur_etat = joueur.trouver_meilleur_coup(board, gaddag);
    meilleur_etat.afficher_coup();
    meilleur_etat.appliquer_etat(board);
    std::cout << board << std::endl;
    std::cout << "nb lettres dans le sac : " << sac_de_lettres.sac.size() << std::endl;
  }

  // TasBin<int> test;
  // test.insert(4);
  // test.insert(98);
  // test.insert(0);
  // test.insert(13);
  // std::cout << test.retirer() << std::endl;
  // std::cout << test.retirer() << std::endl;
  // std::cout << test.retirer() << std::endl;
  // std::cout << test.retirer() << std::endl;
  // std::cout << test.retirer() << std::endl;

  return 0;
}
