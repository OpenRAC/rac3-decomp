#include "common.h"

/* localdecomp:start func_L40_0041D9E0 */
/* moby_data_block_get: Class interface lookup that returns the 8-byte block at pVar +0x20 and its size.
 * @param a0 the moby.
 * @param a1 receives the pointer.
 * @param a2 receives the size 8.
 */
s32 func_L40_0041D9E0(u8 *moby, u8 **data_out, s32 *size_out) {
    u8 *pvar = *(u8 **)(moby + 104);
    *size_out = 8;
    *data_out = pvar + 32;
    return 0;
}
/* localdecomp:end func_L40_0041D9E0 */

/* localdecomp:start func_L40_0041DA00 */
extern s32 D_L40_00249840;
__asm__(".extern D_L40_00249840, 16");
extern s32 D_L40_00249844;
__asm__(".extern D_L40_00249844, 16");
extern u8 *D_L40_00241640;
__asm__(".extern D_L40_00241640, 16");
extern u8 *D_L40_0024845C;
__asm__(".extern D_L40_0024845C, 16");
extern u16 *D_L40_0028EA20[];
typedef struct { u8 pad[0x60]; s32 a60[8]; } T_0041DA00;
typedef struct { u8 pad[0x20C]; T_0041DA00 *p20C; } S_0041DA00;
extern S_0041DA00 D_L40_00357260;
extern u8 *D_L40_0024845C_0041DA00;
extern s32 D_L40_00248498;
typedef struct { u8 pad0[0x20]; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; u8 f40[1]; } V_0041DA00;
extern void func_L40_004897A8(void *, s32);
extern void func_003C2880(void *);
extern void func_L40_0041D4B8(void *, s32, s32);
extern s32 func_L39_0066C828(void *, s32, s32);
extern void func_L40_0041DC00(void *, s32);
extern void func_L40_00489BC0(void *, void *, s32);

/* node_update: Moby update of a node (control point). State 0: when the game setting at D_L40_00241640 +0x18F is 0 the node and its listed decoration mobys (D_L40_0028EA20) are removed; otherwise it becomes a guber,
 * finds its index among the 8 node mobys (pVar +0x2C) and sets its start colour. Every frame it updates its colour (node_update_colour) and runs func_L40_00489BC0.
 * @param moby the node moby.
 */
void func_L40_0041DA00(u8 *moby) {
    V_0041DA00 *pvar;
    u16 *decor;
    u8 *decor_moby;
    s32 i;

    pvar = *(V_0041DA00 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        D_L40_00249840 = 0;
        D_L40_00249844 = 0;
        if (((s8 *)D_L40_00241640)[0x18F] == 0) {
            func_L40_004897A8(moby, -1);
            if (pvar->f3C >= 0) {
                func_003C2880(D_L40_0024845C_0041DA00 + (pvar->f3C << 8));
            }
            decor = D_L40_0028EA20[pvar->f34];
            while ((pvar->f34 & 0xFF) != 0xFF && pvar->f34 <= D_L40_00248498 && decor != 0
                   && ((s16)decor[-1] >= 0 || decor == D_L40_0028EA20[pvar->f34])) {
                decor_moby = D_L40_0024845C + ((*decor & 0x7FFF) << 8);
                if (decor_moby == 0) {
                    break;
                }
                func_003C2880(decor_moby);
                decor++;
            }
            func_L40_0041D4B8(moby, -1, 1);
            func_003C2880(moby);
            return;
        }
        func_L39_0066C828(moby, -1, 1);
        pvar->f2C = -1;
        pvar->f20 = 0;
        pvar->f24 = 0;
        for (i = 0; i < 8; i++) {
            if (D_L40_0024845C + (D_L40_00357260.p20C->a60[i] << 8) == moby) {
                pvar->f2C = i;
                break;
            }
        }
        moby[0x20] = 1;
        pvar->f30 = 0x80FFFFFF;
    }
    func_L40_0041DC00(moby, 0);
    func_L40_00489BC0(moby, pvar->f40, -1);
}
/* localdecomp:end func_L40_0041DA00 */
