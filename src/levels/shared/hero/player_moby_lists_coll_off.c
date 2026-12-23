#include "common.h"

/* localdecomp:start func_L39_005FFE78 */
typedef struct S_005FFE78 { u8 pad[0x98]; s32 f98; } S_005FFE78;
extern S_005FFE78 *D_L39_002C2840[8][4];
/* Removes collision from every moby in the per-player lists (8 players, 4 each). */
void func_L39_005FFE78(void)
{
    s32 i, j;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            S_005FFE78 *moby = D_L39_002C2840[i][j];
            if (moby != 0) moby->f98 = 0;
        }
    }
}
/* localdecomp:end func_L39_005FFE78 */
