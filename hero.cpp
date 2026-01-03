#include "hero.h"
#include <iostream>

Hero::Hero(const std::string& nom, int pv, int attaque, int defense, int vitesse)
    : nom(nom), pv(pv), pvMax(pv), attaque(attaque), defense(defense), vitesse(vitesse), estVivant(true) {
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