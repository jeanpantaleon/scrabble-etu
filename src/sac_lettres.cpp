#include "./sac_lettres.hpp"

#include <algorithm>
#include <iostream>

sac_lettres::sac_lettres()
{
    ajouter_lettre(lettre('a',1),8);
    ajouter_lettre(lettre('b',3),2);
    ajouter_lettre(lettre('c',3),2);
    ajouter_lettre(lettre('d',2),3);
    ajouter_lettre(lettre('e',1),15);
    ajouter_lettre(lettre('f',4),2);
    ajouter_lettre(lettre('g',2),2);
    ajouter_lettre(lettre('h',4),2);
    ajouter_lettre(lettre('i',1),8);
    ajouter_lettre(lettre('j',8),1);
    ajouter_lettre(lettre('k',10),1);
    ajouter_lettre(lettre('l',1),5);
    ajouter_lettre(lettre('m',2),3);
    ajouter_lettre(lettre('n',1),6);
    ajouter_lettre(lettre('o',1),6);
    ajouter_lettre(lettre('p',3),2);
    ajouter_lettre(lettre('q',8),1);
    ajouter_lettre(lettre('r',1),6);
    ajouter_lettre(lettre('s',1),6);
    ajouter_lettre(lettre('t',1),6);
    ajouter_lettre(lettre('u',1),6);
    ajouter_lettre(lettre('v',4),2);
    ajouter_lettre(lettre('w',10),1);
    ajouter_lettre(lettre('x',10),1);
    ajouter_lettre(lettre('y',10),1);
    ajouter_lettre(lettre('z',10),1);

    rng = std::default_random_engine(seed());
}

void sac_lettres::ajouter_lettre(lettre l, int exemplaires)
{
    for (int i = 0; i < exemplaires; i++)
    {
        sac.push_back(l);
    }
}

std::ostream& operator<<(std::ostream& os, const sac_lettres& s)
{
    os << "[";
    for (int i = 0; i < s.sac.size(); i++)
    {
        os << s.sac[i].caractere << ";";
    }
    os << "]";
    return os;
}

sac_lettres::~sac_lettres()
{
}

void sac_lettres::shuffle()
{
    /* std::uniform_int_distribution u(0,99);
    unsigned i = u(rng);
    std::cout << i << std::endl; */
    std::shuffle(sac.begin(), sac.end(), rng);
}

lettre sac_lettres::prendreLettre()
{
    lettre tmp = sac.back();
    sac.pop_back();
    return tmp;
}