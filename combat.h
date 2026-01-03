#ifndef COMBAT_H
#define COMBAT_H

#include "hero.h"

// Fonction de combat entre deux héros
// Retourne 1 si h1 gagne, 2 si h2 gagne, 0 en cas d'égalité
int combat(Hero* h1, Hero* h2);

#endif // COMBAT_H