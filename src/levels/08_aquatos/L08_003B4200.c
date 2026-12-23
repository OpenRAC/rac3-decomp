#include "common.h"

/* localdecomp:start func_L08_003B4200 */
#include "vu0.h"

typedef struct {
    f32 speed;
    f32 trigger_range;
    long saved_color;
    f32 bob_phase;
    f32 bob_offset;
    s32 sound_slot;
} P_003B4200;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x38 - 0x21];
    long d38;
    u8 pad40[0x68 - 0x40];
    P_003B4200 *p68;
    u8 pad6C[0xA8 - 0x6C];
    u8 bA8;
    u8 padA9[0xBC - 0xA9];
    u8 bBC;
} M_003B4200;

extern u8 D_001A30B0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];
extern s32 D_L08_001E8A98 __attribute__((section(".data")));
extern f32 D_L08_001DE5D0 __attribute__((section(".sdata")));
extern f32 D_L08_001DE5D4 __attribute__((section(".sdata")));
__asm__(".extern D_L08_001DE5D0, 4");
__asm__(".extern D_L08_001DE5D4, 4");
extern f32 func_00382538(void);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);

/* Updates a homing bomb: it hums until the hero comes within range, then flies at him with a
   fuse that blinks red and beeps, and explodes when the fuse runs out. Touching the hero cuts
   the fuse short. */
void func_L08_003B4200(void *arg) {
    M_003B4200 *moby = arg;
    P_003B4200 *pvars = moby->p68;

    switch (moby->b20) {
    case 0:
        pvars->bob_phase = func_00382538();
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1: {
        s32 slot = pvars->sound_slot;
        u8 *sound;
        if (slot == -1 || (sound = D_001A30B0 + (slot << 7), *(void **)(sound + 0xDC) != moby) || sound[0xD0] == 0) {
            pvars->sound_slot = func_003A52A0(2, 4, moby);
        }
        if (func_0038CF00(&moby->pos, D_001A4C60) <= pvars->trigger_range) {
            func_L01_004450F0(moby, 2, -1);
        }
        break;
    }
    case 2: {
        vu0_v4 step __attribute__((aligned(16)));
        s32 hit_hero;
        vec_sub_ba(&step, D_001A4BE0 + 0xD0, &moby->pos);
        func_0038CF68(&step, &step, pvars->speed * 0.020000001f);
        vec_add_ba(&moby->pos, &step, &moby->pos);
        hit_hero = 0;
        if (func_L01_003FB640(&moby->pos, 1, (u8 *)moby, 1.5f) != 0 && D_L08_001E8A98 == *(s32 *)(D_001A4BE0 + 0x25C0)) {
            hit_hero = 1;
        }
        if (moby->bBC == 0) {
            moby->bBC = 0x95;
            pvars->saved_color = moby->d38;
            *(s32 *)&pvars->saved_color = *(s32 *)&moby->d38;
        } else if (moby->bBC > 0xC && hit_hero) {
            f32 r = 5.0f;
            moby->bBC = (func_003824E0(r, 15.0f) * r + 2.0f) / 6.0f;
        }
        if (moby->bBC % 50 == 0x2F || moby->bBC == 0xB) {
            func_003A52A0(0, 0x20, moby);
        }
        if (moby->bBC % 50 >= 0x22 || moby->bBC < 0xC) {
            func_L01_0043B9E8(moby, 0xC8, 0x40, 0x40);
        } else {
            moby->d38 = pvars->saved_color;
        }
        if (moby->bBC == 1) {
            moby->d38 = pvars->saved_color;
            func_L01_004450F0(moby, 3, -1);
        }
        moby->bA8 = 0xFF;
        moby->bBC--;
        break;
    }
    case 3:
        func_003A52A0(1, 0x20, moby);
        func_L01_003303B8((u8 *)&moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 2, 1.0f, 0.0f, 4.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 1, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
            0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        func_003C2880(moby);
        return;
    }
    func_L01_0044EAE0(moby, &pvars->bob_phase, &pvars->bob_offset, D_L08_001DE5D0, D_L08_001DE5D4 * 0.017453292f * 0.020000001f, -1.0f);
}
/* localdecomp:end func_L08_003B4200 */
