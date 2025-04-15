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