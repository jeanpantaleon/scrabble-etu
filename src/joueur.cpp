#include "joueur.hpp"

Joueur::Joueur()
{
    taille_chevalet = 7;
}

Joueur::Joueur(int taille_chevalet)
{
    this->taille_chevalet = taille_chevalet;
}


Joueur::~Joueur()
{
}

void Joueur::piocher(SacDeLettres& sac)
{
    while (chevalet.size() <= taille_chevalet && !sac.sac.empty())
    {
        chevalet.push_back(sac.prendreLettre());
    }
}

void Joueur::jouer(Board &board, Gaddag gaddag)
{
    printf("Recherche du coup...");

    printf("Le joueur a les lettres : ");
}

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

Etat Joueur::trouver_meilleur_coup(Board &board, Gaddag gaddag)
{
    std::vector<Position> spots_valides = board.list_Spots();
    TasBin<Etat> etats_finaux;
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
                if(position_correcte(board, gaddag, etat_courant.case_jouee, c, !etat_courant.sens))
                {
                  pile_etat.push_back(nouvel_etat);
                  if(nouvel_etat.est_terminal())
                    etats_finaux.insert(nouvel_etat);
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
              if(position_correcte(board, gaddag, etat_courant.case_jouee, etat_courant.lettres_restantes[i].caractere, !etat_courant.sens))
              {
                pile_etat.push_back(nouvel_etat);
                if(nouvel_etat.est_terminal())
                  etats_finaux.insert(nouvel_etat);
              }
            }
          }
        }
      }
    }  
  }

  Etat meilleur_etat = etats_finaux.retirer();
  
  // for(int i = 0; i < etats_finaux.size(); i++)
  // {
  //   if(meilleur_etat.points < etats_finaux[i].points)
  //     meilleur_etat = etats_finaux[i];
  // }

  chevalet = meilleur_etat.lettres_restantes;
  
  return meilleur_etat;
}