#ifndef GUERRIER_H
#define GUERRIER_H

#include "hero.h"

class Guerrier : public Hero {
public:
    // Constructeur
    Guerrier(const std::string& nom, int pv, int attaque, int defense, int vitesse);
    
    // Destructeur
    virtual ~Guerrier();
    
    // Méthodes virtuelles redéfinies
    virtual int getClasse() const override;
    virtual int calculerDegats(const Hero& cible) override;
    virtual void perdrePV(int montant) override;
    
    // Constantes pour la classe
    static const int CLASSE_ID = 1;
    static const double BONUS_DEGATS_FAIBLESSE; // +20% dégâts quand PV < 30%
    static const double SEUIL_PV_FAIBLESSE;      // 30% des PV max
};

#endif // GUERRIER_H