#include "noeud.hpp"

noeud::noeud(bool terminal = false, lettre lettre)
{
    nSuivant = nullptr;
    val = lettre;
    this->terminal = terminal;
}