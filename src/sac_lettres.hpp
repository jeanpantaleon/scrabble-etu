#include "lettre.hpp"

#include <vector>
#include <random>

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
};
