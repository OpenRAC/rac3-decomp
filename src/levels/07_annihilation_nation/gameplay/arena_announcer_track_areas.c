#include "common.h"

typedef struct { f32 f0; s16 h4; } P_003BB1F0;

typedef struct S_003BB7A8 {
    u8 pad[0xA4];
    u16 flags;
} S_003BB7A8;


/* localdecomp:start func_L07_003BB360 */
extern u8 D_001A4C60[];
s32 func_00382380(void *, s32, s32);

/* Records in pvars +0xA0 which of the 16 cuboids the hero has entered for the first time this
   frame, and adds them to the seen mask at +0xA2. */
void func_L07_003BB360(void *moby) {
    u8 *vars;
    s32 *cuboid_id;
    s32 i;

    vars = *(u8 **)((u8 *)moby + 0x68);
    *(u16 *)(vars + 0xA0) = 0;
    cuboid_id = (s32 *)(vars + 0x50);
    i = 0;
    do {
        do {
            if (((((*(s16 *)(vars + 0xA2)) >> i) ^ 1) & 1) != 0) {
                if (func_00382380(D_001A4C60, *cuboid_id, 0) != 0) {
                    *(u16 *)(vars + 0xA0) |= (1 << i);
                }
            }
        } while (0);
        i++;
        cuboid_id++;
    } while (i < 16);
    *(u16 *)(vars + 0xA2) |= *(u16 *)(vars + 0xA0);
}
/* localdecomp:end func_L07_003BB360 */
