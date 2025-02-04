#include <vector>

#include "lettre.hpp"
#include "sac_lettres.hpp"

class joueur
{
private:

public:
    std::vector<lettre> lettres;
    joueur(sac_lettres);
    ~joueur();
};