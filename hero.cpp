/**
 * Implémentation de la classe Hero (classe de base abstraite).
 *
 * Contient les implémentations des getters, setters et méthodes utilitaires
 * communes à tous les héros.
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */

#include "hero.h"
#include <iostream>

/**
 * Constructeur initialisant tous les attributs du héros.
 */
Hero::Hero(const std::string& nom, int pv, int attaque, int defense, int vitesse)
    : nom(nom), pv(pv), pvMax(pv), attaque(attaque), defense(defense), vitesse(vitesse), estVivant(true),
      estSaignant(false), toursSaignement(0),
      aBouclier(false), toursBouclier(0),
      estBrule(false), toursBrulure(0), aPotion(true) {
}

Hero::~Hero() {
    // Destructeur virtuel
}

std::string Hero::getNom() const {
    return nom;
}

int Hero::getPv() const {
    return pv;
}

int Hero::getPvMax() const {
    return pvMax;
}

int Hero::getAttaque() const {
    return attaque;
}

int Hero::getDefense() const {
    return defense;
}

int Hero::getVitesse() const {
    return vitesse;
}

bool Hero::getEstVivant() const {
    return estVivant;
}

void Hero::setPv(int nouveauPv) {
    pv = nouveauPv;
    if (pv <= 0) {
        pv = 0;
        estVivant = false;
    }
}

void Hero::setEstVivant(bool vivant) {
    estVivant = vivant;
}

void Hero::appliquerSaignement(int tours) {
    estSaignant = true;
    toursSaignement = tours;
    std::cout << "    🩸 " << nom << " saigne ! (" << tours << " tours)" << std::endl;
}

void Hero::appliquerBouclier(int tours) {
    aBouclier = true;
    toursBouclier = tours;
    std::cout << "    🛡️ " << nom << " active un bouclier ! (" << tours << " tours)" << std::endl;
}

void Hero::appliquerBrulure(int tours) {
    estBrule = true;
    toursBrulure = tours;
    std::cout << "    🔥 " << nom << " brûle ! (" << tours << " tours)" << std::endl;
}

void Hero::effetDebutTour() {
    // Vérifier si le héros doit utiliser sa potion (PV < 40%)
    if (aPotion && pv < pvMax * 0.4) {
        utiliserPotion();
    }
    // Gérer le saignement
    if (estSaignant) {
        int degats = pvMax * 0.05;
        std::cout << "    🩸 " << nom << " perd " << degats << " PV (saignement)" << std::endl;
        perdrePV(degats);
        toursSaignement--;
        if (toursSaignement <= 0) {
            estSaignant = false;
        }
    }
    
    // Gérer la brûlure
    if (estBrule) {
        int degats = pvMax * 0.08;
        std::cout << "    🔥 " << nom << " subit " << degats << " dégâts (brûlure)" << std::endl;
        perdrePV(degats);
        toursBrulure--;
        if (toursBrulure <= 0) {
            estBrule = false;
        }
    }
}

void Hero::effetFinTour() {
    // Gérer le bouclier
    if (aBouclier) {
        toursBouclier--;
        if (toursBouclier <= 0) {
            aBouclier = false;
            std::cout << "    ✗ Le bouclier de " << nom << " disparaît" << std::endl;
        }
    }
}


void Hero::utiliserPotion() {
    if (aPotion && pv < pvMax) {  // Si le héros a une potion ET n'est pas à 100% PV
        int soin = 50;
        pv += soin;
        if (pv > pvMax) pv = pvMax;  // Ne pas dépasser les PV max
        
        std::cout << "    🧪 " << nom << " utilise une Potion ! (+" << soin << " PV)" << std::endl;
        aPotion = false;  // La potion est consommée
    }
}

int Hero::calculerDegats(const Hero& cible) const {
     // Défense minimum de 1 pour éviter division par zéro
    int defense = cible.getDefense();
    if (defense < 1) {
        defense = 1;
    }
    
    // Dégâts de base : (Attaque × 10) / Défense
    int degatsBase = (attaque * 10) / defense;
    
    // Facteur aléatoire entre 0.8 et 1.2
    double facteurAleatoire = 0.8 + (rand() % 41) / 100.0;
    
    // Application du facteur aléatoire
    int degats = (int)(degatsBase * facteurAleatoire);
    
    // Si la cible a un bouclier, réduire les dégâts
    if (cible.aBouclier) {
        degats = degats * 0.5; // 50% de réduction
        std::cout << "    🛡️ Bouclier actif ! Dégâts réduits de moitié" << std::endl;
    }

    // Minimum 5 dégâts
    if (degats < 5) {
        degats = 5;
    }
    return degats;
}

void Hero::perdrePV(int montant) {
    pv -= montant;
    if (pv <= 0) {
        pv = 0;
        estVivant = false;
    }
}



void Hero::afficherStats() const {
    std::cout << "Nom: " << nom << std::endl;
    std::cout << "PV: " << pv << "/" << pvMax << std::endl;
    std::cout << "Attaque: " << attaque << std::endl;
    std::cout << "Defense: " << defense << std::endl;
    std::cout << "Vitesse: " << vitesse << std::endl;
    std::cout << "Statut: " << (estVivant ? "Vivant" : "Vaincu") << std::endl;
}

bool Hero::estVaincu() const {
    return !estVivant;
}

void Hero::reinitialiserPV() {
    pv = pvMax;
    estVivant = true;
}