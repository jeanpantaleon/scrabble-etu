#include "lettre.hpp"

#include <vector>

class sac_lettres
{
    public:
        std::vector<lettre> sac;
        sac_lettres();
        void ajouter_lettre(lettre,int);
        ~sac_lettres();
};
