/**
 * Implémentation de la classe Archer.
 *
 * Héros spécialisé en attaques de précision avec coup critique et esquive.
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */

#include "Archer.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

// Initialisation des constantes statiques
const int Archer::CHANCE_CRITIQUE = 20;  // 20%
const int Archer::MULT_CRITIQUE = 2;   // Dégâts x2 si critique


Archer::Archer(const std::string& nom, int pv, int attaque, int defense, int vitesse)
    : Hero(nom, pv, attaque, defense, vitesse) {
        // la vitesse est la stat principale de l'archer
        // On pourrait augmenter la vitesse ici si nécessaire
}
Archer::~Archer(){
    // Destructeur
}

int Archer::getClasse() const{
    return CLASSE_ID;
}


int Archer::calculerDegats(const Hero& cible) const {
     // Réutilise la formule de base de Hero (division + aléatoire)
    int degats = Hero::calculerDegats(cible);
    
    // Coup critique : 20% de chance
    int chanceCritique = rand() % 100;
    if (chanceCritique < CHANCE_CRITIQUE) {
        degats *= MULT_CRITIQUE;
        std::cout << "Coup critique de l'Archer " << getNom() << " !" << std::endl;

        //Bonus : Les coups critiques causent un saignement
        const_cast<Hero&>(cible).appliquerSaignement(2); // 2 tours
    }
    return degats;
}
    void Archer::perdrePV(int montant) {
       double chanceEsquive =10.0 + (vitesse / 10.0); // La vitesse augmente les chances d'esquive
       int tirage = rand() % 100;
       if (tirage < chanceEsquive) {
           std::cout << "L'Archer " << getNom() << " a esquivé l'attaque !" << std::endl;
           return; // Ne perd pas de PV
       } else {
           Hero::perdrePV(montant);
       }

    }



