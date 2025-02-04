#include "noeud.hpp"

noeud::noeud()
{
    nSuivant = nullptr;
    val = lettre('a', 1);
    this->terminal = false;
}

noeud::noeud(bool terminal = false, lettre l  = lettre('a', 1))
{
    nSuivant = nullptr;
    val = lettre(l);
    this->terminal = terminal;
}

noeud::~noeud()
{
}