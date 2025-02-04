#ifndef _SAC_LETTRES_HPP_
#define _SAC_LETTRES_HPP_

#include "lettre.hpp"

#include <vector>
#include <random>
#include <iostream> 

class sac_lettres
{
private:
    std::random_device seed;
    std::default_random_engine rng;
public:
    std::vector<lettre> sac;
    
    sac_lettres();
    void ajouter_lettre(lettre,int);
    void shuffle();
    ~sac_lettres();
    friend std::ostream& operator<< (std::ostream& os, const sac_lettres& s);    
    lettre prendreLettre();  
};

#endif