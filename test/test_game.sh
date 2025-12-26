#!/bin/bash

# Script de test interactif pour le bot Gomoku

echo "=== Test du bot Gomoku ==="
echo ""
echo "Démarrage du bot..."

{
    # Initialisation
    echo "START 20"
    sleep 0.2

    # Information sur le bot
    echo "ABOUT"
    sleep 0.2

    # Le bot commence (joue au centre normalement)
    echo "BEGIN"
    sleep 0.2

    # Simulation d'un coup adverse en 11,11
    echo "TURN 11,11"
    sleep 0.2

    # Simulation d'un autre coup adverse
    echo "TURN 9,9"
    sleep 0.2

    # Test BOARD - envoyer un plateau pré-rempli
    echo "BOARD"
    echo "10,10,1"  # Notre bot
    echo "11,11,2"  # Adversaire
    echo "9,10,1"   # Notre bot
    echo "11,12,2"  # Adversaire
    echo "DONE"
    sleep 0.2

    # Fin du jeu
    echo "END"

} | ./pbrain-gomoku-ai 2>&1

echo ""
echo "=== Test terminé ==="
