#include "./sac_lettres.hpp"

#include <algorithm>
#include <iostream>

SacDeLettres::SacDeLettres()
{
    ajouter_lettre(Lettre('?',0),2);
    ajouter_lettre(Lettre('A',1),8);
    ajouter_lettre(Lettre('B',3),2);
    ajouter_lettre(Lettre('C',3),2);
    ajouter_lettre(Lettre('D',2),3);
    ajouter_lettre(Lettre('E',1),15);
    ajouter_lettre(Lettre('F',4),2);
    ajouter_lettre(Lettre('G',2),2);
    ajouter_lettre(Lettre('H',4),2);
    ajouter_lettre(Lettre('I',1),8);
    ajouter_lettre(Lettre('J',8),1);
    ajouter_lettre(Lettre('K',10),1);
    ajouter_lettre(Lettre('L',1),5);
    ajouter_lettre(Lettre('M',2),3);
    ajouter_lettre(Lettre('N',1),6);
    ajouter_lettre(Lettre('O',1),6);
    ajouter_lettre(Lettre('P',3),2);
    ajouter_lettre(Lettre('Q',8),1);
    ajouter_lettre(Lettre('R',1),6);
    ajouter_lettre(Lettre('S',1),6);
    ajouter_lettre(Lettre('T',1),6);
    ajouter_lettre(Lettre('U',1),6);
    ajouter_lettre(Lettre('V',4),2);
    ajouter_lettre(Lettre('W',10),1);
    ajouter_lettre(Lettre('X',10),1);
    ajouter_lettre(Lettre('Y',10),1);
    ajouter_lettre(Lettre('Z',10),1);

    rng = std::default_random_engine(seed());
    melanger();
}

void SacDeLettres::ajouter_lettre(Lettre l, int exemplaires)
{
    for (int i = 0; i < exemplaires; i++)
    {
        sac.push_back(l);
    }
}

std::ostream& operator<<(std::ostream& os, const SacDeLettres& s)
{
    os << "[";
    for (int i = 0; i < s.sac.size(); i++)
    {
        os << s.sac[i].caractere << ";";
    }
    os << "]";
    return os;
}

SacDeLettres::~SacDeLettres()
{
}

void SacDeLettres::melanger()
{
    /* std::uniform_int_distribution u(0,99);
    unsigned i = u(rng);
    std::cout << i << std::endl; */
    std::shuffle(sac.begin(), sac.end(), rng);
}

Lettre SacDeLettres::prendreLettre()
{
    Lettre tmp = sac.back();
    sac.pop_back();
    return tmp;
}