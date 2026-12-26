#include "defs.h"
#include "stdio.h"

#define MOVE(from, to, cap, prom, flag)                                        \
  ((from) | (to << 7) | (cap << 14) | (prom << 20) | flag)

const int LoopSlideIndex[2] = {0, 4};
const int LoopSlidePiece[8] = {wB, wR, wQ, 0, bB, bR, bQ, 0};

const int LoopNonSlideIndex[2] = {0, 3};
const int LoopNonSlidePiece[6] = {wN, wK, 0, bN, bK, 0};

const int PceDir[13][8] = {
    {0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {-21, -19, -12, -8, 8, 12, 19, 21},
    {-11, -9, 9, 11, 0, 0, 0, 0},
    {-10, -1, 1, 10, 0, 0, 0, 0},
    {-11, -10, -9, -1, 1, 9, 10, 11},
    {-11, -10, -9, -1, 1, 9, 10, 11},
    {0, 0, 0, 0, 0, 0, 0, 0},
    {-21, -19, -12, -8, 8, 12, 19, 21},
    {-11, -9, 9, 11, 0, 0, 0, 0},
    {-10, -1, 1, 10, 0, 0, 0, 0},
    {-11, -10, -9, -1, 1, 9, 10, 11},
    {-11, -10, -9, -1, 1, 9, 10, 11}};

const int NumDir[13] = {0, 0, 8, 4, 4, 8, 8, 0, 8, 4, 4, 8, 8};

static void AddQuietMove(const S_BOARD *pos, int move, S_MOVELIST *list) {
  list->moves[list->moveCount].move = move;
  list->moves[list->moveCount].score = 0;
  list->moveCount++;
}

static void AddCaptureMove(const S_BOARD *pos, int move, S_MOVELIST *list) {
  list->moves[list->moveCount].move = move;
  list->moves[list->moveCount].score = 0;
  list->moveCount++;
}

static void AddEnPassantMove(const S_BOARD *pos, int move, S_MOVELIST *list) {
  list->moves[list->moveCount].move = move;
  list->moves[list->moveCount].score = 0;
  list->moveCount++;
}

static void AddWhitePawnCaptureMove(const S_BOARD *pos, const int from, const int to,
                             const int cap, S_MOVELIST *list) {
  ASSERT(PieceValid(cap));
  ASSERT(SqOnBoard(from));
  ASSERT(SqOnBoard(to));

  if (RankBrd[from] == RANK_7) {
    AddCaptureMove(pos, MOVE(from, to, cap, wQ, 0), list);
    AddCaptureMove(pos, MOVE(from, to, cap, wR, 0), list);
    AddCaptureMove(pos, MOVE(from, to, cap, wB, 0), list);
    AddCaptureMove(pos, MOVE(from, to, cap, wN, 0), list);
  } else {
    AddCaptureMove(pos, MOVE(from, to, cap, EMPTY, 0), list);
  }
}

static void AddWhitePawnMove(const S_BOARD *pos, const int from, const int to,
                      S_MOVELIST *list) {
  ASSERT(SqOnBoard(from));
  ASSERT(SqOnBoard(to));
  if (RankBrd[from] == RANK_7) {
    AddQuietMove(pos, MOVE(from, to, EMPTY, wQ, 0), list);
    AddCaptureMove(pos, MOVE(from, to, EMPTY, wR, 0), list);
    AddCaptureMove(pos, MOVE(from, to, EMPTY, wB, 0), list);
    AddCaptureMove(pos, MOVE(from, to, EMPTY, wN, 0), list);
  } else {
    AddCaptureMove(pos, MOVE(from, to, EMPTY, EMPTY, 0), list);
  }
}

static void AddBlackPawnCaptureMove(const S_BOARD *pos, const int from, const int to,
                             const int cap, S_MOVELIST *list) {
  ASSERT(PieceValid(cap));
  ASSERT(SqOnBoard(from));
  ASSERT(SqOnBoard(to));
  if (RankBrd[from] == RANK_2) {
    AddCaptureMove(pos, MOVE(from, to, cap, bQ, 0), list);
    AddCaptureMove(pos, MOVE(from, to, cap, bR, 0), list);
    AddCaptureMove(pos, MOVE(from, to, cap, bB, 0), list);
    AddCaptureMove(pos, MOVE(from, to, cap, bN, 0), list);
  } else {
    AddCaptureMove(pos, MOVE(from, to, cap, EMPTY, 0), list);
  }
}

static void AddBlackPawnMove(const S_BOARD *pos, const int from, const int to,
                      S_MOVELIST *list) {
  ASSERT(SqOnBoard(from));
  ASSERT(SqOnBoard(to));
  if (RankBrd[from] == RANK_2) {
    AddCaptureMove(pos, MOVE(from, to, EMPTY, bQ, 0), list);
    AddCaptureMove(pos, MOVE(from, to, EMPTY, bR, 0), list);
    AddCaptureMove(pos, MOVE(from, to, EMPTY, bB, 0), list);
    AddCaptureMove(pos, MOVE(from, to, EMPTY, bN, 0), list);
  } else {
    AddCaptureMove(pos, MOVE(from, to, EMPTY, EMPTY, 0), list);
  }
}

void GenerateAllMoves(const S_BOARD *pos, S_MOVELIST *list) {
  ASSERT(CheckBoard(pos));
  list->moveCount = 0;
  int pce, sq, t_sq, pieceNum, dir, index, pceIndex;
  int side = pos->side;

  // Pawns
  if (side == WHITE) {
    for (pieceNum = 0; pieceNum < pos->pceNum[wP]; ++pieceNum) {
      sq = pos->pList[wP][pieceNum];
      ASSERT(SqOnBoard(sq));
      if (pos->pieces[sq + 10] == EMPTY) {
        AddWhitePawnMove(pos, sq, sq + 10, list);
        if (RankBrd[sq] == RANK_2 && pos->pieces[sq + 20] == EMPTY) {
          AddQuietMove(pos, MOVE(sq, (sq + 20), EMPTY, EMPTY, MFLAGPS), list);
        }
      }
      if (SqOnBoard(sq + 9) && PieceCol[pos->pieces[sq + 9]] == BLACK) {
        AddWhitePawnCaptureMove(pos, sq, sq + 9, pos->pieces[sq + 9], list);
      }
      if (SqOnBoard(sq + 11) && PieceCol[pos->pieces[sq + 11]] == BLACK) {
        AddWhitePawnCaptureMove(pos, sq, sq + 11, pos->pieces[sq + 11], list);
      }
      if (pos->enPas != NO_SQ && sq + 9 == pos->enPas) {
        AddCaptureMove(pos, MOVE(sq, (sq + 9), EMPTY, EMPTY, MFLAGEP), list);
      }
      if (pos->enPas != NO_SQ && sq + 11 == pos->enPas) {
        AddCaptureMove(pos, MOVE(sq, (sq + 11), EMPTY, EMPTY, MFLAGEP), list);
      }
    }

    if (pos->castlePerm & WKCA){
      if (pos->pieces[F1] == EMPTY && pos->pieces[G1] == EMPTY){
        if (!SqAttacked(E1, BLACK, pos) && !SqAttacked(F1, BLACK, pos) && !SqAttacked(G1, BLACK, pos)){
          AddQuietMove(pos, MOVE(E1, G1, EMPTY, EMPTY, MFLAGCA), list);
        }
      }
    }

    if (pos->castlePerm & WQCA){
      if (pos->pieces[D1] == EMPTY && pos->pieces[C1] == EMPTY && pos->pieces[B1] == EMPTY){
        if (!SqAttacked(E1, BLACK, pos) && !SqAttacked(D1, BLACK, pos) && !SqAttacked(C1, BLACK, pos)){
          AddQuietMove(pos, MOVE(E1, C1, EMPTY, EMPTY, MFLAGCA), list);
        }
      }
    }

  } else {
    for (pieceNum = 0; pieceNum < pos->pceNum[bP]; ++pieceNum) {
      sq = pos->pList[bP][pieceNum];
      ASSERT(SqOnBoard(sq));
      if (pos->pieces[sq - 10] == EMPTY) {
        AddBlackPawnMove(pos, sq, sq - 10, list);
        if (RankBrd[sq] == RANK_7 && pos->pieces[sq - 20] == EMPTY) {
          AddQuietMove(pos, MOVE(sq, (sq - 20), EMPTY, EMPTY, MFLAGPS), list);
        }
      }
      if (SqOnBoard(sq - 9) && PieceCol[pos->pieces[sq - 9]] == WHITE) {
        AddBlackPawnCaptureMove(pos, sq, sq - 9, pos->pieces[sq - 9], list);
      }
      if (SqOnBoard(sq - 11) && PieceCol[pos->pieces[sq - 11]] == WHITE) {
        AddBlackPawnCaptureMove(pos, sq, sq - 11, pos->pieces[sq - 11], list);
      }
      if (pos->enPas != NO_SQ && sq - 9 == pos->enPas) {
        AddCaptureMove(pos, MOVE(sq, (sq - 9), EMPTY, EMPTY, MFLAGEP), list);
      }
      if (pos->enPas != NO_SQ && sq - 11 == pos->enPas) {
        AddCaptureMove(pos, MOVE(sq, (sq - 11), EMPTY, EMPTY, MFLAGEP), list);
      }
    }

    if (pos->castlePerm & BKCA){
      if (pos->pieces[F8] == EMPTY && pos->pieces[G8] == EMPTY){
        if (!SqAttacked(E8, WHITE, pos) && !SqAttacked(F8, WHITE, pos) && !SqAttacked(G8, WHITE, pos)){
          AddQuietMove(pos, MOVE(E8, G8, EMPTY, EMPTY, MFLAGCA), list);
        }
      }
    }

    if (pos->castlePerm & BQCA){
      if (pos->pieces[D8] == EMPTY && pos->pieces[C8] == EMPTY && pos->pieces[B8] == EMPTY){
        if (!SqAttacked(E8, WHITE, pos) && !SqAttacked(D8, WHITE, pos) && !SqAttacked(C8, WHITE, pos)){
          AddQuietMove(pos, MOVE(E8, C8, EMPTY, EMPTY, MFLAGCA), list);
        }
      }
    }

  }

  // Sliding Pieces
  pceIndex = LoopSlideIndex[side];
  pce = LoopSlidePiece[pceIndex++];

  while (pce != 0) {
    ASSERT(PieceValid(pce));

    for (pieceNum = 0; pieceNum < pos->pceNum[pce]; ++pieceNum) {
      sq = pos->pList[pce][pieceNum];
      ASSERT(SqOnBoard(sq));

      for (index = 0; index < NumDir[pce]; ++index){
        dir = PceDir[pce][index];
        t_sq = sq + dir;

        while (SqOnBoard(t_sq)){

          if (pos->pieces[t_sq] != EMPTY){
            if (PieceCol[pos->pieces[t_sq]] == (side ^ 1)){
              AddCaptureMove(pos, MOVE(sq, t_sq, (pos->pieces[t_sq]), EMPTY, 0), list);
            }
            break;
          }

          AddQuietMove(pos, MOVE(sq, t_sq, EMPTY, EMPTY, EMPTY), list);
          t_sq += dir;
        }
      }

    }

    pce = LoopSlidePiece[pceIndex++];
  }

  // Non-Sliding Pieces
  pceIndex = LoopNonSlideIndex[side];
  pce = LoopNonSlidePiece[pceIndex++];

  while (pce != 0) {
    ASSERT(PieceValid(pce));

    for (pieceNum = 0; pieceNum < pos->pceNum[pce]; ++pieceNum) {
      sq = pos->pList[pce][pieceNum];
      ASSERT(SqOnBoard(sq));

      for (index = 0; index < NumDir[pce]; ++index){
        t_sq = sq + PceDir[pce][index];

        if (!(SqOnBoard(t_sq))){ continue; }

        if (pos->pieces[t_sq] != EMPTY){
          if (PieceCol[pos->pieces[t_sq]] == (side ^ 1)){
            AddCaptureMove(pos, MOVE(sq, t_sq, (pos->pieces[t_sq]), EMPTY, 0), list);
          }
          continue;
        }

        AddQuietMove(pos, MOVE(sq, t_sq, EMPTY, EMPTY, EMPTY), list);
      }

    }

    pce = LoopNonSlidePiece[pceIndex++];
  }
}
