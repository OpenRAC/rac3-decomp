#include "common.h"

typedef struct { int w[32]; } S;

/* localdecomp:start func_L04_004BA9F8 */
extern S D_001A30B0[];
/* Sets the word at +0xD8 of sound slot a (0 to 0x33), probably its pitch offset. Always returns
   1. */
int func_L04_004BA9F8(unsigned int slot, int value) {
    if (slot < 0x34) { int *words = D_001A30B0[slot].w; words[0x36] = value; }
    return 1;
}
/* localdecomp:end func_L04_004BA9F8 */
