#include "common.h"

/* localdecomp:start func_L40_0041B090 */
#include "vu0.h"
typedef struct { s32 w0; s32 w4; s32 w8; s16 h0C; s16 h0E; u8 pad10[0x10]; } V_0041B090;
typedef struct { u8 pad0[0x188]; s8 b188; s8 b189; s8 b18A; } G_0041B090;
__asm__(".extern D_L39_00241640, 4");
extern G_0041B090 *D_L39_00241640;
__asm__(".extern D_L40_0024845C, 4");
extern u8 *D_L40_0024845C;
extern void func_L40_00489BC0(void *, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 *func_L39_00668620(void *);
extern f32 func_0038CE68(void *, void *);

/* linked_vehicle_flags_update: update of a moby that picks one of up to three linked mobys (indices at pVar +0x0, +0x4, +0x8; h0C selects 1..3, or 4 to take the first whose match-setting byte D_L39_00241640 +0x188/189/18A is set)
 * and sets flags in the target's var block +0x2F8: 0x400 when it sits within 0.2 of its anchor (+0x290) or is in state 7, 8 or 10, and 0x100 or 0x200 from h0E (0 or 1). A target in state 8 goes to 7.
 * @param moby the linking moby */
void func_L40_0041B090(u8 *moby) {
    s32 target_index = -1;
    V_0041B090 *link_vars = *(V_0041B090 **)(moby + 0x68);
    u8 st = moby[0x20];
    u8 *target;
    u8 *target_vars;
    u32 delta[4] __attribute__((aligned(16)));

    if (st == 0) {
        moby[0x30] = 0xFF;
        func_L40_00489BC0(moby, &link_vars->pad10, -1);
        func_L01_004450F0(moby, 1, -1);
    } else if (st == 1) {
        if (link_vars->h0C != 0) {
            switch (link_vars->h0C) {
            case 1:
                target_index = link_vars->w0;
                break;
            case 2:
                target_index = link_vars->w4;
                break;
            case 3:
                target_index = link_vars->w8;
                break;
            case 4:
                if (link_vars->w0 >= 0 && D_L39_00241640->b188 != 0) {
                    target_index = link_vars->w0;
                } else if (link_vars->w4 >= 0 && D_L39_00241640->b189 != 0) {
                    target_index = link_vars->w4;
                } else if (link_vars->w8 >= 0 && D_L39_00241640->b18A != 0) {
                    target_index = link_vars->w8;
                }
                break;
            }
            link_vars->h0C = 0;
        }
        func_L40_00489BC0(moby, &link_vars->pad10, -1);
    }
    if (target_index >= 0) {
        target = D_L40_0024845C + target_index * 256;
        target_vars = func_L39_00668620(target);
        vec_sub_ba(delta, target_vars + 0x290, target + 0x10);
        if (link_vars->h0E != -1) {
            if (func_0038CE68(delta, delta) < 0.2f || target[0xBC] == 8 || target[0xBC] == 10 || target[0xBC] == 7) {
                *(u32 *)(target_vars + 0x2F8) |= 0x400;
            }
        }
        if (link_vars->h0E == 0) {
            *(u32 *)(target_vars + 0x2F8) = (*(u32 *)(target_vars + 0x2F8) & ~0x200) | 0x100;
        } else if (link_vars->h0E == 1) {
            *(u32 *)(target_vars + 0x2F8) = (*(u32 *)(target_vars + 0x2F8) & ~0x100) | 0x200;
        }
        if (target[0xBC] == 8) {
            target[0xBC] = 7;
            *(s32 *)(target_vars + 0x2F0) = 1;
        }
    }
}
/* localdecomp:end func_L40_0041B090 */
