#include "defs.h"
#include "stdio.h"

int main() {
  AllInit();
  int index;

  for (index = 0; index < 64; ++index) {
    printf("Index: %d\n", index);
    printBitBoard(SetMask[index]);
    printf("\n");
  }

  for (index = 0; index < 64; ++index) {
    printf("Index: %d\n", index);
    printBitBoard(ClearMask[index]);
    printf("\n");
  }
  return 0;
}
