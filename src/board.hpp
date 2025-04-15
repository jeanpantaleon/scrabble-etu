#pragma once

#include "spot.hpp"
#include "position.hpp"
#include "noeud.hpp"
#include "gaddag.hpp"
#include "points.hpp"
#include <vector>

#include <iostream>

/* Scrabble board */

struct Board {
  //default initialization of a scrabble board
  Board() ;

  //i/o to files
  void save(std::ostream& out) ;
  void load(std::istream& in) ;

  //access to the spots by coordinates
  Spot operator()(unsigned char l, unsigned char c) const ;
  Spot& operator()(unsigned char l, unsigned char c) ;

  //spots are public, and can therefore also be accessed b index
  Spot spots[225] ;

  std::vector<Position> list_Spots() const;
  void afficher() const;
  int position_correcte(Gaddag gaddag, Position position, char lettre, orientation sens, Points p);
} ;

//board display on the console
std::ostream& operator<<(std::ostream& out, const Board& b) ;
