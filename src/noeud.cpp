#include "noeud.hpp"

noeud::noeud()
{
    terminal = false;
}

noeud::noeud(bool terminal, char l)
{
    val = l;
    this->terminal = terminal;
}

noeud::~noeud()
{
}