#include "etat.hpp"

Etat::Etat() :
    sens(horizontal),
    invert(false),
    points(0),
    mult(1),
    noeud_courant(nullptr) 
{
}

Etat::Etat(orientation _sens) :
    sens(_sens),
    invert(false),
    points(0),
    mult(1),
    noeud_courant(nullptr)
{
}

// void Etat::operator= (const Etat &e2)
// {
//     case_jouee = e2.case_jouee;
//     spot_initial = e2.spot_initial;
//     lettres_jouees = e2.lettres_jouees;
//     lettres_restantes = e2.lettres_restantes;
//     noeud_courant = e2.noeud_courant;
//     sens_vertical = e2.sens_vertical;
//     invert = e2.invert;
//     points = e2.points;
//     mult = e2.mult;
// }

bool Etat::avance()
{
    if(sens == vertical) {
        if(invert)
            case_jouee.y++;
        else
            case_jouee.y--;
    } else {
        if(invert)
            case_jouee.x++;
        else
            case_jouee.x--;
        if(case_jouee.x < 0 || case_jouee.x > 15)
            return false;
    }
    return true;
}

bool Etat::est_terminal(Board board) const
{
    if(!noeud_courant->terminal)
        return false;
    
    Position position = case_jouee;
    if(sens == vertical) {
        if(invert)
            position.y++;
        else
            position.y--;
    } else {
        if(invert)
            position.x++;
        else
            position.x--;
    }
    if(position.x >= 0 && position.x < 15)
        return board(position.y, position.x).letter == 0;
    return false;
}

/**
 * @brief Fonction pour appliquer l'état sur un plateau
 * @param Board le plateau de jeu sur lequel appliquer le coup
 * @warning L'utilisateur de la fonction doit s'assurer que le coup est valide !
 */
void Etat::appliquer_etat(Board &board)
{
    bool plus_passe = false;
    int pos = 0;
    for(int i = 0; i < lettres_jouees.size(); i++)
    {
        if(lettres_jouees[i] == '+') {
            plus_passe = true;
            pos = i;
        } else {
            int offset = plus_passe ?
                            (i - pos) :
                            (-i);
            if(sens == vertical)
                board(spot_initial.y + offset, spot_initial.x).letter = lettres_jouees[i];
            else
                board(spot_initial.y, spot_initial.x + offset).letter = lettres_jouees[i];
        }
    }
}


void Etat::afficher_coup()
{
    printf("Ce coup va jouer le mot ");

    for(int j = 0; j < lettres_jouees.size(); j++)
    {
      std::cout << lettres_jouees[j];
    }
    printf(" et vaut %d points\n", points);
}

bool Etat::update(Lettre lettre, Noeud * position_gaddag, int mutliplicateur_lettre, int multiplicateur_mot)
{
    Points p;
    lettres_jouees.push_back(lettre.caractere);
    noeud_courant = position_gaddag;
    if(lettre.caractere == '+')
    {
        invert = true;
        case_jouee = spot_initial;
    }
    else {
        points += (lettre.points * mutliplicateur_lettre);
        if(multiplicateur_mot > 0) {
            mult *= multiplicateur_mot;
        }   
    }
    return avance();
}

Etat Etat::create_nouvel_etat(Lettre lettre, const Gaddag &gaddag, const Board &b) const
{
    Noeud * noeud_tmp_gaddag;
    Etat nouvel_etat;
    Spot sp = b(this->case_jouee.y, this->case_jouee.x);
    noeud_tmp_gaddag = gaddag.recherche_char(lettre.caractere, this->noeud_courant);
    if(noeud_tmp_gaddag)
    {
        nouvel_etat = *this;
        if(sp.letter != 0)
        {
            if(!nouvel_etat.update(lettre, noeud_tmp_gaddag, 1, 1))
                return Etat();
        }
        else
        {
            if(!nouvel_etat.update(lettre, noeud_tmp_gaddag, sp.bonus.letter_factor, sp.bonus.word_factor))
                return Etat();
        }
    }
    return nouvel_etat; 
}

Etat Etat::create_nouvel_etat(const Gaddag &gaddag, const Board &b) const
{
    Points p;
    return create_nouvel_etat(p.charToLettre(b(this->case_jouee.y, this->case_jouee.x).letter), gaddag, b);
}

Etat::operator bool()
{
    if(noeud_courant)
    {
        return true;
    }
    return false;
}

bool Etat::operator<(const Etat &e1)
{
    return points < e1.points;
}
bool Etat::operator>(const Etat &e1)
{
    return points > e1.points;
}
bool Etat::operator<=(const Etat &e1)
{
    return points <= e1.points;
}
bool Etat::operator>=(const Etat &e1)
{
    return points >= e1.points;
}