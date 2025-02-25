#include "./sac_lettres.hpp"

#include <algorithm>
#include <iostream>

sac_lettres::sac_lettres()
{
    ajouter_lettre(lettre('A',1),8);
    ajouter_lettre(lettre('B',3),2);
    ajouter_lettre(lettre('C',3),2);
    ajouter_lettre(lettre('D',2),3);
    ajouter_lettre(lettre('E',1),15);
    ajouter_lettre(lettre('F',4),2);
    ajouter_lettre(lettre('G',2),2);
    ajouter_lettre(lettre('H',4),2);
    ajouter_lettre(lettre('I',1),8);
    ajouter_lettre(lettre('J',8),1);
    ajouter_lettre(lettre('K',10),1);
    ajouter_lettre(lettre('L',1),5);
    ajouter_lettre(lettre('M',2),3);
    ajouter_lettre(lettre('N',1),6);
    ajouter_lettre(lettre('O',1),6);
    ajouter_lettre(lettre('P',3),2);
    ajouter_lettre(lettre('Q',8),1);
    ajouter_lettre(lettre('R',1),6);
    ajouter_lettre(lettre('S',1),6);
    ajouter_lettre(lettre('T',1),6);
    ajouter_lettre(lettre('U',1),6);
    ajouter_lettre(lettre('V',4),2);
    ajouter_lettre(lettre('W',10),1);
    ajouter_lettre(lettre('X',10),1);
    ajouter_lettre(lettre('Y',10),1);
    ajouter_lettre(lettre('Z',10),1);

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