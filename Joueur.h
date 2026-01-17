#ifndef JOUEUR_H
#define JOUEUR_H
#include "hero.h"
#include <string>
class Joueur {
private:
    std::string nom;
    Hero* hero[6]; // tableau de pointeurs vers des héros
    Hero* equipe[3]; // équipe de 3 héros pour le combat
      int nbEquipe; // Compteur du nombre de héros dans l'équipe
public:
    // Constructeur
    Joueur(const std::string& nom);
    // Destructeur
    ~Joueur();
    // Méthodes 
    std::string getNom() const;
    Hero* getHero(int index) const;
    Hero* getEquipe(int index) const;
    int getNbEquipe() const;
    void ajouterHero(Hero* h);
    void selectionnerEquipe();
    // méthode pour remplir aléatoirement les héros
    void genererEquipeAleatoire();

};
#endif // JOUEUR_H