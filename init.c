#include "defs.h"

int Sq120ToSq64[BRD_SQ_NUM];
int Sq64ToSq120[64];

U64 SetMask[64];
U64 ClearMask[64];

void InitBitMasks() {
  int index;
  for (index = 0; index < 64; index++) {
    SetMask[index] = (1ULL << index);
    ClearMask[index] = ~SetMask[index];
  }
}

void InitSq120To64() {
  int index, rank, file, sq, sq64 = 0;

  for (index = 0; index < BRD_SQ_NUM; ++index) {
    Sq120ToSq64[index] = 64;
  }

  for (index = 0; index < 64; ++index) {
    Sq64ToSq120[index] = 120;
  }

  for (rank = RANK_1; rank < RANK_NONE; ++rank) {
    for (file = FILE_A; file < FILE_NONE; ++file) {
      sq = FR2SQ(file, rank);
      Sq64ToSq120[sq64] = sq;
      Sq120ToSq64[sq] = sq64;
      sq64++;
    }
  }
}

void AllInit() {
  InitSq120To64();
  InitBitMasks();
}
