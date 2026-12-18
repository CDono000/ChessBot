#include "defs.h"
#include "stdio.h"

int main() {
  AllInit();

  S_BOARD board[1];
  ParseFEN(START_FEN, board);
  PrintBoard(board);

  printf("\nWhite Pawns (%llX): \n", board->pawns[WHITE]);
  printBitBoard(board->pawns[WHITE]);
  printf("\nBlack Pawns (%llX): \n", board->pawns[BLACK]);
  printBitBoard(board->pawns[BLACK]);
  printf("\nBoth Pawns (%llX): \n", board->pawns[BOTH]);
  printBitBoard(board->pawns[BOTH]);

  ASSERT(CheckBoard(board));

  return 0;
}
