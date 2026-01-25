/**
 * Implémentation de la génération aléatoire de héros.
 *
 * Crée des héros avec types et statistiques variés pour le jeu de combat.
 *
 * Auteurs : Asmae Zaloufi et Omar Senouci
 */
#include "GenererHero.h"
#include "guerrier.h"
#include "mage.h"
#include "Archer.h"
#include "Assassin.h"
#include <cstdlib>
#include <ctime>
#include <vector>

// Fonction pour choisir un nom stylé
std::string nomAleatoire(int classe) {
    std::vector<std::string> prenoms;
    std::vector<std::string> titres = {" le Hardi", " l'Invaincu", " le Sombre", " le Rapide", " le Sage", " le Redoutable"};

    if (classe == 0) prenoms = {"Grog", "Arthur", "Ragnar", "Conan", "Borg"};
    else if (classe == 1) prenoms = {"Merlin", "Gandalf", "Xerxas", "Aeliana", "Thalès"};
    else prenoms = {"Legolas", "Robin", "Nyx", "Artemis", "Sylvan"};

    return prenoms[rand() % prenoms.size()] + titres[rand() % titres.size()];
}
// Fonction pour générer une statistique aléatoire entre 50 et 100
int autresStats() {
    return 50 + rand() % 51; // 50–100
}
Hero* genererHeroAleatoire(){
    int choixClasse = rand() % 4; // 0: Guerrier, 1: Mage, 2: Archer, 3: Assassin
    int statPrincipale = 80 + rand() % 21; // [80,100]
  
    std::string nom = nomAleatoire(choixClasse);
    switch (choixClasse)
    {
    case 0:
        return new Guerrier(nom,
                            autresStats(), // pv
                            autresStats(), // attaque
                            statPrincipale, // defense
                            autresStats()  // vitesse
                            );
    case 1:
        return new Mage(nom,
                        autresStats(), // pv
                        statPrincipale, // attaque
                        autresStats(), // defense
                        autresStats()  // vitesse
                        );
    case 2:
        return new Archer(nom,
                          autresStats(), // pv
                          autresStats(), // attaque
                          autresStats(), // defense
                          statPrincipale  // vitesse
                          );
    case 3:
        return new Assassin(nom,
                            50 + rand() % 11,   // pv (bas : entre 50 et 60)
                            80 + rand() % 11,   // attaque (toujours haute : 80-90)
                            autresStats(), // defense
                            statPrincipale  // vitesse
                            );
    default:
        return new Guerrier(nom, 100, 50, 50, 50);
    }


}

