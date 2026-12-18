# ChessBot

The aim of developing this chess bot is to develop my understanding of C

I will also be using this readme to develop my documentation skills

## Explanations
### Main.c
This file is predominantly used for testing and will not contain lots of functionality for now

### Defs.h
This file will contain all the macros, definitions and other content to be used by all files in the program

#### ASSERT
This function is used during testing to verify the data we are using is what we expected 

#### S_MOVE
This will store the move, which will be encoded in binary, and the score for the move

The move will be stored in a 25 bit number as follows
k | p p p p | s e c c | c c t t | t t t t | t f f f | f f f f
Where:
  k - Castle flag
  p - Promotion type
  s - Pawn start
  e - En Passant
  c - capture
  t - Square the piece is moving to
  f - Square the piece is moving from

#### S_UNDO
Stores key information for a previous state of the game, so we can check for repetitions as well as restore a previous point in play

#### S_BOARD
Contains all the information required for the game
Arrays are either indexed by colour or by piece type

### Init.c
This file will be used to initialise all required variables

#### AllInit
Calls all the initialisation functions so they do not all have to be imported

#### InitSq64ToSq120
Initialises 2 arrays to allow quick conversions between positions in an array of length 64 to their relative positions in an array of length 120

#### InitBitMasks
Initialises 2 arrays to allow quick setting and clearing of specific bits in a 64 bit number

### Bitboards.c
This file stores all the logic used for the bit boards

#### PopBit
Pops the least significant bit from a 64 bit value then returns the index of the bit popped

#### CountBits
Counts the number of 1s in a given binary value

#### PrintBitBoard
Prints a 64 bit bitboard to an 8 by 8 grid with an "X" where a 1 is and a "-" where a 0 is
