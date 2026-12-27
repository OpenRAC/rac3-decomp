#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* declared by functions of L30_003468C8.c, which this file was cut from */
extern f32 vidcomic_fireball_radius;

/* localdecomp:start func_L30_00346FB8 */
#include "vu0.h"
__asm__(".extern D_L30_001DCFF0, 4");
__asm__(".extern D_L30_001DCF40, 4");
typedef struct {
    u8 pad0[0x80];
    vu0_v4 acceleration;
    vu0_v4 velocity;
} VidcomicFireballMoveVars;

extern s32 vidcomic_fireball_frozen;
extern struct Moby *vidcomic_coll_hit_moby __attribute__((section(".data")));
extern struct Hero hero;
extern s32 coll_sphere_push(void *, s32, u8 *, f32);

/* Moves the fireball by its velocity and acceleration (unless `vidcomic_fireball_frozen` is set) and tests a
   sphere against the world. Returns 1 on impact, ignoring a moby of class 0x15AD; otherwise
   snaps its y to the hero's so it stays in the play plane and returns 0. */
s32 vidcomic_fireball_move(struct Moby *moby) {
    VidcomicFireballMoveVars *pvars = moby->pvar;
    struct Moby *hit_moby;

    if (vidcomic_fireball_frozen == 0) {
        vec_add_ba(&pvars->velocity, &pvars->velocity, &pvars->acceleration);
        vec_add_ba(&moby->position, &moby->position, &pvars->velocity);
    }
    if (coll_sphere_push(&moby->position, 0x10, (u8 *)hero.body_moby, vidcomic_fireball_radius) != 0
        && ((hit_moby = vidcomic_coll_hit_moby) == 0 || hit_moby->oclass != 0x15AD)) {
        return 1;
    }
    moby->position.y = hero.pos.y;
    return 0;
}
/* localdecomp:end func_L30_00346FB8 */

