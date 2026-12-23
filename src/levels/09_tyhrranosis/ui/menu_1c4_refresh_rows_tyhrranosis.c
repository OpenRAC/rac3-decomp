#include "common.h"

typedef struct { s32 key; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_004B7C20;

/* localdecomp:start func_L09_004B7C20 */
extern E_004B7C20 D_L09_002ECFF8[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9498;
__asm__(".extern D_001D9498, 4");

/* Refreshes a third table of the same kind: one progress bit, all of a list of bits, a global
   byte or always set, with D_001D9498 overriding the tests. */
void func_L09_004B7C20(void) {
    s32 i = 0;
    s32 n;
    while (D_L09_002ECFF8[i].key != 0) {
        switch (D_L09_002ECFF8[i].mode) {
        case 1: {
            s32 k;
            D_L09_002ECFF8[i].flag = 1;
            n = i + 1;
            for (k = 0; D_L09_002ECFF8[i].c.list[k] != 0; k++) {
                u8 unlocked = 0;
                if ((D_L09_002ECFF8[i].flag && (D_00142BA0[D_L09_002ECFF8[i].c.list[k] >> 2] & (1 << (D_L09_002ECFF8[i].c.list[k] & 31)))) || D_001D9498) unlocked = 1;
                D_L09_002ECFF8[i].flag = unlocked;
            }
            break;
        }
        case 0:
        case 2: {
            E_004B7C20 *entry = &D_L09_002ECFF8[i];
            u8 unlocked = 0;
            if ((D_00142BA0[D_L09_002ECFF8[i].c.bit >> 2] & (1 << (D_L09_002ECFF8[i].c.bit & 31))) || D_001D9498) unlocked = 1;
            entry->flag = unlocked;
            n = i + 1;
            break;
        }
        case 3: {
            E_004B7C20 *entry = &D_L09_002ECFF8[i];
            u8 unlocked = 0;
            if (D_00142693[0] || D_001D9498) unlocked = 1;
            entry->flag = unlocked;
            n = i + 1;
            break;
        }
        case 4:
        default:
            D_L09_002ECFF8[i].flag = 1;
            n = i + 1;
            break;
        }
        i = n;
    }
}
/* localdecomp:end func_L09_004B7C20 */
