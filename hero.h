#ifndef HERO_H
#define HERO_H

#include <string>

class Hero {
protected:
    std::string nom;
    int pv;
    int pvMax;  // permet d'implémenter la règle 3 (réinitialisation des PV après combat)
    int attaque;
    int defense;
    int vitesse;
    bool estVivant; //évite de vérifier pv <= 0 partout 

public:
    // Constructeur
    Hero(const std::string& nom, int pv, int attaque, int defense, int vitesse);
    
    // Destructeur virtuel
    virtual ~Hero();
    
    // Méthodes d'accès
    std::string getNom() const;
    int getPv() const;
    int getPvMax() const;
    int getAttaque() const;
    int getDefense() const;
    int getVitesse() const;
    bool getEstVivant() const;
    
    // Méthodes de modification
    void setPv(int nouveauPv);
    void setEstVivant(bool vivant);
    
    // Méthodes de combat
    virtual int getClasse() const = 0;
    virtual int calculerDegats(const Hero& cible) ;
    virtual void perdrePV(int montant);
    virtual void effetDebutTour() {}  // Optionnel
    virtual void effetFinTour() {}    // Optionnel
    
    // Méthode d'affichage
    void afficherStats() const;
    
    // Méthode pour vérifier si le héros est vaincu
    bool estVaincu() const;
    
    // Méthode pour réinitialiser les PV
    void reinitialiserPV();
};

#endif // HERO_H