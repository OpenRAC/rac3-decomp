#include "common.h"

/* declared by functions of L39_00637D38.c, which this file was cut from */
extern void func_L39_00637E10(void *);

/* localdecomp:start func_L39_00638458 */
#include "vu0.h"

extern void func_L39_006384B0(void *);

/* Stops the multiplayer hero: zeroes his motion vectors and speeds, calling func_L39_006384B0
   along the way. */
void func_L39_00638458(u8 *hero) {
    qzero(hero + 0x140);
    func_L39_006384B0(hero);
    *(s32 *)(hero + 0x1A0) = 0;
    *(s32 *)(hero + 0xFD4) = 0;
    *(s32 *)(hero + 0x1A8) = 0;
    qzero(hero + 0x120);
    qzero(hero + 0x140);
    qzero(hero + 0x150);
    qzero(hero + 0x160);
    qzero(hero + 0x190);
    qzero(hero + 0xC0);
    qzero(hero + 0x130);
}
/* localdecomp:end func_L39_00638458 */
