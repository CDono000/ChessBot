#include "defs.h"
#include "stdio.h"

const int KnDir[8] = {-21, -19, -12, -8, 8, 12, 19, 21};
const int RkDir[4] = {-10, -1, 1, 10};
const int BiDir[4] = {-11, -9, 9, 11};
const int KiDir[8] = {-11, -10, -9, -1, 1, 9, 10, 11};

// side is the attacking side
int SqAttacked(const int sq, const int side, const S_BOARD *pos) {

  ASSERT(SqOnBoard(sq));
  ASSERT(SideValid(side));
  ASSERT(CheckBoard(pos));

  int pce, index, t_sq, dir;

  // Pawns
  if (side == WHITE) {
    if (pos->pieces[sq - 11] == wP || pos->pieces[sq - 9] == wP) {
      return TRUE;
    }
  } else {
    if (pos->pieces[sq + 11] == bP || pos->pieces[sq + 9] == bP) {
      return TRUE;
    }
  }

  // Knights
  for (index = 0; index < 8; ++index) {
    pce = pos->pieces[sq + KnDir[index]];
    if (pce != OFFBOARD && IsKn(pce) && PieceCol[pce] == side) {
      return TRUE;
    }
  }

  // Rooks & Queens
  for (index = 0; index < 4; ++index) {
    dir = RkDir[index];
    t_sq = sq + dir;
    pce = pos->pieces[t_sq];
    while (pce != OFFBOARD) {
      if (pce != EMPTY) {
        if (IsRQ(pce) && PieceCol[pce] == side) {
          return TRUE;
        }
        break;
      }
      t_sq += dir;
      pce = pos->pieces[t_sq];
    }
  }

  // Bishops & Queens
  for (index = 0; index < 4; ++index) {
    dir = BiDir[index];
    t_sq = sq + dir;
    pce = pos->pieces[t_sq];
    while (pce != OFFBOARD) {
      if (pce != EMPTY) {
        if (IsBQ(pce) && PieceCol[pce] == side) {
          return TRUE;
        }
        break;
      }
      t_sq += dir;
      pce = pos->pieces[t_sq];
    }
  }

  // Kings
  for (index = 0; index < 8; ++index) {
    pce = pos->pieces[sq + KiDir[index]];
    if (pce != OFFBOARD && IsKi(pce) && PieceCol[pce] == side) {
      return TRUE;
    }
  }

  return FALSE;
}
