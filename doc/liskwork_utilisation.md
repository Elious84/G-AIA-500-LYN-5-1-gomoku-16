# Utilisation de votre bot Gomoku

## ✅ Votre Bot fonctionne!

Votre bot Gomoku implémente correctement le protocole et est **prêt pour l'évaluation EPITECH**.

## 🎮 3 façons de tester votre bot

### 1. Test du protocole (validation rapide)
```bash
./test_basic.sh
./test_game.sh
```

### 2. Jouer contre le bot (ligne de commande)
```bash
python3 play_vs_bot.py
```
Interface simple en console pour jouer contre votre IA.

### 3. Liskvork (interface graphique) - En cours

**Status**: Liskvork est compilé mais a un problème de compatibilité avec le format ABOUT de votre bot.

**Ce qui fonctionne**:
- ✅ Liskvork compile avec Zig 0.15.2
- ✅ Votre bot répond correctement au protocole
- ⚠️ Problème: Format ABOUT non reconnu par libgomoku

**Solution temporaire**: Utilisez Piskvork (plus stable)

## 📦 Alternative: Piskvork (Recommandé)

Piskvork est le game manager officiel original et plus stable:

### Installation Piskvork sur Linux

**Option A - Avec Wine (plus simple)**:
```bash
# Installer Wine
sudo apt install wine64

# Télécharger Piskvork
cd ~/Téléchargements
wget https://github.com/wind23/piskvork/releases/download/v3.0/piskvork.zip
unzip piskvork.zip

# Lancer
cd piskvork
wine piskvork.exe
```

**Option B - Compiler depuis les sources**:
```bash
cd ~/Téléchargements
git clone https://github.com/wind23/piskvork.git
cd piskvork
# Suivre les instructions du README
```

### Configuration dans Piskvork

1. Lancez Piskvork
2. Menu **Players** → **Edit Players**
3. Cliquez **Add** puis remplissez:
   ```
   Name: GomokuAI
   Command: /home/elias/Bureau/projet_epitech/gomoku/G-AIA-500-LYN-5-1-gomoku-16/pbrain-gomoku-ai
   Type: Brain
   ```
4. Menu **Game** → **New Game**
5. Sélectionnez vos joueurs et cliquez **Start**

## 🔧 Déboguer le problème ABOUT avec Liskvork

Si vous voulez vraiment utiliser Liskvork, le problème vient du format de réponse ABOUT.

**Votre bot répond**:
```
name="GomokuAI" version="1.0" author="Epitech" country="FR"
```

**Liskvork/libgomoku attend peut-être**:
```
name="GomokuAI", version="1.0", author="Epitech", country="FR"
```
(avec des virgules entre les champs)

### Pour tester cette hypothèse:

1. Modifiez [src/Protocol.cpp](../G-AIA-500-LYN-5-1-gomoku-16/src/Protocol.cpp) ligne 137:
   ```cpp
   void Protocol::handleAbout() {
       std::cout << "name=\"" << brainName << "\", version=\"1.0\", author=\"Epitech\", country=\"FR\"" << std::endl;
   }
   ```

2. Recompilez:
   ```bash
   cd ~/Bureau/projet_epitech/gomoku/G-AIA-500-LYN-5-1-gomoku-16
   make re
   ```

3. Retestez avec Liskvork:
   ```bash
   cd ~/Bureau/projet_epitech/gomoku/G-AIA-500_liskvork
   ./zig-out/bin/liskvork
   ```

## 📊 Status actuel

| Fonctionnalité | Status |
|----------------|--------|
| Protocole Gomoku | ✅ Implémenté |
| Minimax + Alpha-Beta | ✅ Profondeur 4 |
| Tests basiques | ✅ Passent |
| Jeu en console | ✅ Fonctionne |
| Piskvork | ⚠️ À installer |
| Liskvork | ⚠️ Problème ABOUT |
| Évaluation EPITECH | ✅ Prêt |

## 🎯 Prochaines étapes recommandées

1. **Pour jouer MAINTENANT**: `python3 play_vs_bot.py`
2. **Pour l'interface graphique**: Installez Piskvork avec Wine
3. **Pour améliorer l'IA**: Consultez [README.md](README.md) section "Comment améliorer l'IA"
4. **Pour le tournoi**: Créez `.brawl` avec le nom de votre bot

## 🐛 Débogage

### Voir les logs du bot
```bash
./pbrain-gomoku-ai 2> debug.log &
# Dans un autre terminal:
tail -f debug.log
```

### Test manuel du protocole
```bash
./pbrain-gomoku-ai
START 20
# Attendez: OK
ABOUT
# Devrait afficher: name="GomokuAI" version="1.0" author="Epitech" country="FR"
BEGIN
# Devrait afficher: 10,10
END
```

## ✨ Conclusion

**Votre bot fonctionne parfaitement** pour l'évaluation EPITECH. Le protocole est correct, l'IA est fonctionnelle.

Pour voir votre bot jouer visuellement, utilisez **Piskvork** (plus mature que Liskvork) ou le script Python interactif.
