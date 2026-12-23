#include "common.h"

/* localdecomp:start func_L07_003D2AB8 */
typedef int Q_003D2AB8 __attribute__((mode(TI)));
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C4DA8(void *, void *, void *, void *);
extern u8 D_L07_001D66B0[] __attribute__((section(".sdata")));

/* Update of a moby that feeds the change in its rotation to func_003C4DA8, probably so that part
   of it sways as it turns. */
void func_L07_003D2AB8(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (moby[0x20] == 0) {
        *(Q_003D2AB8 *)(vars + 0x70) = *(Q_003D2AB8 *)(moby + 0xF0);
        *(s32 *)(vars + 0x6C) |= 0x10;
        func_L01_004450F0(moby, 1, -1);
    }
    func_003C4DA8(vars + 0x30, D_L07_001D66B0, vars + 0x70, moby + 0xF0);
    *(Q_003D2AB8 *)(vars + 0x70) = *(Q_003D2AB8 *)(moby + 0xF0);
}
/* localdecomp:end func_L07_003D2AB8 */

/* localdecomp:start func_L07_003D2B30 */
void func_L07_003D2BE0(void *arg0);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);

/* Update of a hidden moby that pulses in color; initializes it on the first frame. */
void func_L07_003D2B30(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    if (*(u8 *)(moby + 0x20) == 0) {
        func_L07_003D2BE0(moby);
    }
    func_L01_00451DB8(moby, vars + 8, 0x7FC81414, 0x7FC81460, 0.0942477882f);
}
/* localdecomp:end func_L07_003D2B30 */

/* localdecomp:start func_L07_003D2B98 */
/* If byte i of the moby's private data is set, unhides the moby and restores its collision. */
void func_L07_003D2B98(u8 *moby, s32 slot) {
    if ((*(u8 **)(moby + 0x68))[slot] != 0) {
        u8 *moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= 0xFFBC;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    }
}
/* localdecomp:end func_L07_003D2B98 */

/* localdecomp:start func_L07_003D2BE0 */
void func_L01_004AA7E8(s32, s32);
void func_L01_004450F0(void *, s32, s32);

/* Initializes the moby as disabled: no collision, hidden flags set and sounds stopped, then
   state 1. */
void func_L07_003D2BE0(void *moby) {
    *(s32 *)((u8 *)moby + 0x98) = 0;
    *(u16 *)((u8 *)moby + 0x34) = (u16) (((*(u16 *)((u8 *)moby + 0x34)) | 0x43) & 0xEFFF);
    func_L01_004AA7E8((s32) moby, 1);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L07_003D2BE0 */
