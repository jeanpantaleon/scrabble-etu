#include "joueur_manuel.hpp"
#include <queue>

int charInLettreVector(std::vector<Lettre> vec, char lettre) {
    bool trouve = false;
    int i = 0;
    while(i < vec.size() && !trouve) {
      if(vec[i].caractere == lettre) trouve = true;
      i++;
    }
    if(trouve) return i-1;
    return -1;
}

bool positionDansVector(std::vector<Position> vec, Position pos) {
  bool trouve = false;
  int i = 0;
  while(i < vec.size() && !trouve) {
    if(vec[i].x == pos.x && vec[i].y == pos.y) trouve = true;
    i++;
  }
  if(trouve) return true;
  return false;
}

bool JoueurManuel::jouer(Board &board, Gaddag gaddag) {

  Points p;

  std::vector<Position> spots_valides = board.list_Spots();

  afficherChevalet();

  /**
   * Récupération des instructions du joueur
   */
    std::string direction;
    int x,y;
    std::string mot;
  
    do {  
      std::cout << "Dans quelle direction jouer ? (ligne/l - colonne/c)";
      std::cin >> direction;
    } while(direction != "ligne" && direction != "l" && direction != "colonne" && direction != "c");
  
    orientation sens;
    if(direction == "ligne" || direction == "l") {
      sens = horizontal;
    } else {
      sens = vertical;
    }
  
    do {
      std::cout << "\nQuel x ?";
    std::cin >> x;
    } while (x < 0);
    do {
      std::cout << "\nQuel y ?";
      std::cin >> y;
    } while (y < 0);

    std::cout << "\nQuel mot ?";
    std::cin >> mot;
  
    Position position(x, y);
  
    Noeud* noeud_actuel = gaddag.racine;  
    Position position_actuelle = position;
    bool trouve = false;
    bool fini = false;
    bool passe_par_spot_valide = false;
    int lettres_posees = 0;

    std::queue<char> lettres_à_poser = {};
    std::vector<Lettre> copie_chevalet = chevalet;

    // Si le mot est trop long
    if(sens == horizontal) {
      if(mot.size()-1+x > 14) {
        printf("Ce mot est trop long pour cette position.\n");
        return false;
      }
    } else {
      if(mot.size()-1+y > 14) {
        printf("Ce mot est trop long pour cette position.\n");
        return false;
      }
    }
  
    int i = 0;
    while (i <= mot.size() && !fini) {
      if(position_actuelle.y > 14 || position_actuelle.x > 14) {
        printf("Vous n'avez pas la place d'écrire ce mot à cet endroit.\n");
        break;
      }
      Spot spot = board(position_actuelle.y, position_actuelle.x);
      char lettre = 'A'-'a'+mot[i];
      // printf("On vérifie le caractère %c\n", lettre);
      // printf("À cette position, il y a %c\n",spot.letter);

      // Vérification de fin de mot
      if(mot[i] == '\0') {
        if(lettres_posees > 0) {
          if(noeud_actuel->terminal) {
            if(spot.letter == 0) {
              printf("Ce mot est valide !\n");
              trouve = true;
            } else {
              printf("Ce mot n'est pas complet.");
            }
          } else {
            printf("Ce mot n'existe pas.\n");
          }
        } else {
          printf("Le mot que vous voulez écrire est déjà présent.\n");
        }
        if(!passe_par_spot_valide) {
          printf("Vous devez placer un mot qui s'ajoute aux mots existants.\n");
          trouve = false;
        }
        fini = true;
      } else {
        // On saute le plus dans le gaddag
        Noeud* prochain_noeud;
        if(i == 1) {
          // printf("Normalement, on est dans le gaddag avec un + à cette position\n");
          prochain_noeud = gaddag.recherche_char('+', noeud_actuel);
          if(prochain_noeud)
          {
            noeud_actuel = prochain_noeud;
          } else {
            fini = true;
          }
        }

        // Vérification qu'on a le droit de poser le mot à cet endroit
        if(spot.letter == 0) {
          int lettreDansChevalet = charInLettreVector(copie_chevalet, lettre);
          if(lettreDansChevalet > -1) {
            prochain_noeud = gaddag.recherche_char(lettre, noeud_actuel);
            if(prochain_noeud) {
              int position_correcte = board.position_correcte(gaddag, position_actuelle, lettre, !sens, p);
              if(position_correcte > -1) {
                if(positionDansVector(spots_valides, position_actuelle))
                  passe_par_spot_valide = true;
                lettres_à_poser.push(lettre);
                copie_chevalet.erase(copie_chevalet.begin() + lettreDansChevalet);
                sens == vertical ? position_actuelle.y++ : position_actuelle.x++;
                noeud_actuel = prochain_noeud;
                lettres_posees++;
              } else {
                fini = true;
                printf("Poser la lettre %c à cet endroit ne fonctionne pas.\n", lettre);
              }
            } else {
              fini = true;
              printf("Le mot n'existe pas.\n");
            }
          } else {
            fini = true;
            printf("Vous n'avez pas la lettre %c dans votre chevalet.\n", lettre);
          }
        } else {
          if(lettre == spot.letter) {
            prochain_noeud = gaddag.recherche_char(lettre, noeud_actuel);
            if(prochain_noeud) {
              lettres_à_poser.push('/');
              sens == vertical ? position_actuelle.y++ : position_actuelle.x++;
              noeud_actuel = prochain_noeud;
            } else {
              fini = true;
              printf("Le mot n'existe pas.\n");
            }
          } else {
            printf("Vous ne pouvez pas poser %c par dessus %c\n", lettre, spot.letter);
            fini = true;
          }
        }
      }
      i++;
    }
    if(trouve) {
      std::cout << "Vous posez le mot \"" << mot << "\"." << std::endl;

      position_actuelle = position;
      while(!lettres_à_poser.empty()) {
        Spot s = board(position_actuelle.y, position_actuelle.x);
        if(board(position_actuelle.y, position_actuelle.x).letter == 0) {
          board(position_actuelle.y, position_actuelle.x).letter = lettres_à_poser.front();
          lettres_à_poser.pop();
        } else {
          lettres_à_poser.pop();
        }
        sens == vertical ? position_actuelle.y++ : position_actuelle.x++;
      }

      chevalet = copie_chevalet;
      return true;
    } else {
      return false;
    }
  }