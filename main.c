#include "defs.h"
#include "stdio.h"

int main() {
  AllInit();

  S_BOARD board[1];
  ParseFEN(START_FEN, board);
  PrintBoard(board);

  return 0;
}
