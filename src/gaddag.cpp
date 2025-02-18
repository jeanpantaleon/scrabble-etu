#include "gaddag.hpp"
#include <iostream>
#include <algorithm>

gaddag::gaddag()
{
    racine = new noeud(false, 1);
}

gaddag::~gaddag()
{
}

noeud * gaddag::insererChar(char c, noeud * courant, bool terminal)
{
    int i;
    for(i = 0; i < courant->nSuivant.size(); i++)
    {
        if(c == courant->nSuivant[i]->val)
        {
            return courant->nSuivant[i];
        }
    }
    courant->nSuivant.push_back(new noeud(terminal, c));
    return courant->nSuivant[i];
}


void gaddag::inserer(std::string mot)
{
    noeud * courant = racine;
    int i;
    for(i = 0; i < mot.size() - 1; i++)
    {
        courant = insererChar(mot[i], courant, false);
    }
    insererChar(mot[i], courant, true);
}

bool gaddag::rechercher(std::string l)
{
    noeud * courant = racine;
    for (int i = 0; i < l.size(); i++)
    {
        courant = recherche_char(l[i], courant);
        if(courant == nullptr)
            return false;
    }
    if(courant->terminal)
        return true;
    return false;
    
}

noeud * gaddag::recherche_char(char c, noeud * courant)
{
    for(int i = 0; i < courant->nSuivant.size(); i++)
    {
        if(courant->nSuivant[i]->val == c)
            return courant->nSuivant[i];
    }
    return nullptr;
}