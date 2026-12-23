#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "names/variants/levels/32_vidcomic_4/weapons/lobbed_bomb_trail_particle_update.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

/* declared by functions of L32_003B41E8.c, which this file was cut from */
extern s32 lobbed_bomb_trail_blend;
extern u8 lobbed_bomb_trail_emitter[] __attribute__((section(".sdata")));
extern void lobbed_bomb_trail_particle_update(u8 *, u8 *);

/* localdecomp:start func_L32_003B43F8 */
extern f32 lobbed_bomb_trail_scatter_radius;
__asm__(".extern D_L32_001DED60, 4");
extern f32 lobbed_bomb_trail_offset_y;
__asm__(".extern D_L32_001DED74, 4");
extern s32 lobbed_bomb_trail_color_flagged;
__asm__(".extern D_L32_001DED1C, 4");
extern s32 lobbed_bomb_trail_color_plain;
__asm__(".extern D_L32_001DED20, 4");
extern s32 lobbed_bomb_trail_color_base;
__asm__(".extern D_L32_001DED50, 4");
extern f32 lobbed_bomb_trail_size_min;
__asm__(".extern D_L32_001DED8C, 4");
extern f32 lobbed_bomb_trail_size_max;
__asm__(".extern D_L32_001DED88, 4");
__asm__(".extern D_L32_001DED54, 4");
extern f32 D_L32_001DED7C;
__asm__(".extern D_L32_001DED7C, 4");
extern f32 D_L32_001DED78;
__asm__(".extern D_L32_001DED78, 4");
extern f32 D_L32_001DED84;
__asm__(".extern D_L32_001DED84, 4");
extern f32 D_L32_001DED80;
__asm__(".extern D_L32_001DED80, 4");
extern f32 lobbed_bomb_trail_speed;
__asm__(".extern D_L32_001DEDC8, 4");
extern f32 lobbed_bomb_arc_step;
__asm__(".extern D_L32_001DECF0, 4");
extern f32 lobbed_bomb_trail_spin_rate;
__asm__(".extern D_L32_001DED70, 4");
extern f32 lobbed_bomb_trail_alpha;
__asm__(".extern D_L32_001DED6C, 4");
/* `lobbed_bomb_arc_point` with its pointer parameter before the floats (the EABI registers are the same) */
extern void lobbed_bomb_arc_point(void *, void *, f32 *, f32, f32);
extern void rand_direction(void *, f32, f32);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);

typedef struct {
    u8 *moby;
    s32 pad_4;
    s16 life;
    u16 flags;
    s16 pad_c;
    u16 color;
    f32 t;
    f32 u;
    f32 size;
} LobbedBombTrailState;

typedef struct {
    u8 pad_0[3];
    u8 blend;
    u32 rgba;
    u8 rotation;
    u8 pad_9;
    s16 age;
    f32 size;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} LobbedBombTrailParticle;

/* Particle update for the projectile's trail. On the first frame it places the particle near the
   trail's tail; after that it moves it forward along the arc and animates its size, rotation and
   fade. */
void lobbed_bomb_trail_particle_update(u8 *particle, u8 *info) {
    LobbedBombTrailParticle *s = (LobbedBombTrailParticle *)particle;
    LobbedBombTrailState *state = (LobbedBombTrailState *)info;
    u8 *moby;
    u8 *pvars;
    u8 *emitter;
    f32 size;
    f32 t;
    f32 size_scale;
    f32 speed_scale;
    f32 start_rotation;
    f32 end_rotation;
    u16 spin;
    vu0_v4 arc_pos;
    vu0_v4 next_arc_pos;
    vu0_v4 step;

    if (state == 0)
        return;
    moby = state->moby;
    emitter = lobbed_bomb_trail_emitter;
    if (moby == 0 || emitter == 0)
        return;
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0)
        return;
    if (state->flags & 1) {
        state->t = (*(f32 *)(pvars + 0x34) - *(f32 *)(pvars + 0x3C) * 0.3f < 0.0f) ? 0.0f : *(f32 *)(pvars + 0x34) - *(f32 *)(pvars + 0x3C) * 0.3f;
        lobbed_bomb_arc_point(moby, &arc_pos, &state->t, -1.0f, 0.01f);
        rand_direction(&s->x, 0.0f, lobbed_bomb_trail_scatter_radius);
        vec_add_ab(&s->x, &s->x, &arc_pos);
        s->y += lobbed_bomb_trail_offset_y;
        state->u = rand_range(0.0f, 1.0f);
        s->rgba = colour_lerp(lobbed_bomb_trail_color_base, *(s32 *)(pvars + 0x40) ? lobbed_bomb_trail_color_flagged : lobbed_bomb_trail_color_plain, rand_range(0.0f, 1.0f));
        size = rand_range(lobbed_bomb_trail_size_min, lobbed_bomb_trail_size_max);
        state->size = size;
        s->size = size;
        s->blend = lobbed_bomb_trail_blend;
    }
    t = cycle_phase_curve(1, 0, 0, (f32)s->age, (f32)state->life, 1.0f);
    size_scale = (1.0f < (1.0f - t) / (1.0f - lerp(D_L32_001DED7C, D_L32_001DED78, state->u)))
        ? 1.0f : (1.0f - t) / (1.0f - lerp(D_L32_001DED7C, D_L32_001DED78, state->u));
    speed_scale = (1.0f < (1.0f - t) / (1.0f - lerp(D_L32_001DED84, D_L32_001DED80, state->u)))
        ? 1.0f : (1.0f - t) / (1.0f - lerp(D_L32_001DED84, D_L32_001DED80, state->u));
    lobbed_bomb_arc_point(moby, &arc_pos, &state->t, -1.0f, 0.01f);
    state->t = (1.0f < state->t + lobbed_bomb_trail_speed * speed_scale * lobbed_bomb_arc_step) ? 1.0f : state->t + lobbed_bomb_trail_speed * speed_scale * lobbed_bomb_arc_step;
    lobbed_bomb_arc_point(moby, &next_arc_pos, &state->t, -1.0f, 0.01f);
    vec_sub_ba(&step, &next_arc_pos, &arc_pos);
    vec_add_ab(&s->x, &s->x, &step);
    spin = state->color;
    start_rotation = (f32)(spin & 0xFF);
    end_rotation = start_rotation + (start_rotation + lobbed_bomb_trail_spin_rate * (f32)state->life * (f32)(spin >> 8) * 0.00390625f);
    s->rotation = lerp(start_rotation, end_rotation, progress_ease_in(s->age, state->life, 0.0f));
    s->size = state->size * size_scale;
    s->rgba = (s->rgba & 0xFFFFFF) | ((s32)(lobbed_bomb_trail_alpha * size_scale) << 24);
}
/* localdecomp:end func_L32_003B43F8 */
