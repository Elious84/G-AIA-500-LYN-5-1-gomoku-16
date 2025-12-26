# Gomoku AI - EPITECH Project

Bot intelligent pour le jeu Gomoku (Five in a Row) utilisant l'algorithme Minimax avec élagage Alpha-Beta.

## Compilation

```bash
make        # Compile le projet
make clean  # Supprime les fichiers objets
make fclean # Supprime tout (objets + binaire)
make re     # Recompile tout
```

## Utilisation

### Avec piskvork (Game Manager)

1. Télécharge piskvork depuis [GitHub](https://github.com/wind23/piskvork)
2. Lance piskvork
3. Configure un nouveau joueur avec le chemin vers `./pbrain-gomoku-ai`
4. Joue !

### Test basique du protocole

```bash
./test_basic.sh
```

## Architecture du projet

```
.
├── Makefile                # Compilation
├── include/
│   ├── Move.hpp           # Structure pour les coups (x, y)
│   ├── Board.hpp          # Gestion du plateau 20x20
│   ├── Protocol.hpp       # Protocole de communication
│   └── AI.hpp             # Algorithme Minimax + Alpha-Beta
└── src/
    ├── main.cpp           # Point d'entrée
    ├── Board.cpp          # Logique du plateau
    ├── AI.cpp             # Intelligence artificielle
    └── Protocol.cpp       # Communication avec le game manager
```

## Algorithme actuel : Minimax + Alpha-Beta

L'IA utilise :

1. **Détection immédiate** (avant Minimax) :
   - Coup gagnant direct
   - Blocage de l'adversaire
   - Création de menaces (alignements de 3-4)

2. **Minimax avec Alpha-Beta** :
   - Profondeur : 4 coups
   - Élagage pour optimiser les performances
   - Fonction d'évaluation basée sur :
     - Nombre de pierres alignées
     - Extrémités ouvertes
     - Patterns dangereux

3. **Optimisations** :
   - Zone de jeu réduite (ne considère que les cases proches des pierres)
   - Détection de victoire rapide
   - Évaluation progressive des positions

## Performance actuelle

- **Temps par coup** : < 1 seconde (limite : 5 secondes)
- **Mémoire** : ~10 MB (limite : 70 MB)
- **Profondeur** : 4-5 coups
- **Niveau** : Moyen (devrait valider le projet)

## Comment améliorer l'IA pour le classement

### Optimisations rapides (gain ~20%)

1. **Augmenter la profondeur adaptative** :
   ```cpp
   // Dans AI.hpp
   int getDepth() {
       if (board.getMoveCount() < 10) return 6;
       if (board.getMoveCount() < 20) return 5;
       return 4;
   }
   ```

2. **Meilleure fonction d'évaluation** :
   - Détecter les doubles menaces
   - Évaluer les patterns spécifiques (4-3, 3-3, etc.)
   - Tenir compte de la position centrale

3. **Tri des coups** :
   - Évalue les coups prometteurs en premier
   - Améliore l'élagage alpha-beta

### Pour viser le TOP 10 : Monte-Carlo Tree Search (MCTS)

Si tu veux vraiment dominer le classement, implémente MCTS :

**Avantages** :
- Meilleure exploration de l'arbre
- Utilise au mieux les 5 secondes disponibles
- Pas besoin de fonction d'évaluation complexe

**Inconvénients** :
- Plus complexe à implémenter
- Requiert plus de temps de développement

## Contraintes du projet

- **Temps** : 5 secondes max par coup
- **Mémoire** : 70 MB max
- **Bibliothèques** : Uniquement la stdlib C++
- **Plateau** : 20x20
- **Victoire** : 5 pierres alignées

## Debugging

Les logs sont affichés sur `stderr` :
```bash
./pbrain-gomoku-ai 2> debug.log
```

## Brawl Tournament (Optionnel)

Pour participer au tournoi :

1. Crée un fichier `.brawl` à la racine :
   ```bash
   echo "MonSuperBot" > .brawl
   ```

2. **Important** : Modifie le Makefile pour que `make clean` ne supprime PAS le binaire !
   ```makefile
   clean:
       rm -f $(OBJ)
       # Ne PAS supprimer pbrain-gomoku-ai
   ```

3. Push ton code et visite https://gomoku.epitest.eu

## Auteurs

EPITECH Project - G-AIA-500
