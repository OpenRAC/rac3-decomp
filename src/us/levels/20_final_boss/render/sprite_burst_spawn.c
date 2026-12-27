#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_20.h"
#include "names/us/levels/shared.h"
#include "structs/final_boss_records.h"
#include "structs/particle.h"

/* localdecomp:start func_L20_003F2480 */
#include "vu0.h"
__asm__(".extern D_L20_001DF498_003F2480, 1");
__asm__(".extern D_L20_001DF499, 1");
__asm__(".extern D_L20_001DF49A, 1");
__asm__(".extern D_L20_001DF49B, 1");
__asm__(".extern D_L20_001DF49C_003F2480, 4");
__asm__(".extern D_L20_001DF4A0_003F2480, 4");
extern u8 D_L20_001DF498_003F2480;
extern u8 sprite_burst_end_alpha_us;
extern u8 sprite_burst_rare_start_alpha_us;
extern u8 sprite_burst_rare_end_alpha_us;
extern f32 D_L20_001DF49C_003F2480;
extern s32 D_L20_001DF4A0_003F2480;
extern u8 D_L20_00220258_003F2480[];
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern f32 rand_range_us(f32, f32);
extern void sprite_burst_get_colors(s32 *, s32 *, s32 *, s32 *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns count sprite particles at pos, flying along dir with a random sideways x jitter, in two
   colors chosen by sel. Now and then (one call in `sprite_burst_alt_odds`) it uses a larger
   alternative texture and color set instead. */
void sprite_burst_spawn_us(vu0_v4 *pos, s32 life, s32 count, s32 sel, void *dir, f32 speed, f32 sx, f32 sy, f32 sz, f32 spread) {
    vu0_v4 w;
    vu0_v4 v;
    vu0_v4 u;
    s32 c0;
    s32 c1;
    s32 c2;
    s32 alt;
    u8 r0;
    u8 r1;
    s32 i;
    s32 col;
    struct Particle *e;
    r0 = D_L20_001DF498_003F2480;
    r1 = sprite_burst_end_alpha_us;
    alt = rand_below_us(D_L20_001DF4A0_003F2480) == 0;
    if (alt) {
        sel = 4;
        sx *= D_L20_001DF49C_003F2480;
        sy *= D_L20_001DF49C_003F2480;
        r0 = sprite_burst_rare_start_alpha_us;
        r1 = sprite_burst_rare_end_alpha_us;
    }
    sprite_burst_get_colors(&sel, &c0, &c1, &c2);
    *(vu0_q *)&v = 0;
    v.x = 1.0f;
    for (i = 0; i < count; i++) {
        struct SpriteBurstSpawnEffects *g = D_L20_00220258_003F2480;
        vec_set_length_us(&w, dir, speed * 0.0166666675f);
        vec_scale_us(&u, &v, rand_range_us(0.2f, spread) * 0.0166666675f);
        vec_add_ab(&w, &u, &w);
        col = rand_below_us(2) ? c1 : c0;
        e = particle_spawn_sprite_us(pos, &w, life, col, rand_int_us(-2, 2), r0, r1, sx * 210000.0f, sy * 210000.0f, sz * 0.00027777778450399637f, 4);
        if (e != 0) {
            e->texture = alt ? (((u8 *)g->unk_184))[4] : (((u8 *)g->unk_10))[0];
            e->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L20_003F2480 */
