/**
 * Implémentation de la classe Mage.
 *
 * Héros spécialisé en magie ignorant 30% de la défense ennemie avec dégâts variables.
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */

#include "mage.h"
#include <cstdlib>
#include <ctime>
#include <algorithm>

// Initialisation des constantes statiques
const double Mage::IGNORE_DEFENSE = 0.3;     // Ignore 30% de la défense ennemie
const double Mage::VARIATION_DEGATS_MIN = 0.7; // Facteur minimum pour les dégâts variables
const double Mage::VARIATION_DEGATS_MAX = 1.3; // Facteur maximum pour les dégâts variables

Mage::Mage(const std::string& nom, int pv, int attaque, int defense, int vitesse)
    : Hero(nom, pv, attaque, defense, vitesse) {
    // L'attaque est la stat principale du mage
    // On pourrait augmenter l'attaque ici si nécessaire
}

Mage::~Mage() {
    // Destructeur
}

int Mage::getClasse() const {
    return CLASSE_ID;
}


int Mage::calculerDegats(const Hero& cible) const {
    
    int defenseEffective = static_cast<int>(cible.getDefense() * (1.0 - IGNORE_DEFENSE));
    int defense = std::max(1, defenseEffective);
    int degatsBase = (attaque * 10) / defense;
    double variation = VARIATION_DEGATS_MIN + (rand() % 61) / 100.0;
    int degatsFinaux = static_cast<int>(degatsBase * variation);
    
    // Bonus : 25% de chance d'appliquer une brûlure
    if (rand() % 100 < 25) {
        const_cast<Hero&>(cible).appliquerBrulure(3); // 3 tours de brûlure
    }
    // S'assurer qu'il y a au moins 5 points de dégât pour un combat plus dynamique
    return (degatsFinaux < 5) ? 5 : degatsFinaux;
}