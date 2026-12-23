#include "common.h"

/* localdecomp:start func_L24_003AA3C0 */
extern u8 *func_003C24B0(s32, s32);
extern s32 func_L01_00445F40(void *, s32);
extern void func_L01_00456160(u8 *, u8 *);
extern void func_0038D308(void *, void *);
extern void func_003C7DD8(void *);
extern void func_003C29B0(u8 *);
extern void func_003C6FE0(u8 *);

/* Creates a ghost copy of a moby for the dissolve effect: same class, relative scale and
   animation pose, attached to the original and with no collision. Returns the copy, or 0 if none
   could be spawned. */
u8 *func_L24_003AA3C0(u8 *moby) {
    u8 *ghost;
    u16 mode_bits;
    ghost = func_003C24B0(0x1A94, 0x80);
    if (ghost == 0) {
        return 0;
    }
    func_L01_00445F40(ghost, *(s16 *)(moby + 0xAA));
    func_L01_00456160(ghost, moby);
    func_0038D308(ghost + 0xC0, ghost + 0xF0);
    *(f32 *)(ghost + 0x2C) = *(f32 *)(*(u8 **)(ghost + 0x24) + 0x24) * (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24));
    func_003C7DD8(ghost);
    mode_bits = *(u16 *)(ghost + 0x34);
    *(s32 *)(ghost + 0x98) = 0;
    mode_bits |= 0x100;
    mode_bits &= 0xFFDE;
    *(u16 *)(ghost + 0x34) = mode_bits;
    ghost[0x42] = ghost[0x43] = moby[0x43];
    ghost[0x40] = moby[0x40];
    ghost[0x41] = moby[0x41];
    func_003C29B0(ghost);
    *(s32 *)(ghost + 0x48) = 0;
    *(s32 *)(ghost + 0x44) = 0;
    func_003C6FE0(ghost);
    *(s32 *)(*(u8 **)(ghost + 0x68) + 0x44) = 0;
    return ghost;
}
/* localdecomp:end func_L24_003AA3C0 */
