#ifndef _LETTRE_HPP_
#define _LETTRE_HPP_

class lettre
{
private:

public:
    char caractere;
    int points;

    lettre();
    lettre(char c, int p);
    int prendrePoint();
    bool operator==(const lettre &l);
    lettre& operator=(const lettre& l);
};

#endif