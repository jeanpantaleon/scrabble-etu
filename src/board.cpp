#include "board.hpp"

#include <fstream>

//default initialization
Board::Board() {
  //Triple word spots
  {
    Spot s(1, 3) ;
    static const unsigned char sz = 8 ;
    static unsigned char triple_words[sz] = {
      0, 7, 14,
      105, 119,
      210, 217, 224
    } ;
    for(unsigned char i = 0; i < sz; ++i) {
      spots[triple_words[i]] = s ;
    }
  }
  //Double word spots
  {
    Spot s(1, 2) ;
    static const unsigned char sz = 17 ;
    static unsigned char double_words[sz] = {
      16, 28,
      32, 42,
      48, 56,
      64, 70,
      112,
      154, 160,
      168, 176,
      182, 192,
      196, 208
    } ;
    for(unsigned char i = 0; i < sz; ++i) {
      spots[double_words[i]] = s ;
    }
  }
  //Tripple letter spots
  {
    Spot s(3, 1) ;
    static const unsigned char sz = 12 ;
    static unsigned char triple_letters[sz] = {
      20, 24,
      76, 80, 84, 88,
      136, 140, 144, 148,
      200, 204
    } ;
    for(unsigned char i = 0; i < sz; ++i) {
      spots[triple_letters[i]] = s ;
    }
  }
  //Double letter spots
  {
    Spot s(2, 1) ;
    static const unsigned char sz = 24 ;
    static unsigned char double_letters[sz] = {
      3, 11,
      36, 38,
      45, 52, 59,
      92, 96, 98, 102,
      108, 116,
      122, 126, 128, 132,
      165, 172, 179,
      186, 188,
      213, 221
    } ;
    for(unsigned char i = 0; i < sz; ++i) {
      spots[double_letters[i]] = s ;
    }
  }
}

//i/o to files
void Board::save(std::ostream& out) {
  //write the grid of chars
  for(unsigned char i = 0; i < 225; ++i) {
    if( i%15 == 0) {
      out << std::endl ;
    }
    if(spots[i].letter) {
      //a letter is present, write it
      out << spots[i].letter ;
    } else {
      //no letter, put a dot
      out << "." ;
    }
  }
}

void Board::load(std::istream& in) {
  char c ;
  //read a char for each spot
  for(unsigned char i = 0; i < 225; ++i) {
    in >> c ;
    if(c != '.') {
      //a letter is provided, save it
      spots[i].letter = c ;
    } else {
      //no letter, set to 0
      spots[i].letter = 0 ;
    }
  }
}

//access to the spots by coordinates
Spot Board::operator()(unsigned char l, unsigned char c) const {
  return spots[l*15 + c] ;
}

Spot& Board::operator()(unsigned char l, unsigned char c) {
  return spots[l*15 + c] ;
}

//display on the console
std::ostream& operator<<(std::ostream& out, const Board& b) {

  static const char* grey = "\033[1;90m" ;
  static const char* reset = "\033[1;0m" ;

  //top frame line
  out << "###";
  for(int i = 0; i < 15; ++i) {
    printf("# %d", i);
    if(i < 10) printf(" ");
  }
  out << "####" << std::endl;

  //rows top symbols
  for(unsigned char i = 0; i < 15; ++i) {
    //left frame
    out << "#  " ;
    //columns first line
    for(unsigned char j = 0; j < 15; ++j) {
      //type of the top left corner
      bool above = (i > 0 && (b(i-1,j).letter != 0)) ;
      bool weak_above = (above || (i > 0 && j > 0 && b(i-1,j-1).letter != 0)) ;
      bool below = (b(i,j).letter != 0) ;
      bool weak_below = (below || (j > 0 && b(i, j-1).letter != 0)) ;
      if (weak_above && weak_below) {
        //a letter is placed on both sides
        out << ":" ;
      } else if (weak_above) {
        //letters only above
        out << "'" ;
      } else if (weak_below) {
        //letters only below
        out << "." ;
      } else {
        //no letter around
        out << grey << "+" << reset ;
      }
      //type of the top edge
      if(above && below) {
        //both sides contain letters
        out << "---" ;
      } else if(above || below) {
        //a letter only on one side
        out << "---" ;
      } else {
        //no letter around
        out << "   " ;
      }
      //final top right corner
      if(j == 14) {
        if (above && below) {
          //letters on both sides
          out << ":" ;
        } else if (above) {
          //letter above
          out << "'" ;
        } else if (below) {
          //letter below
          out << "." ;
        } else {
          //no letter around
          out << grey << "+" << reset ;
        }
      }
    }
    if(i < 10)
      printf("  #\n%d  ",i);
    else
      printf("  #\n%d ",i);
    //columns second line
    for(unsigned char j = 0; j < 15; ++j) {
      //type of the left vertical edge
      bool left = (j > 0 && b(i,j-1).letter != 0) ;
      bool right = b(i,j).letter != 0 ;
      if(left || right) {
        //a letter is present at least on one side
        out << "| " ;
      } else {
        //no letter around
        out << "  " ;
      }
      //contents of the spot
      out << b(i,j) << " " ;
      //right vertical edge of the last spot on the line
      if(j == 14) {
        if(right) {
          //a letter is present
          out << "|" ;
        } else {
          //no letter around
          out << " " ;
        }
      }
    }
    //final frame
    out << "  #" << std::endl ;
  }
  //lower part of last line
  out << "#  " ;
  for(unsigned char j = 0; j < 15; ++j) {
    //corner type
    bool above = (b(14,j).letter != 0) ;
    bool weak_above = (above || (j > 0 && b(14,j-1).letter != 0)) ;

    if (weak_above) {
      //a letter is above
      out << "'" ;
    } else {
      //no letter around
      out << grey << "+"<< reset ;
    }
    //edge type
    if(above) {
      //a letter is above
      out << "---" ;
    } else {
      //no letter above
      out << "   " ;
    }
    //last corner type
    if(j == 14) {
      if(above) {
        //a letter is present
        out << "." ;
      } else {
        //no letter around
        out << grey << "+" << reset ;
      }
    }
  }
  //finalize frame
  out << "  #" << std::endl ;
  for(int i = 0; i < 67; ++i) {
    out << "#" ;
  }
  out << std::endl ;

  return out ;
}


