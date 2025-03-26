#include "gaddag.hpp"
#include <iostream>
#include <algorithm>
#include <fstream>

Gaddag::Gaddag()
{
    racine = new Noeud(false, 1);
}

Gaddag::~Gaddag()
{
}

Noeud * Gaddag::insererChar(char c, Noeud * courant, bool terminal)
{
    int i;
    for(i = 0; i < courant->noeuds_suivants.size(); i++)
    {
        if(c == courant->noeuds_suivants[i]->valeur)
        {
            if(terminal)
                courant->noeuds_suivants[i]->terminal = true;
            return courant->noeuds_suivants[i];
        }
    }
    courant->noeuds_suivants.push_back(new Noeud(terminal, c));
    return courant->noeuds_suivants[i];
}


void Gaddag::inserer(std::string mot)
{
    /* std::fstream file;
    file.open("./data/out.txt",std::ios::app|std::ios::out|std::ios::binary);
    file << mot << std::endl;
    file.close(); */
    Noeud * courant = racine;
    int i;
    for(i = 0; i < mot.size() - 1; i++)
    {
        courant = insererChar(mot[i], courant, false);
    }
    insererChar(mot[i], courant, true);
}

void Gaddag::inserVariation(std::string m)
{
    std::string tmp1;
    std::string tmp2;
    for(int i = 1; i <= m.size(); i++)
    {
        tmp1 = m.substr(i);
        tmp2 = m.substr(0, i);
        std::reverse(tmp2.begin(), tmp2.end());
        tmp2.append("+");
        tmp2.append(tmp1);
        inserer(tmp2);
    }
}


bool Gaddag::rechercher(std::string l)
{
    Noeud * courant = racine;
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

Noeud * Gaddag::recherche_char(char c, Noeud * courant) const
{
    for(int i = 0; i < courant->noeuds_suivants.size(); i++)
    {
        if(courant->noeuds_suivants[i]->valeur == c)
            return courant->noeuds_suivants[i];
    }
    return nullptr;
}

int Gaddag::chargerDict(std::string chemin) {
    std::string line;

    std::ifstream input_file(chemin);
    if (!input_file.is_open()) {
        std::cerr << "Could not open the file - '" << chemin << "'" << std::endl;
        return -1;
    }

    while (getline(input_file, line)) {
        // this->inserer(line);
        this->inserVariation(line);
    }

    input_file.close();
    return EXIT_SUCCESS;
}