#!/bin/bash

# Test basique du protocole

echo "Testing basic protocol..."

{
    echo "START 20"
    sleep 0.1
    echo "ABOUT"
    sleep 0.1
    echo "BEGIN"
    sleep 0.1
    echo "END"
} | ./pbrain-gomoku-ai

echo "Test completed!"
