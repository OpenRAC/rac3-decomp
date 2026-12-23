#include "common.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0053B6B0 */
extern u8 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 D_L39_0025F760[];
extern s32 func_L39_00632180(u8 *, f32 *, s32, f32, f32, f32);
extern s32 func_003D3CB0(f32 *, u8 *, s32, u8 *, s32);
extern void func_0038CE20(f32 *, void *, f32);
extern s32 func_L39_005FED60(u8 *, f32, u8 *, u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);
extern void func_L39_0053BA68(u8 *);
extern void func_L01_00404808(void *, void *);

/* While a shot is still in the hand (state 0) of a local player, works out where the throw would
   land, stores the point and surface direction in the shot's pvars, and queues the aim marker.
   Returns nonzero if there is a landing point; once thrown it only sets the +0x36 flag. */
s32 func_L39_0053B6B0(u8 *pvars, u8 *moby, u8 *launch_pos) {
    u8 *player = 0;
    s32 found;
    f32 eye[4];
    if (*(u16 *)(pvars + 0x7C) < 8) {
        player = D_L39_0024CE20[*(s16 *)(pvars + 0x7C)];
    }
    if (player == 0) {
        return 0;
    }
    if (moby[0x20] != 0) {
        *(s16 *)(pvars + 0x36) = 1;
        return 0;
    }
    found = 0;
    if (player[0x1A14] != 0) {
        func_L39_00632180(player, eye, 1, 0.0f, 0.0f, 0.37f);
        if (func_003D3CB0(eye, launch_pos, 0x32, moby, 0) != 0) {
            found = 1;
            func_0038CE20((f32 *)(pvars + 0x20), D_L39_0025F760 + 0x20, 0.0009765625f);
            *(u128_t *)(pvars + 0x10) = *(u128_t *)D_L39_0025F760;
        } else {
            found = func_L39_005FED60(player, 0.00472f, launch_pos, pvars, pvars + 0x10, pvars + 0x20, *(s32 *)(moby + 0xB8), 1, 0, (s32)(pvars + 0x78), 0);
        }
    }
    if (found != 0) {
        func_L01_00404808(func_L39_0053BA68, moby);
    }
    return found;
}
/* localdecomp:end func_L39_0053B6B0 */