std::vector<Position> Board::list_Spots() const
{
  std::vector<Position> spots_valides;

  if((*this)(7,7).letter == 0)
  {
    spots_valides.push_back(Position(7,7));
    return spots_valides;
  }

  
  for (int y = 0; y < 15; y++)
  {
    for (int x = 0; x < 15; x++)
    {
      if((*this)(y, x).letter == 0)
      {
        if((*this)(y, x + 1).letter != 0 && x < 14)
        {
          spots_valides.push_back(Position(x,y));
        }
        else if((*this)(y, x - 1).letter != 0 && x > 0)
        {
          spots_valides.push_back(Position(x,y));
        }
        else if((*this)(y + 1, x).letter != 0 && y < 14)
        {
          spots_valides.push_back(Position(x,y));
        }
        else if((*this)(y - 1, x).letter != 0 && y > 0)
        {
          spots_valides.push_back(Position(x,y));
        }
      }
    }
  }
  return spots_valides;
}

void Board::afficher() const {
  printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
  std::cout << *this << std::endl;
}

/**
 * @brief Vérifie si un lettre à une position forme bien un mot
 * @param board Le board sur lequel on vérifie
 * @param gaddag Le gaddag depuis lequel on va vérifier les noeuds
 * @param position La position qu'on veut vérifier
 * @param lettre La lettre qu'on veut poser à vérifier
 * @param sens Sur quel sens on va vérifier
 * @warning Le sens_vertical est censé être le sens perpendiculaire au sens dans lequel on rajoute le mot
 * @return un entier : -1 si la lettre ne forme pas de mot valide, 0 si c'est une lettre seule et x représentant le nombre de points
 */
int Board::position_correcte(Gaddag gaddag, Position position, char lettre, orientation sens, Points p)
{
	Position position_actuelle = position;
	Noeud* noeud_actuel = gaddag.racine;
  bool plus_passe = false;
  bool mot_valide_trouve = false;
  bool verification_finie = false;
  
	Noeud* prochain_noeud;

  int lettre_verifiee = 0;
  int points = 0;

  char lettre_actuelle = lettre;
  int multiplacteur_de_mot = (*this)(position.y, position.x).bonus.word_factor;
  int multiplicateur_de_lettre = (*this)(position.y, position.x).bonus.letter_factor;

  while(!verification_finie) {
    if(lettre_actuelle == 0)
    {
      if(plus_passe) {
        if(noeud_actuel->terminal || lettre_verifiee == 1){
          mot_valide_trouve = true;

          // Si on ajoute une seule lettre, elle ne forme pas de mot et serait considéré comme faux
          if(lettre_verifiee == 1)
            points = 0;
        }
        verification_finie = true;
      } else {
        prochain_noeud = gaddag.recherche_char('+', noeud_actuel);
        if(prochain_noeud)
        {
          noeud_actuel = prochain_noeud;
          position_actuelle = position;
          plus_passe = true;
          sens == vertical ? position_actuelle.y++ : position_actuelle.x++;
        } else {
          verification_finie = true;
        }
      }
    } else {
        prochain_noeud = gaddag.recherche_char(lettre_actuelle, noeud_actuel);
        if(prochain_noeud)
        {
          if(plus_passe) {
            sens == vertical ? position_actuelle.y++ : position_actuelle.x++;
          } else {
            sens == vertical ? position_actuelle.y-- : position_actuelle.x--;
          }
          lettre_verifiee++;
          points += p.charToLettre(lettre_actuelle).points;
          noeud_actuel = prochain_noeud;
        } else {
          verification_finie = true;
        }
    }

    lettre_actuelle = (*this)(position_actuelle.y, position_actuelle.x).letter;
  }

  if(multiplicateur_de_lettre > 0 && points != 0)
    points += (multiplicateur_de_lettre-1) * p.charToLettre(lettre).points;
  if(multiplacteur_de_mot > 0 && points != 0)
    points *= multiplacteur_de_mot;

  return (mot_valide_trouve ? points : -1);
}