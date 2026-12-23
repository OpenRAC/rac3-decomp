#include "common.h"

typedef int Quad_3B4FB0 __attribute__((mode(TI)));
typedef struct Vars_3B4FB0 {
    s32 cuboid_index;
    f32 alpha;
    s32 w8;
    s32 triggered;
    s32 w10;
    s32 sound_slot;
    s32 charge_time;
} Vars_3B4FB0;
typedef struct Rec_3B4FB0 {
    u8 pad0[0x10];
    f32 e10[4];
    f32 e20[4];
    Quad_3B4FB0 pos;
    u8 pad40[0x40];
} Rec_3B4FB0;

/* localdecomp:start func_L11_003B4FB0 */
/* PAL port of the NTSC-U match src/us/levels/func_L11_003B30A8.c */

extern Rec_3B4FB0 *D_L11_001DEF00_003B30A8;
__asm__(".extern D_L11_001DEF00_003B30A8, 16");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001BBC40[];
extern void func_0038CC88(void *, void *, s32);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C7C38(void *);
extern void func_003C2880(void *);
extern void func_L01_003F5E88(void *);
extern void func_L01_004450F0(void *, s32, s32);

/* Initializes the effect volume: converts its charge time to 50 Hz frames (values under 10 are
   seconds), takes its position, orientation and size from its cuboid, removes it if its progress
   flag is already set, and starts it in state 1 or 2. */
void func_L11_003B4FB0(void *moby_ptr) {
    u8 *moby = (u8 *)moby_ptr;
    Vars_3B4FB0 *pvars = *(Vars_3B4FB0 **)(moby + 0x68);
    f32 inv_size;
    f32 len_x;
    f32 len_y;
    f32 size;
    u8 *basis;
    Rec_3B4FB0 *cuboids;

    pvars->alpha = 1.0f;
    pvars->sound_slot = -1;
    pvars->w8 = 0;
    pvars->w10 = 0;
    if (pvars->charge_time < 10) {
        pvars->charge_time = (s32)((f32)pvars->charge_time * 50.0f);
    } else {
        pvars->charge_time = (pvars->charge_time * 5 + 2) / 6;
    }
    basis = moby + 0xC0;
    cuboids = D_L11_001DEF00_003B30A8;
    *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 0x145;
    *(Quad_3B4FB0 *)(moby + 0x10) = cuboids[pvars->cuboid_index].pos;
    func_0038CC88(basis, &D_L11_001DEF00_003B30A8[pvars->cuboid_index], 0x30);
    len_x = func_0038CEA8(D_L11_001DEF00_003B30A8[pvars->cuboid_index].e10);
    len_y = func_0038CEA8(D_L11_001DEF00_003B30A8[pvars->cuboid_index].e20);
    size = len_y < len_x ? len_x : len_y;
    inv_size = 1.0f / size;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * size;
    func_0038CE20(basis, basis, inv_size);
    func_0038CE20(moby + 0xD0, moby + 0xD0, inv_size);
    func_0038CE20(moby + 0xE0, moby + 0xE0, inv_size);
    func_003C7C38(moby);
    if (D_001BBC40[moby[0xB0] + (D_001D545C << 4)] & 0x80) {
        func_003C2880(moby);
        return;
    }
    func_L01_003F5E88(moby);
    if (pvars->triggered != 0) {
        pvars->alpha = 0.0f;
        func_L01_004450F0(moby, 1, 1);
    } else {
        pvars->alpha = 1.0f;
        func_L01_004450F0(moby, 2, 1);
    }
}
/* localdecomp:end func_L11_003B4FB0 */
