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

int Mage::calculerDegats(const Hero& cible) {
    // Le mage ignore 30% de la défense ennemie
    int defenseEffective = static_cast<int>(cible.getDefense() * (1.0 - IGNORE_DEFENSE));
    
    // Formule de base pour les dégâts avec défense effective réduite
    double degatsBase = static_cast<double>(attaque) / std::max(1, defenseEffective / 10);
    
    // Facteur aléatoire pour les dégâts plus variables (entre 0.7 et 1.3)
    double variation = VARIATION_DEGATS_MIN +
                      (static_cast<double>(rand() % 60) / 100.0); // 0.0 à 0.6
    
    int degatsFinaux = static_cast<int>(degatsBase * variation);
    
    // S'assurer qu'il y a au moins 5 points de dégât pour un combat plus dynamique
    return (degatsFinaux < 5) ? 5 : degatsFinaux;
}