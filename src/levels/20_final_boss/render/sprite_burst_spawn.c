#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/final_boss_records.h"
#include "structs/gameplay_types.h"
#include "structs/render_types.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"


/* localdecomp:start func_L20_003F45B8 */
#include "vu0.h"
__asm__(".extern D_L20_001DF458, 1");
__asm__(".extern D_L20_001DF459, 1");
__asm__(".extern D_L20_001DF45A, 1");
__asm__(".extern D_L20_001DF45B, 1");
__asm__(".extern D_L20_001DF45C, 4");
__asm__(".extern D_L20_001DF460, 4");
extern u8 sprite_burst_start_alpha;
extern u8 sprite_burst_end_alpha;
extern u8 sprite_burst_alt_start_alpha;
extern u8 sprite_burst_alt_end_alpha;
extern f32 sprite_burst_alt_size_scale;
extern s32 sprite_burst_alt_odds;
extern u8 particle_texture_lists[];
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern void sprite_burst_get_colors(s32 *, s32 *, s32 *, s32 *);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern struct Particle *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Spawns count sprite particles at pos, flying along dir with a random sideways x jitter, in two
   colors chosen by sel. Now and then (one call in `sprite_burst_alt_odds`) it uses a larger alternative
   texture and color set instead. */
void sprite_burst_spawn(vu0_v4 *pos, s32 life, s32 count, s32 sel, void *dir, f32 speed, f32 start_size, f32 end_size, f32 gravity, f32 spread) {
    vu0_v4 velocity;
    vu0_v4 x_axis;
    vu0_v4 jitter;
    s32 color_a;
    s32 color_b;
    s32 color_flag;
    s32 is_alternate;
    u8 start_alpha;
    u8 end_alpha;
    s32 i;
    s32 color;
    struct Particle *particle;
    start_alpha = sprite_burst_start_alpha;
    end_alpha = sprite_burst_end_alpha;
    is_alternate = rand_below(sprite_burst_alt_odds) == 0;
    if (is_alternate) {
        sel = 4;
        start_size *= sprite_burst_alt_size_scale;
        end_size *= sprite_burst_alt_size_scale;
        start_alpha = sprite_burst_alt_start_alpha;
        end_alpha = sprite_burst_alt_end_alpha;
    }
    sprite_burst_get_colors(&sel, &color_a, &color_b, &color_flag);
    *(vu0_q *)&x_axis = 0;
    x_axis.x = 1.0f;
    for (i = 0; i < count; i++) {
        struct SpriteBurstSpawnEffects *effects = particle_texture_lists;
        vec_set_length(&velocity, dir, speed * 0.020000001f);
        vec_scale(&jitter, &x_axis, rand_range(0.2f, spread) * 0.020000001f);
        vec_add_ab(&velocity, &jitter, &velocity);
        color = rand_below(2) ? color_b : color_a;
        particle = particle_spawn_sprite(pos, &velocity, life, color, rand_int(-2, 2), start_alpha, end_alpha, start_size * 210000.0f, end_size * 210000.0f, gravity * 0.00040000002f, 4);
        if (particle != 0) {
            particle->texture = is_alternate ? (((u8 *)effects->unk_184))[4] : (((u8 *)effects->unk_10))[0];
            particle->blend = 0x44;
        }
    }
}
/* localdecomp:end func_L20_003F45B8 */

/* localdecomp:start func_L20_003F47E8 */
#include "vu0.h"
extern void sprite_burst_spawn(vu0_v4 *, s32, s32, s32, void *, f32, f32, f32, f32, f32);
/* Calls the sprite burst at a random offset from pos: up to spread either way in x and y and
   between 0 and height in z. The other arguments are passed through. */
void sprite_burst_spawn_scattered(void *pos, s32 life, s32 count, s32 sel, struct EruptionPatchVars *dir, f32 speed, f32 start_size, f32 end_size, f32 spread, f32 height, f32 gravity, f32 jitter) {
    vu0_v4 burst_pos;
    vu0_v4 offset;
    *(vu0_q *)&offset = 0;
    offset.x = rand_range(-spread, spread);
    offset.y = rand_range(-spread, spread);
    offset.z = rand_range(0.0f, height);
    burst_pos = offset;
    vec_add_ba(&burst_pos, &burst_pos, pos);
    sprite_burst_spawn(&burst_pos, life, count, sel, dir, speed, start_size, end_size, gravity, jitter);
}
/* localdecomp:end func_L20_003F47E8 */

/* localdecomp:start func_L20_003F4918 */
#include "vu0.h"
extern void vec_random_direction_length(f32 *, f32, f32);
__asm__(".extern D_L20_001DF02C, 4");
__asm__(".extern D_L20_001DF030, 4");
extern u32 eruption_rock_color_a;
extern u32 eruption_rock_color_b;


/* from rac3-decomp's `whip_wave_rocks` (its `high` branch, one rock, colours of case 0x2A) */
void eruption_rock_spawn(void *position) {
    vu0_v4 velocity;
    f32 size;
    u32 color;
    struct Particle *particle;
    vec_random_direction_length(&velocity.x, 0.020000001f, 0.050000004f);
    velocity.z = fabs_asm(velocity.z) + rand_range(7.0f, 10.5f) * 0.020000001f;
    size = rand_range(0.06f, 0.22f);
    color = rand_below(3) ? eruption_rock_color_a : eruption_rock_color_b;
    color = rand_below(3) ? 0x263438 : 0x273538;
    particle = particle_spawn_sprite(
        position, &velocity, (rand_int(90, 150) * 5 + 2) / 6, color, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.0062400005f, 0);
    if (particle != 0) {
        particle->texture = (((struct ParticleTextureLists *)particle_texture_lists)->unk_184)[rand_below(3) + 10];
        particle->blend = 0x44;
    }
}
/* localdecomp:end func_L20_003F4918 */
