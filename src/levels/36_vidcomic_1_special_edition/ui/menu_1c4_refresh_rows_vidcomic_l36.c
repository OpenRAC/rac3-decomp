#include "common.h"

/* localdecomp:start func_L36_00471F18 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_471F18;
extern E_471F18 D_L36_002ECE18[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Recomputes the flag byte of every entry in the level table D_L36_002ECE18 by its mode: a bit
   of D_00142BA0, all the bits of a list, or the byte D_00142693, each overridden by D_001D9358;
   other modes are always set. Probably unlock flags. */
void func_L36_00471F18(void) {
    s32 i = 0;
    s32 next;
    while (D_L36_002ECE18[i].f0 != 0) {
        switch (D_L36_002ECE18[i].mode) {
        case 1: {
            s32 k;
            D_L36_002ECE18[i].flag = 1;
            next = i + 1;
            for (k = 0; D_L36_002ECE18[i].c.list[k] != 0; k++) {
                u8 enabled = 0;
                if ((D_L36_002ECE18[i].flag && (D_00142BA0[D_L36_002ECE18[i].c.list[k] >> 2] & (1 << (D_L36_002ECE18[i].c.list[k] & 31)))) || D_001D9358_sda) enabled = 1;
                D_L36_002ECE18[i].flag = enabled;
            }
            break;
        }
        case 0:
        case 2: {
            E_471F18 *row = &D_L36_002ECE18[i];
            u8 enabled = 0;
            if ((D_00142BA0[D_L36_002ECE18[i].c.bit >> 2] & (1 << (D_L36_002ECE18[i].c.bit & 31))) || D_001D9358_sda) enabled = 1;
            row->flag = enabled;
            next = i + 1;
            break;
        }
        case 3: {
            E_471F18 *row = &D_L36_002ECE18[i];
            u8 enabled = 0;
            if (D_00142693[0] || D_001D9358_sda) enabled = 1;
            row->flag = enabled;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L36_002ECE18[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L36_00471F18 */
