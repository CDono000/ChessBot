#include "defs.h"
#include "stdio.h"

char *PrSq(const int sq) {

  static char SqStr[3];

  int file = FilesBrd[sq];
  int rank = RankBrd[sq];

  sprintf(SqStr, "%c%c", ('a' + file), ('1' + rank));

  return SqStr;
}

char *PrMove(const int move) {
  static char MvStr[6];

  int ff = FilesBrd[FROM(move)];
  int rf = RankBrd[FROM(move)];
  int ft = FilesBrd[TO(move)];
  int rt = RankBrd[TO(move)];

  int promoted = PROMOTED(move);
  if (promoted) {
    char pchar = 'q';
    if (IsKn(promoted))
      pchar = 'n';
    if (IsRQ(promoted) && !IsBQ(promoted))
      pchar = 'r';
    if (IsBQ(promoted) && !IsRQ(promoted))
      pchar = 'b';
    sprintf(MvStr, "%c%c%c%c%c", ('a' + ff), ('1' + rf), ('a' + ft), ('1' + rt),
            pchar);
  } else {
    sprintf(MvStr, "%c%c%c%c", ('a' + ff), ('1' + rf), ('a' + ft), ('1' + rt));
  }

  return MvStr;
}

void PrintMoveList(const S_MOVELIST *list) {
  int index, score, move;
  printf("Move List (%d):\n", list->moveCount);
  for (index = 0; index < list->moveCount; ++index) {
    move = list->moves[index].move;
    score = list->moves[index].score;
    printf("Move %d: %s (Score: %d)\n", (index + 1), PrMove(move), score);
  }
  printf("\n");
}
