#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L20_003F1EC0 */
#include "vu0.h"


extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern f32 rand_range_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void fx_billboard_us(void *, s32, u32, s32, f32, f32, f32);
extern f32 rand_angle_us(void);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void fx_beam(void *, void *, s32, s32, f32, f32, f32, u32, u32, u32, u32);
extern f32 D_L20_001E2E00_003F1EC0[];
__asm__(".extern D_L20_001E2E00_003F1EC0, 16");
__asm__(".extern D_L20_001DF450_003F1EC0, 4");
__asm__(".extern D_L20_001DF454_003F1EC0, 4");
__asm__(".extern D_L20_001DF458_003F1EC0, 4");
__asm__(".extern D_L20_001DF45C_003F1EC0, 4");
__asm__(".extern D_L20_001DF460_003F1EC0, 4");
__asm__(".extern D_L20_001DF464_003F1EC0, 4");
__asm__(".extern D_L20_001DF468_003F1EC0, 4");
__asm__(".extern D_L20_001DF46C_003F1EC0, 4");
extern s32 D_L20_001DF450_003F1EC0;
extern s32 D_L20_001DF454_003F1EC0;
extern f32 D_L20_001DF458_003F1EC0;
extern f32 D_L20_001DF45C_003F1EC0;
extern f32 D_L20_001DF460_003F1EC0;
extern f32 D_L20_001DF464_003F1EC0;
extern u32 D_L20_001DF468_003F1EC0;
extern u32 D_L20_001DF46C_003F1EC0;


/* Draws the orb's glow: several camera-facing quads in a pulsing color, and twelve beams from its
   center to ray ends that turn and grow to length 2.5. */
void energy_orb_glow_draw_us(struct Moby *obj) {
    EnergyOrbGlowDrawEnergyOrbGlowVars *s = obj->pvar;
    f32 d[4] __attribute__((aligned(16)));
    f32 a[4] __attribute__((aligned(16)));
    f32 b[4] __attribute__((aligned(16)));
    u32 col;
    s32 i;

    col = colour_lerp_us(D_L20_001DF450_003F1EC0, D_L20_001DF454_003F1EC0, fast_sin_us(D_L20_001DF458_003F1EC0) * 0.5f + 0.5f);
    D_L20_001DF458_003F1EC0 = angle_add_us(D_L20_001DF458_003F1EC0, rand_range_us(D_L20_001DF45C_003F1EC0, D_L20_001DF460_003F1EC0) * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    fx_billboard_us(&obj->position, 0x43, col, 1, 2.25f, -0.1f, s->unk_20);
    fx_billboard_us(&obj->position, 0x4B, 0x7FFFFFFF, 3, 2.0f, 0.025f, -s->unk_20);
    fx_billboard_us(&obj->position, 0x31, 0x7FFFFFFF, 3, 4.0f, 0.0f, -s->unk_24);
    fx_billboard_us(&obj->position, 0x31, 0x4FFFFFFF, 1, 4.0f, 0.08f, s->unk_24);
    fx_billboard_us(&obj->position, 0x31, 0x7FFFFFFF, 3, 4.0f, 0.0f, rand_angle_us());
    fx_billboard_us(&obj->position, 0x31, 0x4FFFFFFF, 1, 4.0f, 0.0f, rand_angle_us());
    for (i = 0; i < 12; i++) {
        vec_sub_ab(d, D_L20_001E2E00_003F1EC0, &obj->position);
        vec_rotate_axis_us(s->unk_C70[i], s->unk_C70[i], d, s->unk_D30[i]);
        s->unk_4C = s->unk_4C + 0.03f;
        if (2.5f < s->unk_4C) {
            s->unk_4C = 2.5f;
        }
        vec_set_length_us(s->unk_C70[i], s->unk_C70[i], s->unk_4C);
        vec_add_ab(a, s->unk_C70[i], &obj->position);
        *(vu0_q *)b = *(vu0_q *)&obj->position;
        fx_beam(a, b, 0x12, 1, D_L20_001DF464_003F1EC0, 3.0f, s->unk_D60, D_L20_001DF468_003F1EC0, D_L20_001DF468_003F1EC0, D_L20_001DF46C_003F1EC0, D_L20_001DF46C_003F1EC0);
    }
    s->unk_D60 = s->unk_D60 - rand_range_us(0.025f, 0.035f);
    if (s->unk_D60 <= -8.0f) {
        s->unk_D60 = s->unk_D60 + 8.0f;
    }
}
/* localdecomp:end func_L20_003F1EC0 */
