#include "defs.h"
#include "stdio.h"

#define TEST_FEN "rnbqkbnr/8/8/8/8/8/8/RNBQKBNR w KQkq - 0 1"

int main() {
  AllInit();

  S_BOARD board[1];
  ParseFEN(START_FEN, board);
  PrintBoard(board);

  S_MOVELIST list[1];

  GenerateAllMoves(board, list);
  PrintMoveList(list);

  int move, moveNum;
  for (moveNum = 0; moveNum < list->moveCount; ++moveNum){
    move = list->moves[moveNum].move;
    if (!MakeMove(board, move)){
      continue;
    }

    printf("MADE %s:\n", PrMove(move));
    PrintBoard(board);
    TakeMove(board);
    getchar();
  }

  return 0;
}
