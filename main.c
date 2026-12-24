#include "defs.h"
#include "stdio.h"

#define TEST_FEN "rnbqkbnr/8/8/8/8/8/8/RNBQKBNR w KQkq - 0 1"

int main() {
  AllInit();

  S_BOARD board[1];
  ParseFEN(TEST_FEN, board);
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
