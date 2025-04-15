#include "board.hpp"
#include "sac_lettres.hpp"
#include "gaddag.hpp"
#include "etat.hpp"
#include "position.hpp"
#include "points.hpp"
#include "joueur_auto.hpp"
#include "joueur_manuel.hpp"
#include "tas_binaire.tpp"

#include <iostream>
#include <sstream>
#include <fstream>

void affiche_menu() {
    std::stringstream menu;
    menu << " - verif (v) : tester les fonctionnalités pour un plateau et un chevalet\n";
    menu << " - show (sh): afficher la planche\n";
    menu << " - export (ex): exporter la planche dans un fichier\n";
    menu << " - jouer (j) : lancer une partie\n";
    menu << " - demo (d) : Une partie de robot devant vous !\n";
    menu << " - stop : arrêter le programme (à tout instant)\n";
    menu << " - help (h) : affiche ce menu\n";
    std::cout << menu.str() << std::endl;
}

void verification(Gaddag gaddag) {
    Board board;
    Points p;

    JoueurAuto testeur = JoueurAuto(7, difficile);

    std::string plateau;
    std::cout << "Rentrez un plateau : ";
    std::cin >> plateau;
    std::stringstream ss;
    ss << plateau;
    board.load(ss);

    std::string rack;
    do {
        std::cout << "Saisissez un chevalet de 7 lettres en majuscules (ex: AGTOEAG) : ";
        std::cin >> rack;
    } while (rack.size() > 7);

    testeur.chevalet.clear();
    for (char c : rack) {
    if(c != '\0')
    testeur.chevalet.push_back(p.charToLettre(c));
    }

    Etat etat_trouve = testeur.trouver_meilleur_coup(board, gaddag);

    if(etat_trouve.points > 0) {
        etat_trouve.afficher_coup();
    } else {
        std::cout << "Aucun coup n'a été trouvé...";
    }
}

void exportation(Board board) {
    std::ofstream sortie("sortie.txt");
    if (sortie.is_open()) {
        board.save(sortie);
        sortie.close();
        std::cout << "État final du plateau écrit dans sortie.txt\n";
    } else {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier sortie.txt\n";
    }
}

Board jouer(Gaddag gaddag, std::vector<Joueur*> joueurs)
{
    int tour = 0;
    SacDeLettres sac_de_lettres = SacDeLettres();
    Board board;
    Joueur * joueur_actuel;
    while(sac_de_lettres.sac.size() > 0) {
      joueur_actuel = joueurs[tour % joueurs.size()];
      joueur_actuel->piocher(sac_de_lettres);
      bool coup_joue;
      do { 
        coup_joue = joueur_actuel->jouer(board, gaddag);
      } while (coup_joue != true);
      board.afficher();
      tour++;
    }
    return board;
}

Board demo(Gaddag gaddag)
{
    std::vector<Joueur*> joueurs = {};
    joueurs.push_back(new JoueurAuto(7, difficile));
    joueurs.push_back(new JoueurAuto(7, facile));
    joueurs.push_back(new JoueurAuto(7, moyen));

    Board retour = jouer(gaddag, joueurs);

    for (Joueur* joueur : joueurs) {
        delete joueur;
    }

    return retour;
}

Board partie(Gaddag gaddag)
{
    std::vector<Joueur*> joueurs = {};
    joueurs.push_back(new JoueurAuto(7, difficile));
    joueurs.push_back(new JoueurManuel());
    
    Board retour = jouer(gaddag, joueurs);

    for (Joueur* joueur : joueurs) {
        delete joueur;
    }
    return retour;
}

int main() {
    Board board ;
    Points p;

    printf("Chargement du dictionnaire...\n");
    Gaddag gaddag = Gaddag();
    gaddag.chargerDict("./data/dico.txt");
    printf("Dictionnaire chargé.\n");

    std::cout << "Bienvenue sur le projet scrabble, voici une liste des commandes :" << std::endl;
    affiche_menu();
    
    std::string saisie_utilisateur;
    do {
        std::cout << "Entrez une commande: ";
        std::cin >> saisie_utilisateur;
        if(saisie_utilisateur == "j" || saisie_utilisateur == "jouer") {
            board = partie(gaddag);
          } else if(saisie_utilisateur == "help" || saisie_utilisateur == "h") {
            affiche_menu();
          } else if(saisie_utilisateur == "show" || saisie_utilisateur == "sh") {
            board.afficher();
          } else if (saisie_utilisateur == "verif" || saisie_utilisateur == "v") {
            verification(gaddag);
          } else if (saisie_utilisateur == "export" ||saisie_utilisateur == "ex") {
            exportation(board);
          } else if (saisie_utilisateur == "demo" ||saisie_utilisateur == "d") {
            board = demo(gaddag);
          }
    } while (saisie_utilisateur != "stop");

    return 0;
}
