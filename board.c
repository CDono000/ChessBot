#include "defs.h"
#include "stdio.h"
#include <stddef.h>

void UpdateListsMaterial(S_BOARD *pos) {

  int piece, sq, index, colour;

  for (index = 0; index < BRD_SQ_NUM; ++index) {
    sq = index;
    piece = pos->pieces[index];
    if (piece != OFFBOARD && piece != EMPTY) {
      colour = PieceCol[piece];
      if (PieceBig[piece])
        pos->bigPce[colour]++;
      if (PieceMaj[piece])
        pos->majPce[colour]++;
      if (PieceMin[piece])
        pos->minPce[colour]++;

      pos->material[colour] += PieceVal[piece];

      pos->pList[piece][pos->pceNum[piece]] = sq;
      pos->pceNum[piece]++;

      if (piece == wK || piece == bK)
        pos->KingSq[colour] = sq;

      if (piece == wP) {
        SETBIT(pos->pawns[WHITE], SQ64(sq));
        SETBIT(pos->pawns[BOTH], SQ64(sq));
      } else if (piece == bP) {
        SETBIT(pos->pawns[BLACK], SQ64(sq));
        SETBIT(pos->pawns[BOTH], SQ64(sq));
      }
    }
  }
}

int ParseFEN(char *fen, S_BOARD *pos) {
  ASSERT(fen != NULL);
  ASSERT(pos != NULL);

  ResetBoard(pos);

  int count, i, sq64, sq120;
  int rank = RANK_8;
  int file = FILE_A;
  int piece = EMPTY;

  while ((rank >= RANK_1) && *fen) {
    count = 1;
    switch (*fen) {
    case 'p':
      piece = bP;
      break;
    case 'r':
      piece = bR;
      break;
    case 'n':
      piece = bN;
      break;
    case 'b':
      piece = bB;
      break;
    case 'k':
      piece = bK;
      break;
    case 'q':
      piece = bQ;
      break;
    case 'P':
      piece = wP;
      break;
    case 'R':
      piece = wR;
      break;
    case 'N':
      piece = wN;
      break;
    case 'B':
      piece = wB;
      break;
    case 'K':
      piece = wK;
      break;
    case 'Q':
      piece = wQ;
      break;

    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
      piece = EMPTY;
      count = *fen - '0';
      break;

    case '/':
    case ' ':
      rank--;
      file = FILE_A;
      fen++;
      continue;

    default:
      printf("FEN error \n");
      return -1;
    }
    for (i = 0; i < count; i++) {
      sq64 = rank * 8 + file;
      sq120 = SQ120(sq64);
      if (piece != EMPTY) {
        pos->pieces[sq120] = piece;
      }
      file++;
    }
    fen++;
  }

  ASSERT(*fen == 'w' || *fen == 'b');
  pos->side = (*fen == 'w') ? WHITE : BLACK;
  fen += 2;

  for (i = 0; i < 4; ++i) {
    if (*fen == ' ') {
      break;
    }
    switch (*fen) {
    case 'K':
      pos->castlePerm |= WKCA;
      break;
    case 'Q':
      pos->castlePerm |= WQCA;
      break;
    case 'k':
      pos->castlePerm |= BKCA;
      break;
    case 'q':
      pos->castlePerm |= BQCA;
      break;
    default:
      break;
    }
    fen++;
  }
  ASSERT(pos->castlePerm >= 0 && pos->castlePerm <= 15);
  fen++;
  if (*fen != '-') {
    file = fen[0] - 'a';
    rank = fen[1] - '1';

    ASSERT(file >= FILE_A && file <= FILE_H);
    ASSERT(rank >= RANK_1 && rank <= RANK_8);

    pos->enPas = FR2SQ(file, rank);
  }

  pos->posKey = GeneratePosKey(pos);

  UpdateListsMaterial(pos);

  return 0;
}

void ResetBoard(S_BOARD *pos) {
  int index;

  for (index = 0; index < BRD_SQ_NUM; ++index) {
    pos->pieces[index] = OFFBOARD;
  }

  for (index = 0; index < 64; ++index) {
    pos->pieces[SQ120(index)] = EMPTY;
  }

  for (index = 0; index < 2; ++index) {
    pos->bigPce[index] = 0;
    pos->majPce[index] = 0;
    pos->minPce[index] = 0;
    pos->material[index] = 0;
    pos->pawns[index] = 0ULL;
  }
  pos->pawns[2] = 0ULL;

  for (index = 0; index < 13; ++index) {
    pos->pceNum[index] = 0;
  }

  pos->KingSq[WHITE] = pos->KingSq[BLACK] = NO_SQ;

  pos->side = BOTH;
  pos->enPas = NO_SQ;
  pos->fifty = 0;

  pos->ply = 0;
  pos->hisPly = 0;

  pos->castlePerm = 0;

  pos->posKey = 0ULL;
}

