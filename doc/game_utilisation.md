# Guide d'utilisation du Bot Gomoku avec Liskvork/Piskvork

## 1. Tests Rapides (Sans GUI)

### Test basique du protocole
```bash
./test_basic.sh
```

### Test avec simulation de partie
```bash
./test_game.sh
```

### Test manuel interactif
```bash
./pbrain-gomoku-ai
# Puis tapez les commandes manuellement :
START 20
ABOUT
BEGIN
TURN 11,11
END
```

## 2. Utilisation avec Piskvork (Interface Graphique)

### Option A: Télécharger Piskvork pré-compilé

1. **Windows**: Téléchargez depuis [GitHub Releases](https://github.com/wind23/piskvork/releases)
2. **Linux**: Compilez depuis les sources ou utilisez Wine

### Option B: Utiliser Piskvork avec Wine (Linux)

```bash
# Installer Wine
sudo apt install wine64

# Télécharger Piskvork Windows
wget https://github.com/wind23/piskvork/releases/download/v3.0/piskvork.zip
unzip piskvork.zip
cd piskvork

# Lancer Piskvork
wine piskvork.exe
```

### Configuration dans Piskvork

1. Lancez Piskvork
2. Menu **Players** → **Edit Players**
3. Cliquez sur **Add**
4. Remplissez:
   - **Name**: Votre Bot (nom de votre choix)
   - **Command**: Chemin COMPLET vers votre binaire
     ```
     /home/elias/Bureau/projet_epitech/gomoku/G-AIA-500-LYN-5-1-gomoku-16/pbrain-gomoku-ai
     ```
   - **Type**: Cochez "Brain"
   - Laissez les autres options par défaut
5. Cliquez **OK**

### Lancer une partie

1. Menu **Game** → **New Game**
2. **Player 1**: Sélectionnez votre bot
3. **Player 2**: Sélectionnez "Human" ou un autre bot
4. Cliquez **OK** pour commencer

## 3. Alternative: Utiliser un Game Manager Web

Si vous ne voulez pas installer Piskvork, vous pouvez tester votre bot avec un manager en ligne de commande:

### Créer un simulateur Python simple

```python
#!/usr/bin/env python3
# save as: game_manager.py

import subprocess
import sys

def run_game():
    proc = subprocess.Popen(
        ['./pbrain-gomoku-ai'],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        bufsize=1
    )

    def send_command(cmd):
        print(f">>> {cmd}")
        proc.stdin.write(cmd + '\n')
        proc.stdin.flush()
        response = proc.stdout.readline().strip()
        print(f"<<< {response}")
        return response

    send_command("START 20")
    send_command("ABOUT")
    send_command("BEGIN")

    # Jouer quelques coups
    moves = ["11,11", "9,9", "12,12"]
    for move in moves:
        response = send_command(f"TURN {move}")
        print(f"Bot joue: {response}\n")

    send_command("END")
    proc.terminate()

if __name__ == "__main__":
    run_game()
```

Puis lancez:
```bash
chmod +x game_manager.py
./game_manager.py
```

## 4. Débogage

### Voir les logs du bot
```bash
./pbrain-gomoku-ai 2> debug.log
# Dans un autre terminal:
tail -f debug.log
```

### Tester un scénario spécifique
Créez un fichier `scenario.txt`:
```
START 20
BOARD
10,10,1
11,11,2
10,11,1
11,12,2
DONE
END
```

Puis:
```bash
cat scenario.txt | ./pbrain-gomoku-ai
```

## 5. Problème avec Liskvork (version Zig)

Liskvork (la version moderne en Zig) a un problème de compatibilité avec Zig 0.16.0-dev.
**Solutions**:

### Solution 1: Utiliser Piskvork classique (recommandé)
- Plus stable
- Interface graphique éprouvée
- Compatible avec tous les bots

### Solution 2: Télécharger un binaire pré-compilé de Liskvork
```bash
# Vérifier les releases sur le dépôt officiel
# https://git.sr.ht/~emneo/liskvork
```

### Solution 3: Downgrade Zig (si vraiment nécessaire)
```bash
# Installer Zig 0.13.0 au lieu de 0.16.0
wget https://ziglang.org/download/0.13.0/zig-linux-x86_64-0.13.0.tar.xz
tar xf zig-linux-x86_64-0.13.0.tar.xz
cd G-AIA-500_liskvork
../zig-linux-x86_64-0.13.0/zig build
./zig-out/bin/liskvork
```

## 6. Commandes du Protocole

Votre bot comprend ces commandes:

| Commande | Description | Réponse |
|----------|-------------|---------|
| `START <size>` | Initialise le plateau | `OK` ou `ERROR` |
| `BEGIN` | Le bot commence | `x,y` (position) |
| `TURN x,y` | L'adversaire joue en x,y | `x,y` (réponse du bot) |
| `BOARD` | Envoie un plateau complet | `x,y` après `DONE` |
| `INFO <key> <value>` | Information | (ignoré) |
| `ABOUT` | Info sur le bot | Nom, version, auteur |
| `END` | Fin de partie | (termine) |

## 7. Vérification avant soumission

```bash
# Compilation propre
make fclean
make

# Le binaire doit exister
ls -lh pbrain-gomoku-ai

# Test du protocole
./test_basic.sh
./test_game.sh

# Vérifier qu'il n'y a pas d'erreur
echo "START 20" | ./pbrain-gomoku-ai 2>&1 | grep -i error
```

## 8. Pour participer au tournoi Brawl (optionnel)

```bash
# Créer le fichier .brawl avec le nom de votre bot (5-16 caractères)
echo "SuperBot2000" > .brawl

# IMPORTANT: Modifier le Makefile pour que clean ne supprime PAS le binaire
# Actuel:
#   fclean: clean
#       rm -f $(NAME)
#
# À changer en:
#   fclean: clean
#       # rm -f $(NAME)  # Ne pas supprimer pour Brawl

# Tester que tout fonctionne
make
./test_basic.sh

# Push sur le dépôt git
git add .brawl
git commit -m "Add Brawl tournament entry"
git push
```

Visitez ensuite: https://gomoku.epitest.eu

## Résumé

✅ Votre bot fonctionne correctement
✅ Les tests passent
✅ Pour jouer visuellement: Utilisez **Piskvork** (plus facile que Liskvork)
✅ Pour tester rapidement: Utilisez les scripts `test_basic.sh` et `test_game.sh`
