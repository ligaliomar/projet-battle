#include "GenererHero.h"
#include "guerrier.h"
#include "mage.h"
#include "Archer.h"
#include <cstdlib>
#include <ctime>

// Fonction pour générer une statistique aléatoire entre 50 et 100
int autresStats() {
    return 50 + rand() % 51; // 50–100
}
Hero* genererHeroAleatoire(){
    int choixClasse = rand() % 3; // 0: Guerrier, 1: Mage, 2: Archer
    int statPrincipale = 80 + rand() % 21; // [80,100]
  
    switch (choixClasse)
    {
    case 0:
        return new Guerrier("GuerrierAleatoire",
                            autresStats(), // pv
                            autresStats(), // attaque
                            statPrincipale, // defense
                            autresStats()  // vitesse
                            );
    case 1:
        return new Mage("MageAleatoire",
                        autresStats(), // pv
                        statPrincipale, // attaque
                        autresStats(), // defense
                        autresStats()  // vitesse
                        );
    case 2:
        return new Archer("ArcherAleatoire",
                          autresStats(), // pv
                          autresStats(), // attaque
                          autresStats(), // defense
                          statPrincipale  // vitesse
                          );
    default:
        return new Guerrier("Guerrier", 100, 50, 50, 50);
    }


}

