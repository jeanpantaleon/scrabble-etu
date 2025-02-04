#include "lettre.hpp"

#include <vector>

class sac_lettres
{
private:
    std::vector<lettre> sac;
public:
    sac_lettres();
    void ajouter_lettre(lettre,int);
    ~sac_lettres();
};
