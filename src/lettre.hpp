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