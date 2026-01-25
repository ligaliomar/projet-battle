# ⚔️ Dungeon Auto-Battle

Un jeu de combat automatique en C++ où deux joueurs créent des équipes de héros qui s'affrontent dans des batailles épiques !

**Auteurs** : Asmae Zaloufi et Omar Senouci

---

## 📋 Table des matières
1. [Vue d'ensemble](#vue-densemble)
2. [Compilation et exécution](#compilation-et-exécution)
3. [Description des classes](#description-des-classes)
4. [Guide de jeu](#guide-de-jeu)

---

## 🎮 Vue d'ensemble

Dungeon Auto-Battle est un jeu où chaque joueur dispose d'une réserve de 6 héros et en sélectionne 3 pour combattre. Les héros possèdent 4 classes différentes avec des bonus spéciaux uniques :

- **Guerrier** : Bonus de dégâts quand les PV sont faibles
- **Mage** : Ignore 30% de la défense ennemie
- **Archer** : Coup critique et esquive
- **Assassin** : Bonus de dégâts au premier coup

Les combats sont automatiques : les héros s'affrontent selon leur vitesse, et les dégâts sont calculés dynamiquement.

---

## 🔧 Compilation et exécution

### Prérequis
- Compilateur C++ (MinGW g++)
- Système d'exploitation : Windows

### Compilation simple

```bash
cd c:\L3info\c++\Projet\projetCombat\projetCombat
g++ *.cpp -o main.exe
main.exe
```

### Exécution
Une fois compilé, lancez simplement :
```bash
main.exe
```

---

## 📚 Description des classes

### Classe abstraite : Hero
Classe de base pour tous les héros. Définit les caractéristiques communes :

**Attributs** :
- `nom` : Nom du héros
- `pv` / `pvMax` : Points de vie actuels et maximum
- `attaque` : Valeur d'attaque
- `defense` : Valeur de défense
- `vitesse` : Valeur de vitesse (détermine l'ordre des tours)
- `estVivant` : État du héros

**Méthodes principales** :
- `getClasse()` : Retourne l'identifiant de la classe (virtuelle pure)
- `calculerDegats(const Hero& cible)` : Calcule les dégâts selon la classe
- `perdrePV(int montant)` : Soustrait des PV au héros
- `afficherStats()` : Affiche les statistiques
- `estVaincu()` : Vérifie si le héros est mort (PV ≤ 0)

---

### Guerrier
**Bonus** : +20% dégâts quand PV < 30% (transformer la faiblesse en force)

**Statistiques** :
- Défense élevée (stat principale)
- Réduit de 10% les dégâts reçus
- Bonus de dégâts quand la santé est critique

**Exemple** :
```cpp
Guerrier conan("Conan", 100, 80, 90, 60);
```

---

### Mage
**Bonus** : Ignore 30% de la défense ennemie + dégâts variables (0.7x à 1.3x)

**Statistiques** :
- Attaque très élevée (stat principale)
- Défense moyenne
- Dégâts magiques imprévisibles

**Exemple** :
```cpp
Mage gandalf("Gandalf", 70, 100, 50, 80);
```

---

### Archer
**Bonus** : 25% coup critique (x2) + 15% esquive

**Statistiques** :
- Vitesse très élevée (stat principale)
- Attaque haute
- Peut esquiver des attaques

**Exemple** :
```cpp
Archer legolas("Legolas", 80, 85, 60, 100);
```

---

### Assassin
**Bonus** : +50% dégâts au premier coup + 15% esquive

**Statistiques** :
- Vitesse maximale (attaque en premier)
- Attaque très haute
- PV faibles (fragile mais mortel)

**Exemple** :
```cpp
Assassin nyx("Nyx", 55, 85, 50, 95);
```

---

### Classe Joueur
Gère l'équipe d'un joueur.

**Attributs** :
- `nom` : Nom du joueur
- `hero[6]` : Réserve de 6 héros
- `equipe[3]` : Équipe de combat (3 héros)
- `nbEquipe` : Nombre de héros en combat

**Méthodes** :
- `getNom()` : Retourne le nom du joueur
- `getHero(int index)` : Retourne un héros de la réserve
- `getEquipe(int index)` : Retourne un héros de l'équipe
- `getNbEquipe()` : Retourne le nombre de héros en équipe
- `ajouterHero(Hero* h)` : Ajoute un héros à la réserve
- `selectionnerEquipe()` : Sélectionne les 3 premiers héros pour le combat
- `selectionnerEquipeInteractive()` : Permet au joueur de choisir interactivement 3 héros parmi les 6 générés
- `genererEquipeAleatoire()` : Génère 6 héros aléatoires

---

### Fonctions de combat (combat.h / combat.cpp)

#### `combat(Hero* h1, Hero* h2)`
Simule un duel entre deux héros.

**Paramètres** :
- `h1`, `h2` : Pointeurs vers les deux héros

**Retour** :
- `1` si h1 gagne
- `2` si h2 gagne
- `0` en cas d'égalité

**Déroulement** :
1. Détermination de l'attaquant selon la vitesse
2. Boucle tant que les deux héros sont vivants :
   - Calcul des dégâts
   - Application des dégâts au défenseur
   - Affichage de la barre de vie
   - Échange des rôles
3. Affichage du vainqueur
4. Réinitialisation des PV du gagnant

---

#### `combatEquipes(Joueur& j1, Joueur& j2)`
Simule un combat d'équipe (3v3).

**Paramètres** :
- `j1`, `j2` : Références aux deux joueurs

**Retour** :
- `1` si l'équipe du joueur 1 gagne
- `2` si l'équipe du joueur 2 gagne
- `0` en cas d'égalité

**Déroulement** :
1. Combats successifs 1v1 entre les équipes
2. Le gagnant d'un duel continue, le perdant est éliminé
3. Tant qu'il reste des héros dans les deux équipes
4. Affichage du résultat final

---

#### `afficherBarreVie(int pvActuels, int pvMax)`
Affiche une barre de vie ASCII.

**Affichage** :
```
Héros : ████████░░░░░░░░░░  75/100
```

---

## 🎮 Guide de jeu

### Lancement du jeu
1. Exécutez `main.exe`
2. Un menu s'affiche avec trois options :
   - `[1]` Nouvelle Partie
   - `[2]` Mode Tournoi
   - `[3]` Quitter

### Nouvelle Partie (Mode 1v1)
1. **Entrez vos noms** : Chaque joueur rentre son nom
2. **Génération des équipes** : 6 héros sont générés aléatoirement pour chaque joueur
   - Chaque héros reçoit une classe aléatoire (Guerrier, Mage, Archer, Assassin)
   - Les statistiques sont générées aléatoirement (50-100)
3. **Sélection interactive des héros** : Chaque joueur choisit 3 héros parmi les 6 générés
4. **Affichage des équipes** : Visualisez les héros sélectionnés avec leurs stats
5. **Début du combat** : Les deux équipes s'affrontent

### Pendant le combat
- Les héros attaquent selon leur vitesse
- Chaque attaque affiche les dégâts infligés et la barre de vie restante
- Les bonus de classe s'appliquent automatiquement :
  - Guerrier : +20% dégâts si PV < 30%
  - Mage : Ignore 30% défense + dégâts variables
  - Archer : Coup critique 25% (x2) + Esquive 15%
  - Assassin : +50% dégâts au premier coup + Esquive

### Mode Tournoi (3-4 joueurs)
1. **Nombre de joueurs** : Choisissez entre 3 ou 4 participants
2. **Entrée des noms** : Chaque joueur entre son nom
3. **Génération et sélection** : Chaque joueur génère 6 héros et en choisit 3 interactivement
4. **Arbre du tournoi** :
   - **4 joueurs** : Demi-finale 1 (J1 vs J2) + Demi-finale 2 (J3 vs J4) + Grande Finale
   - **3 joueurs** : Demi-finale (J1 vs J2) + Finale (Vainqueur vs J3) - Mode "King of the Hill"
5. **Affichage du Champion** : Le champion ultime est couronné 👑

### Résultats
À la fin du combat, le jeu affiche :
- État de chaque héros (vivant ✓ ou vaincu ✗)
- Nombre de survivants par équipe
- Équipe gagnante 🏆

---

## 🎲 Système de génération des héros

Chaque héros aléatoire reçoit :
- **Nom** : Généré aléatoirement avec un prénom et un titre
- **Classe** : Choisie aléatoirement (Guerrier, Mage, Archer, Assassin)
- **Statistiques** :
  - PV : 50-100 (sauf Assassin : 50-60)
  - Attaque : 50-100 (sauf Assassin : 80-90)
  - Défense : 50-100
  - Vitesse : 50-100 (une stat est toujours haute : 80-100, c'est la stat principale)

---

## 🔢 Formules de dégâts

### Dégâts de base
```
dégâts = (attaque × 10) / défense
facteur aléatoire : 0.8 à 1.2
dégâts finaux = dégâts × facteur aléatoire
minimum : 5 dégâts
```

### Bonus par classe
- **Guerrier** : `dégâts × 1.2` si PV < 30% de PVMax
- **Mage** : Défense effective = défense × 0.7, facteur aléatoire 0.7-1.3
- **Archer** : `dégâts × 2` si critique (25% de chance)
- **Assassin** : `dégâts × 1.5` si PV ennemi = PVMax

---

## 📁 Structure du projet

```
projetCombat/
├── hero.h / hero.cpp              # Classe abstraite Hero
├── guerrier.h / Guerrier.cpp      # Classe Guerrier
├── mage.h / Mage.cpp              # Classe Mage
├── Archer.h / Archer.cpp          # Classe Archer
├── Assassin.h / Assassin.cpp      # Classe Assassin
├── Joueur.h / Joueur.cpp          # Classe Joueur
├── combat.h / combat.cpp          # Fonctions de combat
├── genererHero.h / genererHero.cpp # Génération aléatoire
├── main.cpp                        # Point d'entrée du jeu
└── README.md                       # Ce fichier
```

---

## 💡 Exemple de partie

```
============================================================
                    ⚔️  DUNGEON AUTO-BATTLE  ⚔️
============================================================
                Un combat épique vous attend !

                    [1] Nouvelle Partie
                    [2] Mode Tournoi
                    [3] Quitter

Votre choix : 2

============================================================
                    🏆 MODE TOURNOI 🏆
============================================================

Combien de joueurs participent ? (3 ou 4) : 3
Nom du Joueur 1 : Alice
Nom du Joueur 2 : Bob
Nom du Joueur 3 : Charlie

>>> Selection de l'equipe de Alice <<<
Selectionnez 3 heros parmi les 6 disponibles (entrez le numero 1-6):

─────────────────────────────────────────────────────────────
[1] Guerrier - Conan l'Invaincu (PV: 70)
[2] Guerrier - Borg le Rapide (PV: 55)
[3] Assassin - Robin le Rapide (PV: 58)
[4] Archer - Robin le Sombre (PV: 61)
[5] Mage - Xerxas le Sombre (PV: 78)
[6] Mage - Thalès le Sage (PV: 87)
─────────────────────────────────────────────────────────────

Heros 1/3 - Numero du heros a choisir (1-6) : 1
Heros 2/3 - Numero du heros a choisir (1-6) : 2
Heros 3/3 - Numero du heros a choisir (1-6) : 5

✓ Equipe finalisee avec succes !

[Même processus pour Bob et Charlie...]

🥊 DEMI-FINALE 🥊
[Alice combat Bob...]

Le dernier challenger Charlie entre en lice !

🔥 LA FINALE 🔥
[Vainqueur affronte Charlie...]

============================================================
👑 LE CHAMPION ULTIME EST : Alice 👑
============================================================
```

---

## 🐛 Dépannage

### Erreur : "Erreur : un des héros est nul"
→ Assurez-vous que les équipes sont générées correctement

### Caractères spéciaux mal affichés
→ Exécutez avec : `main.exe` (Windows gère déjà l'UTF-8)

### Crash pendant le combat
→ Vérifiez que les héros sont bien alloués dynamiquement

---

## 📝 Notes pour les développeurs

- Toutes les classes héritent de `Hero`
- Les méthodes virtuelles `calculerDegats()` et `perdrePV()` sont redéfinies pour chaque classe
- Les effets `effetDebutTour()` et `effetFinTour()` peuvent être implémentés pour des bonus spéciaux
- La mémoire est gérée dynamiquement (allocation avec `new`, libération avec `delete`)

---

## ✅ Fonctionnalités complètes

- ✅ 4 classes de héros avec bonus uniques
- ✅ Génération aléatoire de héros
- ✅ Système de combat 1v1 et équipe (3v3)
- ✅ Mode Tournoi multi-joueurs (3-4 joueurs)
- ✅ Sélection interactive des équipes
- ✅ Affichage dynamique de la barre de vie
- ✅ Affichage détaillé du combat (stats attaque/défense, PV avant/après)
- ✅ Menu de jeu avec boucle principale améliorée
- ✅ Gestion correcte des noms de joueurs (std::cin.ignore())
- ✅ Calcul des dégâts avec bonus de classe
- ✅ Statistiques complètes par héros
- ✅ Support des caractères spéciaux UTF-8 (Windows)

---

**Bon jeu ! ⚔️**
