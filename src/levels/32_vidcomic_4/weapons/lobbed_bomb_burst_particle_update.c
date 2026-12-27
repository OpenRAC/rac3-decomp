#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "vu0.h"


/* declared by functions of L32_003B41E8.c, which this file was cut from */
extern void lobbed_bomb_burst_particle_update(u8 *, u8 *);

/* localdecomp:start func_L32_003B4850 */
extern f32 lobbed_bomb_burst_scatter_radius;
__asm__(".extern D_L32_001DED9C, 4");
extern s32 lobbed_bomb_trail_color_flagged;
__asm__(".extern D_L32_001DED1C, 4");
extern s32 lobbed_bomb_trail_color_plain;
__asm__(".extern D_L32_001DED20, 4");
extern s32 lobbed_bomb_trail_color_base;
__asm__(".extern D_L32_001DED50, 4");
extern f32 lobbed_bomb_burst_speed_max;
__asm__(".extern D_L32_001DEDC0, 4");
extern f32 lobbed_bomb_burst_speed_min;
__asm__(".extern D_L32_001DEDC4, 4");
extern f32 lobbed_bomb_burst_squash;
__asm__(".extern D_L32_001DEDB4, 4");
extern f32 lobbed_bomb_burst_size_min;
__asm__(".extern D_L32_001DEDB0, 4");
extern f32 lobbed_bomb_burst_size_max;
__asm__(".extern D_L32_001DEDAC, 4");
extern f32 lobbed_bomb_burst_end_size_min;
__asm__(".extern D_L32_001DEDA8, 4");
extern f32 lobbed_bomb_burst_end_size_max;
__asm__(".extern D_L32_001DEDA4, 4");
extern f32 lobbed_bomb_burst_spin_rate;
__asm__(".extern D_L32_001DEDA0, 4");
extern void vec_jitter_disc_xz(vu0_v4 *, f32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 angle_wrap_front(f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_split_along(void *, void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern f32 lerp(f32, f32, f32);

typedef struct {
    u8 *moby;
    s32 tex;
    s16 life;
    u16 flags;
    s16 pad_c;
    u16 color;
    f32 vx;
    f32 vz;
    f32 size0;
    f32 size1;
} LobbedBombBurstInfo;

typedef struct {
    s32 pad_0;
    u32 rgba;
    u8 rotation;
    u8 pad_9;
    s16 age;
    f32 size;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} LobbedBombBurstParticle;

/* Particle update for the burst made when the projectile lands. On the first frame the particle
   starts near the moby with a random horizontal velocity, reshaped relative to the projectile's
   direction of travel; after that it drifts, grows, spins and fades out. */
void lobbed_bomb_burst_particle_update(u8 *particle, u8 *info) {
    LobbedBombBurstParticle *s = (LobbedBombBurstParticle *)particle;
    LobbedBombBurstInfo *state = (LobbedBombBurstInfo *)info;
    struct Moby *moby;
    struct LobbedBombVars *pvars;
    s32 texture_info;
    s32 end_color;
    f32 angle;
    f32 speed;
    f32 t;
    f32 alpha;
    u16 spin;
    vu0_v4 heading;
    vu0_v4 velocity;
    vu0_v4 along;
    vu0_v4 across;

    if (state == 0)
        return;
    moby = state->moby;
    pvars = moby->pvar;
    texture_info = state->tex;
    if (state->flags & 1) {
        if (moby == 0 || pvars == 0 || texture_info == 0)
            return;
        *(vu0_q *)&s->x = *(vu0_q *)&moby->position;
        vec_jitter_disc_xz((vu0_v4 *)&s->x, lobbed_bomb_burst_scatter_radius);
        end_color = pvars->unk_40 ? lobbed_bomb_trail_color_flagged : lobbed_bomb_trail_color_plain;
        s->rgba = colour_lerp(lobbed_bomb_trail_color_base, end_color, rand_range(0.0f, 1.0f));
        angle = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        speed = rand_range(lobbed_bomb_burst_speed_min, lobbed_bomb_burst_speed_max);
        vec_set_length(&heading, &pvars->unk_20, 1.0f);
        velocity.x = fast_cos(angle) * speed;
        velocity.z = fast_sin(angle) * speed;
        velocity.y = 0.0f;
        vec_split_along(&velocity, &heading, &along, &across);
        vec_scale(&along, &along, 1.0f - lobbed_bomb_burst_squash);
        vec_scale(&across, &across, lobbed_bomb_burst_squash + 1.0f);
        vec_add_ab(&velocity, &along, &across);
        state->vx = velocity.x;
        state->vz = velocity.z;
        state->size0 = rand_range(lobbed_bomb_burst_size_min, lobbed_bomb_burst_size_max);
        state->size1 = rand_range(lobbed_bomb_burst_end_size_min, lobbed_bomb_burst_end_size_max);
    }
    t = cycle_phase_curve(1, 0, 0, (f32)s->age, (f32)state->life, 1.0f);
    alpha = (1.0f - t) * 128.0f;
    s->x += state->vx;
    s->z += state->vz;
    s->rgba = (s->rgba & 0xFFFFFF) | ((s32)alpha << 24);
    s->size = lerp(state->size0, state->size1, t);
    spin = state->color;
    s->rotation = lerp((f32)(spin & 0xFF), (f32)(spin & 0xFF) + lobbed_bomb_burst_spin_rate * (f32)state->life * (f32)(spin >> 8) * 0.00390625f, t);
}
/* localdecomp:end func_L32_003B4850 */
