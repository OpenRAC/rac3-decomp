#include "common.h"

typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_471F18;

/* localdecomp:start func_L06_00480FA8 */
/* PAL port of the NTSC-U match src/us/levels/func_L06_0047D968.c */

extern E_471F18 D_L06_002EA8D8[];
extern u32 D_142BA0[];
extern u8 D_00142693[];
extern s32 D_L06_001D9358;
__asm__(".extern D_L06_001D9358, 4");

/* Recomputes the flag of every entry in the table D_L06_002EA8D8: a bit of D_142BA0 (kinds 0 and
   2), all bits of a zero-ended list (kind 1), D_00142693 (kind 3) or always (others).
   D_L06_001D9358, when nonzero, also sets it. */
void func_L06_00480FA8(void) {
    s32 i = 0;
    s32 n;
    while (D_L06_002EA8D8[i].f0 != 0) {
        switch (D_L06_002EA8D8[i].mode) {
        case 1: {
            s32 k;
            D_L06_002EA8D8[i].flag = 1;
            n = i + 1;
            for (k = 0; D_L06_002EA8D8[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((D_L06_002EA8D8[i].flag && (D_142BA0[D_L06_002EA8D8[i].c.list[k] >> 2] & (1 << (D_L06_002EA8D8[i].c.list[k] & 31)))) || D_L06_001D9358) v = 1;
                D_L06_002EA8D8[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_471F18 *e = &D_L06_002EA8D8[i];
            u8 v = 0;
            if ((D_142BA0[D_L06_002EA8D8[i].c.bit >> 2] & (1 << (D_L06_002EA8D8[i].c.bit & 31))) || D_L06_001D9358) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 3: {
            E_471F18 *e = &D_L06_002EA8D8[i];
            u8 v = 0;
            if (D_00142693[0] || D_L06_001D9358) v = 1;
            e->flag = v;
            n = i + 1;
            break;
        }
        case 4:
        default:
            D_L06_002EA8D8[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L06_00480FA8 */
