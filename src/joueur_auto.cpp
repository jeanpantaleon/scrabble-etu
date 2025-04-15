#include "joueur_auto.hpp"

JoueurAuto::~JoueurAuto()
{
}

bool JoueurAuto::jouer(Board &board, Gaddag gaddag)
{
    printf("Recherche du coup...");
    Etat meilleur_etat = trouver_meilleur_coup(board, gaddag);
    meilleur_etat.appliquer_etat(board);
    if(meilleur_etat == 0)
      tourSauter++;
    else
      tourSauter = 0;
    if(meilleur_etat == 3)
      peuxJouer = false;
    return true;
}

Etat JoueurAuto::coup_avec_difficulter(TasBinaire<Etat> &etats_finaux, difficulte portion_ou_piocher)
{
  Etat meilleur_etat;
  int index = rand() % int(etats_finaux.size/portion_ou_piocher);
  for (int i = 0; i <= index; i++)
  {
    meilleur_etat = etats_finaux.retirer();
  }
  return meilleur_etat;
}
Etat JoueurAuto::trouver_meilleur_coup(Board &board, Gaddag gaddag)
{
    Points p;
    std::vector<Position> spots_valides = board.list_Spots();
    /* std::vector<Position> spots_valides = {
      {Position(9,10)}
    }; */
    TasBinaire<Etat> etats_finaux = {};
    etats_finaux.insert(Etat());

    for (Position spot_valide : spots_valides) {

      std::vector<Etat> pile_etat = {};
      
      Etat etat_init;
      etat_init.case_jouee = spot_valide;
      etat_init.spot_initial = etat_init.case_jouee;
      etat_init.lettres_jouees = {};
      etat_init.lettres_restantes = chevalet;
      etat_init.noeud_courant = gaddag.racine;

      Etat etat_init_vertical = etat_init;
      etat_init_vertical.sens = vertical;

      pile_etat.push_back(etat_init);
      pile_etat.push_back(etat_init_vertical);

      Etat etat_courant;
      Etat nouvel_etat;

      while (pile_etat.size() > 0)
      {
        etat_courant = pile_etat.back();
        pile_etat.pop_back();

        if(board(etat_courant.case_jouee.y, etat_courant.case_jouee.x).letter != 0)
        {
          nouvel_etat = etat_courant.create_nouvel_etat(gaddag, board);
          if(nouvel_etat)
            pile_etat.push_back(nouvel_etat);
        }
        else
        {
          nouvel_etat = etat_courant.create_nouvel_etat(Lettre('+', 0), gaddag, board);
          if(nouvel_etat)
          {
            pile_etat.push_back(nouvel_etat);
          }
          
          for (int i = 0; i < etat_courant.lettres_restantes.size(); i++)
          {
            if(etat_courant.lettres_restantes[i].caractere == '?') 
            {
              for(char c = 'A'; c <= 'Z'; c++) 
              {
                nouvel_etat = etat_courant.create_nouvel_etat(Lettre(c, 0), gaddag, board);
                if(nouvel_etat)
                {
                  nouvel_etat.lettres_restantes.erase(nouvel_etat.lettres_restantes.begin()+i);
                  int position_correcte = board.position_correcte(gaddag, etat_courant.case_jouee, c, !etat_courant.sens, p);
                  if(position_correcte > -1)
                  {
                    nouvel_etat.points_transversaux += position_correcte;
                    pile_etat.push_back(nouvel_etat);
                    if(nouvel_etat.est_terminal(board))
                    {
                      nouvel_etat.points = nouvel_etat.points * nouvel_etat.mult + nouvel_etat.points_transversaux;
                      etats_finaux.insert(nouvel_etat);
                    }
                  }
                }
              }
            } 
            else 
            {
              nouvel_etat = etat_courant.create_nouvel_etat(etat_courant.lettres_restantes[i], gaddag, board);
              if(nouvel_etat)
              {
                nouvel_etat.lettres_restantes.erase(nouvel_etat.lettres_restantes.begin()+i);
                int position_correcte = board.position_correcte(gaddag, etat_courant.case_jouee, etat_courant.lettres_restantes[i].caractere, !etat_courant.sens, p);
                if(position_correcte > -1)
                {
                  nouvel_etat.points_transversaux += position_correcte;
                  pile_etat.push_back(nouvel_etat);
                  if(nouvel_etat.est_terminal(board))
                  {
                    nouvel_etat.points = nouvel_etat.points * nouvel_etat.mult + nouvel_etat.points_transversaux;
                    etats_finaux.insert(nouvel_etat);
                  }
                }
              }
            }
          }
        }
      }  
  }

  Etat meilleur_etat;

  if(type_difficulte == difficile)
    meilleur_etat = etats_finaux.retirer();
  else
    meilleur_etat = coup_avec_difficulter(etats_finaux, type_difficulte);

  printf("Ce coup est le meilleur et va rapporter %d points.\n", meilleur_etat.points);
  printf("Ce coup a un multiplicateur de %d\n",meilleur_etat.mult);

  chevalet = meilleur_etat.lettres_restantes;

  return meilleur_etat;
}