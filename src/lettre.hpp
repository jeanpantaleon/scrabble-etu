#ifndef _LETTRE_HPP_
#define _LETTRE_HPP_

class Lettre
{
private:

public:
    char caractere;
    int points;

    Lettre();
    Lettre(char c, int p);
    
    int prendrePoint();
    bool operator==(const Lettre &l);
    Lettre& operator=(const Lettre& l);
};

#endif