void PrintBoard(const S_BOARD *pos) {
  int sq, file, rank, piece;

  printf("\nGAME BOARD:\n\n");

  for (rank = RANK_8; rank >= RANK_1; rank--) {
    printf("%d  ", rank + 1);
    for (file = FILE_A; file <= FILE_H; file++) {
      sq = FR2SQ(file, rank);
      piece = pos->pieces[sq];
      printf("%3c", PceChar[piece]);
    }
    printf("\n");
  }

  printf("\n   ");
  for (file = FILE_A; file <= FILE_H; file++) {
    printf("%3c", 'a' + file);
  }
  printf("\nSide:%c\nenPass:%d\n", SideChar[pos->side], pos->enPas);
  printf("Castle Permissions: %c%c%c%c\n", pos->castlePerm & WKCA ? 'K' : '-',
         pos->castlePerm & WQCA ? 'Q' : '-', pos->castlePerm & BKCA ? 'k' : '-',
         pos->castlePerm & BQCA ? 'q' : '-');
  printf("Position Key: %llX\n", pos->posKey);
}

int CheckBoard(const S_BOARD *pos) {
  int t_pceNum[13] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  int t_bigPce[2] = {0, 0};
  int t_majPce[2] = {0, 0};
  int t_minPce[2] = {0, 0};
  int t_material[3] = {0, 0, 0};

  int t_piece, t_pce_num, sq64, sq120, colour, pcount;

  U64 t_pawns[3] = {0ULL, 0ULL, 0ULL};

  // Checks Piece List
  for (t_piece = wP; t_piece <= bK; ++t_piece) {
    for (t_pce_num = 0; t_pce_num < pos->pceNum[t_piece]; ++t_pce_num) {
      sq120 = pos->pList[t_piece][t_pce_num];
      ASSERT(pos->pieces[sq120] == t_piece);
    }
  }

  for (sq64 = 0; sq64 < 64; ++sq64) {
    sq120 = SQ120(sq64);
    t_piece = pos->pieces[sq120];
    t_pceNum[t_piece]++;
    colour = PieceCol[t_piece];
    if (PieceBig[t_piece])
      t_bigPce[colour]++;
    if (PieceMaj[t_piece])
      t_majPce[colour]++;
    if (PieceMin[t_piece])
      t_minPce[colour]++;
    t_material[colour] += PieceVal[t_piece];
    if (t_piece == wP) {
      SETBIT(t_pawns[WHITE], sq64);
      SETBIT(t_pawns[BOTH], sq64);
    } else if (t_piece == bP) {
      SETBIT(t_pawns[BLACK], sq64);
      SETBIT(t_pawns[BOTH], sq64);
    }
  }

  for (t_piece = wP; t_piece <= bK; ++t_piece) {
    ASSERT(t_pceNum[t_piece] == pos->pceNum[t_piece]);
  }

  for (colour = WHITE; colour <= BOTH; ++colour) {
    ASSERT(t_pawns[colour] == pos->pawns[colour]);
  }
  ASSERT(CNT(t_pawns[WHITE]) == pos->pceNum[wP]);
  ASSERT(CNT(t_pawns[BLACK]) == pos->pceNum[bP]);
  ASSERT(CNT(t_pawns[BOTH]) == (pos->pceNum[wP] + pos->pceNum[bP]));

  ASSERT(t_bigPce[WHITE] == pos->bigPce[WHITE] &&
         t_bigPce[BLACK] == pos->bigPce[BLACK]);
  ASSERT(t_majPce[WHITE] == pos->majPce[WHITE] &&
         t_majPce[BLACK] == pos->majPce[BLACK]);
  ASSERT(t_minPce[WHITE] == pos->minPce[WHITE] &&
         t_minPce[BLACK] == pos->minPce[BLACK]);
  ASSERT(t_material[WHITE] == pos->material[WHITE] &&
         t_material[BLACK] == pos->material[BLACK]);

  ASSERT(pos->side == WHITE || pos->side == BLACK);
  ASSERT(GeneratePosKey(pos) == pos->posKey);

  ASSERT(pos->enPas == NO_SQ ||
         (RankBrd[pos->enPas] == RANK_6 && pos->side == WHITE) ||
         (RankBrd[pos->enPas] == RANK_3 && pos->side == BLACK));

  ASSERT(pos->pieces[pos->KingSq[WHITE]] == wK);
  ASSERT(pos->pieces[pos->KingSq[BLACK]] == bK);

  return TRUE;
}
