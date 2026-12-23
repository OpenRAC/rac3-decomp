#include "common.h"

/* localdecomp:start func_L26_004A6CC8 */
typedef struct { s32 f0; s32 p4; s32 p8; union { u32 bit; u32 *list; } c; s32 mode; u8 flag; u8 pad[3]; } E_4A6CC8;
extern E_4A6CC8 D_L26_002EC598[];
extern u32 D_00142BA0[];
extern u8 D_00142693[];
extern s32 D_001D9398_sda;
__asm__(".extern D_001D9398_sda, 4");

/* Recomputes the unlocked flag of every row of a menu table from its mode: a game bit, a list of
   game bits that must all be set, the byte at D_00142693, or always. A non-zero D_001D9398
   passes every test. */
void func_L26_004A6CC8(void) {
    s32 i = 0;
    s32 next;
    while (D_L26_002EC598[i].f0 != 0) {
        switch (D_L26_002EC598[i].mode) {
        case 1: {
            s32 k;
            D_L26_002EC598[i].flag = 1;
            next = i + 1;
            for (k = 0; D_L26_002EC598[i].c.list[k] != 0; k++) {
                u8 v = 0;
                if ((D_L26_002EC598[i].flag && (D_00142BA0[D_L26_002EC598[i].c.list[k] >> 2] & (1 << (D_L26_002EC598[i].c.list[k] & 31)))) || D_001D9398_sda) v = 1;
                D_L26_002EC598[i].flag = v;
            }
            break;
        }
        case 0:
        case 2: {
            E_4A6CC8 *e = &D_L26_002EC598[i];
            u8 v = 0;
            if ((D_00142BA0[D_L26_002EC598[i].c.bit >> 2] & (1 << (D_L26_002EC598[i].c.bit & 31))) || D_001D9398_sda) v = 1;
            e->flag = v;
            next = i + 1;
            break;
        }
        case 3: {
            E_4A6CC8 *e = &D_L26_002EC598[i];
            u8 v = 0;
            if (D_00142693[0] || D_001D9398_sda) v = 1;
            e->flag = v;
            next = i + 1;
            break;
        }
        case 4:
        default:
            D_L26_002EC598[i].flag = 1;
            next = i + 1;
            break;
        }
        i = next;
    }
}
/* localdecomp:end func_L26_004A6CC8 */
