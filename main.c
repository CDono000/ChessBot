#include "defs.h"
#include "stdio.h"

#define TEST_FEN "rnbqkbnr/8/8/8/8/8/8/RNBQKBNR w KQkq - 0 1"

int main() {
  AllInit();

  RunPerftTest(); 

  return 0;
}
