#include "gaddag.hpp"
#include <iostream>
#include <algorithm>
#include <fstream>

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
            if(terminal)
                courant->nSuivant[i]->terminal = true;
            return courant->nSuivant[i];
        }
    }
    courant->nSuivant.push_back(new noeud(terminal, c));
    return courant->nSuivant[i];
}


void gaddag::inserer(std::string mot)
{
    /* std::fstream file;
    file.open("./data/out.txt",std::ios::app|std::ios::out|std::ios::binary);
    file << mot << std::endl;
    file.close(); */
    noeud * courant = racine;
    int i;
    for(i = 0; i < mot.size() - 1; i++)
    {
        courant = insererChar(mot[i], courant, false);
    }
    insererChar(mot[i], courant, true);
}

void gaddag::inserVariation(std::string m)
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

noeud * gaddag::recherche_char(char c, noeud * courant) const
{
    for(int i = 0; i < courant->nSuivant.size(); i++)
    {
        if(courant->nSuivant[i]->val == c)
            return courant->nSuivant[i];
    }
    return nullptr;
}

int gaddag::chargerDict(std::string chemin) {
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