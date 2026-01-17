#ifndef COMBAT_H
#define COMBAT_H

#include "hero.h"
#include "Joueur.h"

// Fonction de combat entre deux héros
// Retourne 1 si h1 gagne, 2 si h2 gagne, 0 en cas d'égalité
int combat(Hero* h1, Hero* h2);
// Fonction de combat entre deux équipes de joueurs
int combatEquipes(Joueur& j1, Joueur& j2);
#endif // COMBAT_H
