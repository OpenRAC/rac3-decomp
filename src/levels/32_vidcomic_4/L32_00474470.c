#include "common.h"

/* localdecomp:start func_L32_00474470 */
/* same code as func_L31 (level 31) / func_L02_00474518 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_474470;
extern E_474470 D_L32_002ECF18[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9358_sda;
__asm__(".extern D_001D9358_sda, 4");

/* Sets the available flag of every entry in the table at D_L32_002ECF18: by one unlock bit, by
   all bits of a list, by a global flag or always, with D_001D9358_sda forcing it on. */
void func_L32_00474470(void) {
    s32 i = 0;
    s32 next;
    while (D_L32_002ECF18[i].f0 != 0) {
        switch (D_L32_002ECF18[i].mode) {
        case 1: {
            s32 k;
            D_L32_002ECF18[i].flag = 1;
            next = i + 1;
            for (k = 0; D_L32_002ECF18[i].c.list[k] != 0; k++) {
                u8 available = 0;
                if ((D_L32_002ECF18[i].flag && (D_00142BA0[D_L32_002ECF18[i].c.list[k] >> 2] & (1 << (D_L32_002ECF18[i].c.list[k] & 31)))) || D_001D9358_sda) available = 1;
                D_L32_002ECF18[i].flag = available;
            }
            break;
        }
        case 0:
        case 2: {
            E_474470 *entry = &D_L32_002ECF18[i];
            u8 available = 0;
            if ((D_00142BA0[D_L32_002ECF18[i].c.bit >> 2] & (1 << (D_L32_002ECF18[i].c.bit & 31))) || D_001D9358_sda) available = 1;
            entry->flag = available;
            next = i + 1;
            break;
        }
        case 3: {
            E_474470 *entry = &D_L32_002ECF18[i];
            u8 available = 0;
            if (D_00142693[0] || D_001D9358_sda) available = 1;
            entry->flag = available;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L32_002ECF18[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L32_00474470 */
