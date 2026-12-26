#ifndef DEFS_H
#define DEFS_H

#include "stdlib.h"

// When uncommented, allows for debugging
// Comment out for non-testing
#define DEBUG

#ifndef DEBUG
#define ASSERT(n)
#else
#define ASSERT(n)                                                              \
  if (!(n)) {                                                                  \
    printf("%s - FAILED\n", #n);                                               \
    printf("ON %s ", __DATE__);                                                \
    printf("AT %s\n", __TIME__);                                               \
    printf("IN FILE %s ", __FILE__);                                           \
    printf("AT LINE %d\n", __LINE__);                                          \
    exit(1);                                                                   \
  }
#endif

typedef unsigned long long U64;

#define NAME "ChessBot"
#define BRD_SQ_NUM 120

#define MAX_GAME_MOVES 2048
#define MAX_POSITION_MOVES 256

#define START_FEN "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"

enum { EMPTY, wP, wN, wB, wR, wQ, wK, bP, bN, bB, bR, bQ, bK };

enum {
  FILE_A,
  FILE_B,
  FILE_C,
  FILE_D,
  FILE_E,
  FILE_F,
  FILE_G,
  FILE_H,
  FILE_NONE
};

enum {
  RANK_1,
  RANK_2,
  RANK_3,
  RANK_4,
  RANK_5,
  RANK_6,
  RANK_7,
  RANK_8,
  RANK_NONE
};

enum { WHITE, BLACK, BOTH };

enum {
  A1 = 21, B1, C1, D1, E1, F1, G1, H1,
  A2 = 31, B2, C2, D2, E2, F2, G2, H2,
  A3 = 41, B3, C3, D3, E3, F3, G3, H3,
  A4 = 51, B4, C4, D4, E4, F4, G4, H4,
  A5 = 61, B5, C5, D5, E5, F5, G5, H5,
  A6 = 71, B6, C6, D6, E6, F6, G6, H6,
  A7 = 81, B7, C7, D7, E7, F7, G7, H7,
  A8 = 91, B8, C8, D8, E8, F8, G8,H8,
  NO_SQ, OFFBOARD };

enum { FALSE, TRUE };

// Castle Permissions represented by 4 bits
enum { WKCA = 1, WQCA = 2, BKCA = 4, BQCA = 8 };

typedef struct {
  int move;
  int score;
} S_MOVE;

typedef struct {
  S_MOVE moves[MAX_POSITION_MOVES];
  int moveCount;
} S_MOVELIST;

typedef struct {
  int move;
  int castlePerm;
  int enPas;
  int fifty;
  U64 posKey;
} S_UNDO;

typedef struct {
  // Piece Information
  int pieces[BRD_SQ_NUM];
  U64 pawns[3];      // Indexed by colour
  int KingSq[2];     // Indexed by colour
  int pceNum[13];    // Indexed by piece type
  int bigPce[2];     // Indexed by colour
  int majPce[2];     // Indexed by colour
  int minPce[2];     // Indexed by colour
  int material[2];   // Indexed by colour
  int pList[13][10]; // Indexed by piece type, end of list at NO_SQ

  // Game Information
  int side;
  int castlePerm;
  int enPas;
  int fifty;
  int ply;
  int hisPly;
  S_UNDO history[MAX_GAME_MOVES];

  U64 posKey;
} S_BOARD;

/* FUNCTIONS */

// init.c
extern void AllInit();

// bitboards.c
extern int PopBit(U64 *bb);
extern int CountBits(U64 b);
extern void printBitBoard(U64 bb);

// hashkeys.c
extern U64 GeneratePosKey(const S_BOARD *pos);

// board.c
extern void ResetBoard(S_BOARD *pos);
extern int ParseFEN(char *fen, S_BOARD *pos);
extern void PrintBoard(const S_BOARD *pos);
extern void UpdateListsMaterial(S_BOARD *pos);
extern int CheckBoard(const S_BOARD *pos);

// attack.c
extern int SqAttacked(const int sq, const int side, const S_BOARD *pos);

// io.c
extern char *PrSq(const int sq);
extern char *PrMove(const int move);
extern void PrintMoveList(const S_MOVELIST *list);

// movegen.c
extern void GenerateAllMoves(const S_BOARD *pos, S_MOVELIST *list);

// makemove.c
extern int MakeMove(S_BOARD *pos, int move);
extern void TakeMove(S_BOARD *pos);

// perft.c
extern void RunPerftTest(); 

/* GLOBALS */
// Board Representation
extern int Sq120ToSq64[BRD_SQ_NUM];
extern int Sq64ToSq120[64];

// Binary Logic
extern U64 SetMask[64];
extern U64 ClearMask[64];

// Hashkeys
extern U64 PieceKeys[13][120];
extern U64 SideKey;
extern U64 CastleKeys[16];

// Characters
extern char PceChar[13];
extern char SideChar[3];

// Boolean checks and quick lookups
extern int PieceBig[13];
extern int PieceMaj[13];
extern int PieceMin[13];
extern int PieceVal[13];
extern int PieceCol[13];

extern int FilesBrd[BRD_SQ_NUM];
extern int RankBrd[BRD_SQ_NUM];

extern int PiecePawn[13];
extern int PieceKnight[13];
extern int PieceKing[13];
extern int PieceRookQueen[13];
extern int PieceBishopQueen[13];

/* MACROS */
// Board Logic
#define FR2SQ(f, r) (21 + f + (r * 10))
#define SQ64(sq120) Sq120ToSq64[sq120]
#define SQ120(sq64) Sq64ToSq120[sq64]

// Binary Logic
#define POP(b) PopBit(b)
#define CNT(b) CountBits(b)
#define SETBIT(bb, sq) ((bb) |= SetMask[(sq)])
#define CLRBIT(bb, sq) ((bb) &= ClearMask[(sq)])

// Quick lookups
#define IsKn(p) (PieceKnight[p])
#define IsKi(p) (PieceKing[p])
#define IsRQ(p) (PieceRookQueen[p])
#define IsBQ(p) (PieceBishopQueen[p])

// Movement logic
#define FROM(m) (m & 0x7f)
#define TO(m) ((m >> 7) & 0x7f)
#define CAPTURED(m) ((m >> 14) & 0xf)
#define PROMOTED(m) ((m >> 20) & 0xf)
#define MFLAGEP 0x40000
#define MFLAGPS 0x80000
#define MFLAGCA 0x1000000
#define MFLAGCAP 0x7C000
#define MFLAGPRO 0xf00000

// Quick Validations
#define SqOnBoard(sq) (!(FilesBrd[sq] == OFFBOARD))
#define SideValid(side) (side == WHITE || side == BLACK)
#define FileRankValid(fr) (fr >= 0 && fr <= 7)
#define PieceValidEmpty(pce) (pce >= EMPTY && pce <= bK)
#define PieceValid(pce) (pce >= wP && pce <= bK)

#endif