/* localdecomp:start func_L30_00347060 */
#include "vu0.h"
__asm__(".extern D_L30_001DCF80, 4");
__asm__(".extern D_L30_001DCF84, 4");
__asm__(".extern D_L30_001DCF90, 4");
__asm__(".extern D_L30_001DCF94, 4");
__asm__(".extern D_L30_001DCF98, 4");
__asm__(".extern D_L30_001DCF9C, 4");
__asm__(".extern D_L30_001DCFA0, 4");
__asm__(".extern D_L30_001DCFAC, 4");
__asm__(".extern D_L30_001DCFB0, 4");
__asm__(".extern D_L30_001DCFF4, 4");
__asm__(".extern D_L30_001DCFF8, 4");
extern s32 vidcomic_fireball_burst_color_to;
extern s32 vidcomic_fireball_burst_color_from;
extern f32 vidcomic_fireball_burst_scatter_radius;
extern f32 vidcomic_fireball_burst_end_size_max;
extern f32 vidcomic_fireball_burst_end_size_min;
extern f32 vidcomic_fireball_burst_size_max;
extern f32 vidcomic_fireball_burst_size_min;
extern f32 vidcomic_fireball_burst_speed_max;
extern f32 vidcomic_fireball_burst_speed_min;
extern f32 vidcomic_fireball_burst_squash;
extern f32 vidcomic_fireball_burst_spin_rate;
typedef struct {
    u8 unk_00[4];
    s32 color;
    u8 rotation;
    u8 unk_09;
    s16 frames_left;
    f32 size;
    vu0_v4 pos;
} VidcomicFireballBurstParticle;
typedef struct {
    u8 unk_00[0xA0];
    f32 angle;
} VidcomicFireballHeadingVars;
typedef struct {
    u8 unk_00[0x10];
    vu0_v4 pos;
    u8 unk_20[0x68 - 0x20];
    VidcomicFireballHeadingVars *pvars;
} VidcomicFireballBurstOwner;
typedef struct {
    VidcomicFireballBurstOwner *owner;
    s32 unk_04;
    s16 life;
    u16 flags;
    u16 unk_0C;
    u16 unk_0E;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
} VidcomicFireballBurstInfo;
extern void vec_jitter_disc_xz(void *, f32);
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_split_along(void *, void *, void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 cycle_phase_curve(s32, s32, s32, f32, f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
/* Update for the fireball's explosion particles: on the first frame it starts at the fireball
   with a random velocity, stretched along and squeezed across the fireball's heading; after that
   it drifts while its color, size and rotation change with age. */
void vidcomic_fireball_blast_particle_update(VidcomicFireballBurstParticle *particle, VidcomicFireballBurstInfo *params) {
    VidcomicFireballBurstOwner *owner;
    VidcomicFireballHeadingVars *pvars;
    vu0_v4 heading;
    vu0_v4 velocity;
    vu0_v4 along;
    vu0_v4 across;
    f32 ang;
    f32 speed;
    f32 age_fraction;

    if (params == 0) return;
    {
    s32 f4;
    owner = params->owner;
    pvars = owner->pvars;
    f4 = params->unk_04;
    if (params->flags & 1) {
        if (owner == 0 || pvars == 0 || f4 == 0) return;
        *(vu0_q *)&particle->pos = *(vu0_q *)&owner->pos;
        vec_jitter_disc_xz(&particle->pos, vidcomic_fireball_burst_scatter_radius);
        ang = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        speed = rand_range(vidcomic_fireball_burst_speed_min, vidcomic_fireball_burst_speed_max);
        heading.x = fast_cos(pvars->angle);
        heading.z = fast_sin(pvars->angle);
        heading.y = 0.0f;
        velocity.x = fast_cos(ang) * speed;
        velocity.z = fast_sin(ang) * speed;
        velocity.y = 0.0f;
        vec_split_along(&velocity, &heading, &along, &across);
        vec_scale(&along, &along, 1.0f - vidcomic_fireball_burst_squash);
        vec_scale(&across, &across, vidcomic_fireball_burst_squash + 1.0f);
        vec_add_ab(&velocity, &along, &across);
        params->unk_10 = velocity.x;
        params->unk_14 = velocity.z;
        params->unk_18 = rand_range(vidcomic_fireball_burst_size_min, vidcomic_fireball_burst_size_max);
        params->unk_1C = rand_range(vidcomic_fireball_burst_end_size_min, vidcomic_fireball_burst_end_size_max);
    }
    }
    age_fraction = cycle_phase_curve(1, 0, 0, (f32)particle->frames_left, (f32)params->life, 1.0f);
    particle->pos.x += params->unk_10;
    particle->pos.z += params->unk_14;
    particle->color = colour_lerp(vidcomic_fireball_burst_color_from, vidcomic_fireball_burst_color_to, age_fraction);
    particle->size = lerp(params->unk_18, params->unk_1C, age_fraction);
    particle->rotation = (s32)lerp((f32)(params->unk_0E & 0xFF), (f32)(params->unk_0E & 0xFF) + vidcomic_fireball_burst_spin_rate * (f32)params->life * (f32)(params->unk_0E >> 8) * 0.00390625f, age_fraction) % 256;
}
/* localdecomp:end func_L30_00347060 */

/* localdecomp:start func_L30_003472E8 */
__asm__(".extern D_L30_001DCFC4, 4");
__asm__(".extern D_L30_001DCFC8, 4");
__asm__(".extern D_L30_001DCFD4, 4");
extern s32 vidcomic_fireball_trail_rand_color_a;
extern s32 vidcomic_fireball_trail_rand_color_b;
extern s32 vidcomic_fireball_trail_life;
extern s32 timer_tick(void *);
extern s32 rand_color_between(s32, s32);

typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 c;
} VidcomicFireballTrailTimer;

/* Counts down the fireball's 16 trail timers and restarts each expired one with a new random
   color. */
void vidcomic_fireball_trail_tick(struct Moby *moby) {
    VidcomicFireballTrailTimer *trail = moby->pvar;
    s32 i;

    for (i = 0; i < 16; i++) {
        if (timer_tick(trail) != 0) {
            trail->a = vidcomic_fireball_trail_life - 1;
            trail->c = rand_color_between(vidcomic_fireball_trail_rand_color_a, vidcomic_fireball_trail_rand_color_b);
        }
        trail++;
    }
}
/* localdecomp:end func_L30_003472E8 */
