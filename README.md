# ChessBot

The aim of developing this chess bot is to develop my understanding of C

I will also be using this readme to develop my documentation skills

## Explanations
### Main.c
This file is predominantly used for testing and will not contain lots of functionality for now

### Defs.h
This file will contain all the macros, definitions and other content to be used by all files in the program

#### S_UNDO
Stores key information for a previous state of the game, so we can check for repetitions as well as restore a previous point in play

#### S_BOARD
Contains all the information required for the game
Arrays are either indexed by colour or by piece type
