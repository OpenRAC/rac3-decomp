#include "common.h"

/* localdecomp:start func_L39_0063EC20 */
extern void func_L39_0063EA20(u8 *, u8 *);

/* Updates the hero's twelve joint springs (+0x760) and clears the reset flag (+0x24A2). */
void func_L39_0063EC20(u8 *hero) {
    s32 i;
    u8 *spring = hero + 1888;

    *(s16 *)(hero + 9378) = 0;
    for (i = 11; i >= 0; i--) {
        func_L39_0063EA20(hero, spring);
        spring += 176;
    }
}
/* localdecomp:end func_L39_0063EC20 */

/* localdecomp:start func_L39_0063EC78 */
#include "vu0.h"

typedef struct Cur_0063EC78 {
    u8 pad0[0x760];
    u8 b760;
    u8 b761;
    u8 pad762[0x7A0 - 0x762];
    vu0_q q7A0;
    u8 pad7B0[0x10];
    vu0_q q7C0;
    u8 pad7D0[0x802 - 0x7D0];
    s16 h802;
    u8 pad804[0x80C - 0x804];
    f32 f80C;
} Cur_0063EC78;

typedef struct Self_0063EC78 {
    u8 pad0[0x24A2];
    s16 h24A2;
} Self_0063EC78;

extern s32 func_L39_0063E9E8(u8 *, s32);
extern void func_003C2C98(void *, void *);

/* Detaches any active joint spring and resets all twelve targets, once until the next update. */
void func_L39_0063EC78(Self_0063EC78 *hero) {
    Cur_0063EC78 *spring;
    u8 *manip;
    u8 *end;

    if (hero->h24A2 == 0) {
        manip = (u8 *)hero + 0x760;
        spring = (Cur_0063EC78 *)hero;
        end = (u8 *)hero + 0x840;
        do {
            if (spring->b761 != 0) {
                s32 moby = func_L39_0063E9E8((u8 *)hero, spring->h802);
                if (moby != 0) {
                    func_003C2C98((void *)moby, manip);
                }
            }
            qzero(&spring->q7A0);
            qzero(&spring->q7C0);
            spring->f80C = 1.0f;
            spring = (Cur_0063EC78 *)((u8 *)spring + 0xB0);
            manip += 0xB0;
        } while ((s32)spring < (s32)end);
        hero->h24A2 = 1;
    }
}
/* localdecomp:end func_L39_0063EC78 */
