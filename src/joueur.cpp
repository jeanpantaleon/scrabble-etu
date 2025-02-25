#include "joueur.hpp"

joueur::joueur()
{
    taille_chevalet = 7;
}

joueur::joueur(int taille_chevalet)
{
    this->taille_chevalet = taille_chevalet;
}


joueur::~joueur()
{
}

void joueur::piocher(sac_lettres& sac)
{
    while (chevalet.size() < taille_chevalet && !sac.sac.empty())
    {
        chevalet.push_back(sac.prendreLettre());
    }
}