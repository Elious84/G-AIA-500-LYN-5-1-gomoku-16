#!/usr/bin/env python3
"""
Simple game manager pour jouer contre le bot Gomoku
Usage: python3 play_vs_bot.py
"""

import subprocess
import sys
import re

class GomokuGame:
    def __init__(self):
        self.size = 20
        self.board = [[' ' for _ in range(self.size)] for _ in range(self.size)]
        self.bot_process = None

    def start_bot(self):
        """Démarre le processus du bot"""
        self.bot_process = subprocess.Popen(
            ['./pbrain-gomoku-ai'],
            stdin=subprocess.PIPE,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            text=True,
            bufsize=1
        )

        # Initialiser le bot
        self.send_command("START 20")

    def send_command(self, cmd):
        """Envoie une commande au bot et retourne sa réponse"""
        if not self.bot_process:
            return None

        try:
            self.bot_process.stdin.write(cmd + '\n')
            self.bot_process.stdin.flush()
            response = self.bot_process.stdout.readline().strip()
            return response
        except:
            return None

    def display_board(self):
        """Affiche le plateau de jeu"""
        print("\n    ", end="")
        for i in range(self.size):
            print(f"{i:2}", end=" ")
        print("\n   +" + "---" * self.size + "+")

        for y in range(self.size):
            print(f"{y:2} |", end=" ")
            for x in range(self.size):
                cell = self.board[y][x]
                if cell == ' ':
                    print(' . ', end="")
                elif cell == 'X':
                    print(' X ', end="")
                else:
                    print(' O ', end="")
            print("|")
        print("   +" + "---" * self.size + "+\n")

    def is_valid_move(self, x, y):
        """Vérifie si un coup est valide"""
        return 0 <= x < self.size and 0 <= y < self.size and self.board[y][x] == ' '

    def make_move(self, x, y, player):
        """Place une pierre sur le plateau"""
        if self.is_valid_move(x, y):
            self.board[y][x] = player
            return True
        return False

    def check_win(self, x, y, player):
        """Vérifie si le coup en (x,y) gagne la partie"""
        directions = [(1,0), (0,1), (1,1), (1,-1)]

        for dx, dy in directions:
            count = 1

            # Direction positive
            nx, ny = x + dx, y + dy
            while 0 <= nx < self.size and 0 <= ny < self.size and self.board[ny][nx] == player:
                count += 1
                nx += dx
                ny += dy

            # Direction négative
            nx, ny = x - dx, y - dy
            while 0 <= nx < self.size and 0 <= ny < self.size and self.board[ny][nx] == player:
                count += 1
                nx -= dx
                ny -= dy

            if count >= 5:
                return True

        return False

    def play(self):
        """Boucle principale du jeu"""
        print("=" * 60)
        print("        Gomoku - Jouer contre le Bot")
        print("=" * 60)
        print("\nVous êtes 'X' (humain), le bot est 'O'")
        print("Entrez vos coups au format: x,y (exemple: 10,10)")
        print("Tapez 'quit' pour quitter\n")

        self.start_bot()

        # Demander qui commence
        while True:
            choice = input("Qui commence? (h=humain, b=bot): ").lower()
            if choice in ['h', 'b']:
                break
            print("Choix invalide!")

        current_player = 'X' if choice == 'h' else 'O'

        # Si le bot commence
        if choice == 'b':
            response = self.send_command("BEGIN")
            if response:
                match = re.match(r'(\d+),(\d+)', response)
                if match:
                    x, y = int(match.group(1)), int(match.group(2))
                    self.make_move(x, y, 'O')
                    print(f"\nLe bot joue en: {x},{y}")
                    current_player = 'X'

        self.display_board()

        # Boucle de jeu
        while True:
            if current_player == 'X':
                # Tour de l'humain
                while True:
                    user_input = input("Votre coup (x,y): ").strip()

                    if user_input.lower() == 'quit':
                        print("Partie abandonnée!")
                        self.send_command("END")
                        return

                    try:
                        x, y = map(int, user_input.split(','))
                        if self.is_valid_move(x, y):
                            break
                        else:
                            print("Coup invalide! Case occupée ou hors limites.")
                    except:
                        print("Format invalide! Utilisez: x,y")

                self.make_move(x, y, 'X')
                self.display_board()

                if self.check_win(x, y, 'X'):
                    print("🎉 Vous avez gagné! 🎉")
                    self.send_command("END")
                    return

                # Envoyer le coup au bot
                response = self.send_command(f"TURN {x},{y}")

                if response:
                    match = re.match(r'(\d+),(\d+)', response)
                    if match:
                        bx, by = int(match.group(1)), int(match.group(2))
                        self.make_move(bx, by, 'O')
                        print(f"\nLe bot joue en: {bx},{by}")

                        self.display_board()

                        if self.check_win(bx, by, 'O'):
                            print("😞 Le bot a gagné! 😞")
                            self.send_command("END")
                            return

            # Alterner les joueurs (mais ici on joue toujours X puis O)

        self.send_command("END")

    def __del__(self):
        """Nettoie le processus du bot"""
        if self.bot_process:
            try:
                self.bot_process.terminate()
                self.bot_process.wait(timeout=1)
            except:
                self.bot_process.kill()

if __name__ == "__main__":
    try:
        game = GomokuGame()
        game.play()
    except KeyboardInterrupt:
        print("\n\nPartie interrompue!")
    except Exception as e:
        print(f"\nErreur: {e}")
        import traceback
        traceback.print_exc()
