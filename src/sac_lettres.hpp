#ifndef _SAC_LETTRES_HPP_
#define _SAC_LETTRES_HPP_

#include "lettre.hpp"

#include <vector>
#include <random>
#include <iostream> 

class SacDeLettres
{
private:
    std::random_device seed;
    std::default_random_engine rng;
public:
    std::vector<Lettre> sac;
    
    SacDeLettres();
    void ajouter_lettre(Lettre,int);
    void melanger();
    ~SacDeLettres();
    friend std::ostream& operator<< (std::ostream& os, const SacDeLettres& s);    
    Lettre prendreLettre();  
};

#endif