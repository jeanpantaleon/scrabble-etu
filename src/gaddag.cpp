#include "gaddag.hpp"
#include <iostream>

gaddag::gaddag(noeud racine)
{
    this->racine = racine;
}

gaddag::~gaddag()
{
}

void gaddag::inserer(std::string mot)
{
    std::vector<char> pile(mot.length());
    for(int i = mot; i < mot.length(); i++) {
        pile.push_back(mot[mot.length()-i]);
    }
    for(int i = 0; i < mot.length(); i++) {

    }
}

noeud gaddag::rechercher(lettre l)
{

}