#include "defs.h"
#include "stdio.h"

U64 GeneratePosKey(const S_BOARD *pos) {
  int sq, piece;
  U64 finalKey = 0;

  // Pieces
  for (sq = 0; sq < BRD_SQ_NUM; ++sq) {
    piece = pos->pieces[sq];
    if (piece != NO_SQ && piece != EMPTY && piece != OFFBOARD) {
      ASSERT(piece >= wP && piece <= bK);
      finalKey ^= PieceKeys[piece][sq];
    }
  }

  // Side
  if (pos->side == WHITE) {
    finalKey ^= SideKey;
  }

  // En Passant
  if (pos->enPas != NO_SQ) {
    ASSERT(pos->enPas >= 0 && pos->enPas < BRD_SQ_NUM);
    finalKey ^= PieceKeys[EMPTY][pos->enPas];
  }

  // Castle Permissions
  ASSERT(pos->castlePerm >= 0 && pos->castlePerm < 16);
  finalKey ^= CastleKeys[pos->castlePerm];

  return finalKey;
}
