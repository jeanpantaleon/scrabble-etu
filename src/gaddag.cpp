#include "gaddag.hpp"
#include <iostream>
#include <algorithm>

gaddag::gaddag(noeud * racine)
{
    racine = racine;
}

gaddag::~gaddag()
{
}

void gaddag::inserer(std::string mot)
{
    /**
     * On commence par la première lettre du mot : existe-t-elle déjà dans le premier niveau ?
     * Oui : on passe à la seconde lettre du mot : existe-t-elle déjà dans le niveau suivant ?
     *  Oui : on passe à la 3e lettre du mot : existe-t-elle déjà dans le niveau suivant ?
     *  Non : on rajoute une branche au noeud et on fait pareil pour la suite
     * Non : on rajoute une branche au noeud et on fait pareil pour la suite
     */
    noeud temp;
    int i = 0;
    bool term = false;
    if(std::find(racine->nSuivant.begin(), racine->nSuivant.end(), mot[i]) != racine->nSuivant.end()) {
        i = 1;

        if(std::find(racine->nSuivant.begin(), racine->nSuivant.end(), mot[i]) != racine->nSuivant.end()) {
            i = 2;          

        } else {
            if(i == mot.length()-1) term = true;
            racine->nSuivant.push_back(new noeud(term, lettre(mot[i], 1)));
        }

    } else {
        if(i == mot.length()-1) term = true;
        racine->nSuivant.push_back(new noeud(term, lettre(mot[i], 1)));
    }
}

noeud gaddag::rechercher(lettre l)
{

}