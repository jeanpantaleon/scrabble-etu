#include "noeud.hpp"

noeud::noeud(bool terminal = false, lettre l)
{
    nSuivant = nullptr;
    val = lettre(l);
    this->terminal = terminal;
}