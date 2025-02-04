#include "lettre.hpp"

#include <vector>
#include <iostream>  

class sac_lettres
{
    public:
        std::vector<lettre> sac;
        sac_lettres();
        void ajouter_lettre(lettre,int);
        ~sac_lettres();
        friend std::ostream& operator<< (std::ostream& os, const sac_lettres& s);
};
