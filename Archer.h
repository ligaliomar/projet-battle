#ifndef ARCHER_H
#define ARCHER_H

#include "hero.h"
class Archer : public Hero {
    private:
        // Constantes pour la classe
        static const int CLASSE_ID = 3;
        static const int CHANCE_CRITIQUE;  // en %
        static const int MULT_CRITIQUE;     // multiplicateur dégâts si critique
        
    public:
        // Constructeur
        Archer(const std::string& nom , int pv , int attaque , int defense , int vitesse);

        //Destructeur 
        virtual ~Archer();
        
        // Méthodes virtuels redéfinies
         int getClasse() const override; // redéfinis une méthode virtuelle
         int calculerDegats(const Hero& cible) override;
         void perdrePV(int montant) override;

    };
#endif