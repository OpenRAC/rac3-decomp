#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

#include "vu0.h"
extern void ammo_pickup_draw_sparkles_us(struct Moby *);

/* localdecomp:start func_L40_003D6410 */
/*
 * As there: fabs_asm keeps abs.s out of the jal delay slot, the callee returns s32 (unused), and
 * the $gp floats carry .extern size hints.
 */
#include "vu0.h"
extern u32 frame_counter_l40_us;
extern f32 ammo_sparkle_base_size_us;
__asm__(".extern D_L40_00246B08, 4");
extern f32 ammo_sparkle_size_step_us;
__asm__(".extern D_L40_00246B0C, 4");
extern s32 ammo_sparkle_normal_blend_us;
__asm__(".extern D_L40_00246B10, 4");
extern s32 ammo_sparkle_texture_index_us;
__asm__(".extern D_L40_00246B14, 4");
extern void vec_scale_us(f32 *, f32 *, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 particle_spawn_still_mp(f32 *, s32, u8, s32, s32, s32, s32, s32, f32);

/* Draws four rotating sparkles around a pickup (same code as `pickup_glow_draw`, but with the two
   colours read from the pVar +0x28/+0x2C). @param moby the pickup moby */
void ammo_pickup_draw_sparkles_us(struct Moby *a0) {
    f32 v[4];
    s32 i;
    s32 t;
    s32 c;
    s32 b;
    struct AmmoPickup2Vars *st = a0->pvar;

    vec_scale_us(v, (f32 *)a0, 0.0009765625f);
    for (i = 0; i < 4; i++) {
        t = (frame_counter_l40_us + i * 20) & 0xFF;
        c = colour_lerp_us(st->unk_28, st->unk_2C, fabs_asm(0.5f - (f32)(255 - t) / 255.0f));
        b = *(u8 *)&frame_counter_l40_us;
        if (i & 2) {
            b = b * 2;
        }
        if (i & 1) {
            b = 255 - b;
        }
        particle_spawn_still_mp(v, c, b, ammo_sparkle_texture_index_us, ammo_sparkle_normal_blend_us, 2, 0, 0,
                          (ammo_sparkle_base_size_us + (f32)i * ammo_sparkle_size_step_us) * (a0->scale / a0->pclass->scale));
    }
}
/* localdecomp:end func_L40_003D6410 */
