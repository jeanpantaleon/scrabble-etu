#include <vector>

#include "lettre.hpp"
#include "sac_lettres.hpp"

class joueur
{
private:
    int taille_chevalet;

public:
    std::vector<lettre> chevalet;

    joueur();
    joueur(int taille_chevalet);
    ~joueur();
    void piocher(sac_lettres sac);
    
};