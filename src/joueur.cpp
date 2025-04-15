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

void Joueur::afficherChevalet() const {
  printf("Le joueur a les lettres :");
  for(Lettre lettre : chevalet) {
    printf("%c ", lettre.caractere);
  }
  printf("\n");
}

void jouerManuel(Gaddag gaddag, Board board) {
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

  std::cout << "\nQuel x ?";
  std::cin >> x;
  std::cout << "\nQuel y ?";
  std::cin >> y;
  std::cout << "\nQuel mot ?";
  std::cin >> mot;

  Position position(x, y);

  /**
   * Si je suis à la 2ième lettre, j'avance dans la piste + du gaddag
   * Si la position sur le plateau n'est pas vide
   *  Je vérifie que le caractère actuel dans le mot est le même
   *  Si oui
   *    On progresse
   *  Si non
   *    On a un problème, le mot n'est pas valable à cette position => fini <- false
   * Si la position est vide
   *  Je regarde la lettre dans le mot
   *  Est-elle présente dans mes lettres et non utilisée ?
   *  Oui
   *    Je l'ajoute aux lettres jouées, je la retire des lettres restantes
   *  Non
   *    Je ne peux pas jouer ce mot
  
   */

  Noeud* noeud_actuel = gaddag.racine;  
  Position position_actuelle = position;
  bool plus_passe = false;
  bool trouve = false;
  bool fini = false;
  Etat etat(sens);
  etat.invert = false;
  etat.case_jouee = position_actuelle;
  etat.noeud_courant = gaddag.racine;

  int i = 0;
  while (i <= mot.size() && !fini) {
    char lettre = 'A'-'a'+mot[i];
    printf("On vérifie le caractère %c\n", lettre);
    Noeud* prochain_noeud;
    if(i == 1) {
      printf("Normalement, on est dans le gaddag avec un + à cette position\n");
      prochain_noeud = gaddag.recherche_char('+', noeud_actuel);
      if(prochain_noeud)
      {
        noeud_actuel = prochain_noeud;
      } else {
        fini = true;
      }
    }
    Spot s = board(position.y, position.x);
    if(s.letter == 0) {
      prochain_noeud = gaddag.recherche_char(lettre, noeud_actuel);
      if(prochain_noeud)
      {
        printf("La lettre existe bien dans le gaddag\n");
  
        if(board.position_correcte(gaddag, position_actuelle, lettre, !sens)) {
          printf("On a le droit de mettre le caractère à cet endroit\n");
          noeud_actuel = prochain_noeud;
          position_actuelle = position;
          sens == vertical ? position_actuelle.y++ : position_actuelle.x++;
        } else {
          fini = true;
        }
      } else {
        fini = true;
        if(noeud_actuel->terminal) trouve = true;
      }    
    }

    i++;
  }
  if(!trouve) printf("Non ça marche pas ici\n");
  else {

  }
}

bool toutLeMondePeuxJouer(std::vector<Joueur *> tabJoueur)
{
  for (size_t i = 0; i < tabJoueur.size(); i++)
  {
    if(!tabJoueur[i]->peuxJouer)
    {
      return false;
    }
  }
  return true;
}