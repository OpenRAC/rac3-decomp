#include "common.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;

/* localdecomp:start func_L23_00309798 */
extern u8 *func_003C24B0(s32, s32);
extern s32 func_L01_00424B88(void *, s32, f32, f32);
extern u8 *D_L23_001DC5F4;
extern u8 D_L23_001D6160;
extern s32 D_L23_001D6164;
extern long D_L23_001D6168;
extern u8 D_L23_001D6170;
extern s32 D_L23_001D6174;
extern long D_L23_001D6178;
__asm__(".extern D_L23_001DC5F4, 4");
__asm__(".extern D_L23_001D6160, 16");
__asm__(".extern D_L23_001D6164, 16");
__asm__(".extern D_L23_001D6168, 16");
__asm__(".extern D_L23_001D6170, 16");
__asm__(".extern D_L23_001D6174, 16");
__asm__(".extern D_L23_001D6178, 16");
/* Spawns the single moby of class 0x5F3 (probably a chargeable shot) for owner at pos, with a
   light, and records it in D_L23_001DC5F4. Returns the new moby, or 0 if none could be spawned;
   a moby spawned while the slot was already taken is returned uninitialized. */
u8 *func_L23_00309798(u8 *owner, u128_t *pos) {
    u8 *moby = func_003C24B0(0x5F3, 0x80);
    u8 *vars;
    if (moby != 0 && D_L23_001DC5F4 == 0) {
        *(u8 **)(moby + 0xB8) = owner;
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0xFF;
        moby[0x31] = 1;
        moby[0x20] = 0;
        vars = *(u8 **)(moby + 0x68);
        *(u128_t *)(moby + 0x10) = *pos;
        D_L23_001D6164 = 0xFF;
        D_L23_001D6174 = 0xFFFFFF;
        D_L23_001D6178 = 0x1F00000042L;
        D_L23_001DC5F4 = moby;
        D_L23_001D6168 = 0;
        D_L23_001D6160 = 0;
        D_L23_001D6170 = 0;
        *(s32 *)(vars + 0x10) = 0;
        *(s16 *)(vars + 0x2C) = func_L01_00424B88(pos, 0, 0.0f, 0.0f);
    }
    return moby;
}
/* localdecomp:end func_L23_00309798 */

/* localdecomp:start func_L23_00309888 */
__asm__(".extern D_L23_001DC5F4, 4");

/* Spawns the shot if there is none, storing variant in its pvars, then moves it to pos and marks
   it as still being charged this frame. */
void func_L23_00309888(u8 *owner, V4 pos, s32 variant) {
    u8 *moby;
    u8 *vars;
    if (D_L23_001DC5F4 == 0) {
        func_L23_00309798(owner, (u128_t *)&pos);
        if (D_L23_001DC5F4 == 0) {
            return;
        }
        moby = D_L23_001DC5F4;
        vars = *(u8 **)(moby + 0x68);
        if (*(s16 *)(moby + 0xAA) != 0x5F3) {
            return;
        }
        *(s16 *)(vars + 0x40) = variant;
    }
    moby = D_L23_001DC5F4;
    vars = *(u8 **)(moby + 0x68);
    *(V4 *)(moby + 0x10) = pos;
    *(s16 *)(vars + 0x2E) = 1;
}
/* localdecomp:end func_L23_00309888 */
