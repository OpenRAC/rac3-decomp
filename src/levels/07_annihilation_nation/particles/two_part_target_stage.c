#include "common.h"

/* localdecomp:start func_L07_003A3B40 */
extern s32 func_L01_0033D178(void *);
extern s32 D_L07_001DF41C;
extern s32 D_L07_001DF41C_sda;
__asm__(".extern D_L07_001DF41C, 16");
__asm__(".extern D_L07_001DF41C_sda, 4");

/* Looks at the two mobys named in the pvars: returns 0 while the first is still in play, 1 when
   the first is out and the second is still in play, and -1 when there is nothing left. */
s32 func_L07_003A3B40(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    s32 second, second_out;

    if (func_L01_0033D178((u8 *)D_L07_001DF41C + (*(s32 *)vars << 8)) == 0)
        return 0;
    second = *(s32 *)(vars + 4);
    if (second != -1) {
        second_out = func_L01_0033D178((u8 *)D_L07_001DF41C_sda + (second << 8));
        if (second_out == 0)
            return 1;
    }
    return -1;
}
/* localdecomp:end func_L07_003A3B40 */

/* localdecomp:start func_L07_003A3BB0 */
extern s32 func_L07_003A3B40(void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32,
                              f32, f32, f32, f32, f32, f32);
extern void func_L01_0033D0E8(u8 *);
extern u8 D_L07_001D66B0[8];
extern s32 D_L07_001DF41C;
__asm__(".extern D_L07_001DF41C, 16");

/* If the moby's two-part target is at the given stage, bursts the matching part into debris and
   takes it out of play. */
void func_L07_003A3BB0(void *moby, s32 stage) {
    s32 current;
    u8 *vars;
    u8 *part;
    s32 idx;

    current = func_L07_003A3B40(moby);
    if (current != stage)
        return;
    vars = *(u8 **)((u8 *)moby + 0x68);
    if (current != 0)
        idx = *(s32 *)(vars + 4);
    else
        idx = *(s32 *)vars;
    part = (u8 *)D_L07_001DF41C;
    part += idx << 8;
    func_L01_00451FE0(part, 0x25, D_L07_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f,
                      6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    func_L01_0033D0E8(part);
}
/* localdecomp:end func_L07_003A3BB0 */
