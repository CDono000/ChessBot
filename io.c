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
  int rf = RankBrd[TO(move)];
  int ft = FilesBrd[FROM(move)];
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
