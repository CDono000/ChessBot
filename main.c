#include "defs.h"
#include "stdio.h"

int main() {
  AllInit();

  S_BOARD board[1];
  ParseFEN(START_FEN, board);
  PrintBoard(board);

  S_MOVELIST list[1];

  GenerateAllMoves(board, list);
  PrintMoveList(list);

  board[0].side = BLACK;
  board[0].posKey ^= SideKey;

  list[0].moveCount = 0;
  GenerateAllMoves(board, list);
  PrintMoveList(list);

  return 0;
}
