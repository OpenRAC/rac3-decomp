#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "vu0.h"

/* localdecomp:start func_L32_003A16C8 */
typedef struct {
    /* 0x000 */ u8 pad[0x200];
    /* 0x200 */ u8 *orbiters[6];
} RingArcOwnerPvars;
typedef struct {
    u8 pad0[3];
    u8 alpha;
    u32 col0;
    u8 pad8[2];
    s16 len;
    u32 col1;
    vu0_v4 p0;
    vu0_v4 p1;
} RingArcParticle;
void *memcpy(void *, const void *, unsigned int);
extern u8 ring_arc_emitter[] __attribute__((section(".sdata")));
extern f32 ring_arc_width_from;
extern f32 ring_arc_width_to;
extern s32 ring_arc_life_from;
extern s32 ring_arc_life_to;
extern s32 ring_arc_tail_lag_power;
extern f32 ring_arc_bow_height;
extern f32 ring_arc_outward_offset_max;
extern s32 ring_arc_start_color;
extern s32 ring_arc_end_color;
__asm__(".extern D_L32_001DE790, 4");
__asm__(".extern D_L32_001DE78C, 4");
__asm__(".extern D_L32_001DE798, 4");
__asm__(".extern D_L32_001DE794, 4");
__asm__(".extern D_L32_001DE7A8, 4");
__asm__(".extern D_L32_001DE77C, 4");
__asm__(".extern D_L32_001DE7A4, 4");
__asm__(".extern D_L32_001DE7A0, 4");
__asm__(".extern D_L32_001DE79C, 4");
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 lerp(f32, f32, f32);
extern s32 lerp_int(f32, s32, s32);
extern void vec_scale(void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(f32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} RingArcOwnerPvarsOrbiters;


/* Particle update for an arc between two of the ring boss's orbiters. On its first frame it
   chooses the pair; every frame it places the segment's two ends along the line between them,
   bowed away from the boss, and fades its colors. */
void vidcomic4_ring_boss_arc_particle_update(RingArcParticle *particle, struct Vidcomic4RingBossParams *params) {
    vu0_v4 along, outward, point;
    struct Moby *owner;
    RingArcOwnerPvars *owner_pvars;
    u8 *settings;
    u8 *first_pvars;
    u8 *second_pvars;
    s32 first, wrapped, second, i;
    u16 bits;
    f32 random_bow, random_scale, half, fraction, tail_fraction;

    if (params == 0) return;
    owner = params->owner;
    settings = ring_arc_emitter;
    owner_pvars = owner->pvar;
    if (owner == 0) return;
    if (owner_pvars == 0) return;
    if (settings == 0) return;
    first = rand_int(0, 5);
    if (rand_range(0.0f, 1.0f) < 0.33f) {
        second = first + 3;
    } else if (rand_range(0.0f, 1.0f) < 0.5f) {
        second = first + 1;
    } else {
        second = first + 5;
    }
    wrapped = second % 6;
    second = (s16)wrapped;
    if (params->unk_09 & 1) {
        random_bow = rand_range(0.0f, 1.0f);
        random_scale = rand_range(0.0f, 1.0f);
        params->bits = first + (second << 3) + ((s32)(random_scale * 31.0f) << 6) + ((s32)(random_bow * 31.0f) << 11);
        if (owner_pvars->orbiters[first] == 0) goto fail;
        if (owner_pvars->orbiters[second] == 0) {
            particle->len = 0;
            return;
        }
        *(vu0_q *)&particle->p0 = ((RingArcOwnerPvarsOrbiters *)owner_pvars->orbiters[first])->unk_10;
        half = (random_bow + 1.0f) * 0.5f;
        *(vu0_q *)&particle->p1 = ((RingArcOwnerPvarsOrbiters *)owner_pvars->orbiters[first])->unk_10;
        particle->p0.w = lerp(ring_arc_width_from, ring_arc_width_to, half);
        particle->p1.w = 1.0f;
        params->unk_08 = lerp_int(half, ring_arc_life_from, ring_arc_life_to) / 4;
        particle->len = params->unk_08 << 2;
        particle->alpha = settings[0x10];
    }
    if (owner_pvars->orbiters[first] == 0 || owner_pvars->orbiters[wrapped] == 0) {
fail:
        particle->len = 0;
        return;
    }
    fraction = 1.0f - (f32)particle->len * 0.25f / (f32)params->unk_08;
    tail_fraction = 1.0f;
    bits = params->bits;
    for (i = 0; i < ring_arc_tail_lag_power; i++) {
        tail_fraction *= fraction;
    }
    first = bits & 7;
    if (owner_pvars->orbiters[first] == 0) return;
    first_pvars = ((struct Vidcomic4RingBossArcParticleOrbiters *)owner_pvars->orbiters[first])->unk_68;
    if (first_pvars == 0) return;
    if (owner_pvars->orbiters[(bits & 0x38) >> 3] == 0) return;
    second_pvars = ((struct Vidcomic4RingBossArcParticleOrbiters *)owner_pvars->orbiters[(bits & 0x38) >> 3])->unk_68;
    if (second_pvars == 0) return;
    random_bow = (f32)(bits >> 11) / 31.0f;
    random_scale = (f32)((bits & 0x7C0) >> 6) / 31.0f;

    vec_sub_ba(&along, second_pvars + 0x30, first_pvars + 0x30);
    vec_scale(&along, &along, fraction);
    vec_add_ab(&point, &along, first_pvars + 0x30);
    vec_sub_ab(&outward, &point, &owner->position);
    vec_set_length(&outward, &outward, ring_arc_bow_height * random_scale * ((0.5f - fabs_asm(fraction - 0.5f)) + (0.5f - fabs_asm(fraction - 0.5f))) + random_bow * ring_arc_outward_offset_max);
    vec_add_ba(&point, &point, &outward);
    memcpy(&particle->p0, &point, 12);

    vec_sub_ba(&along, second_pvars + 0x30, first_pvars + 0x30);
    vec_scale(&along, &along, tail_fraction);
    vec_add_ab(&point, &along, first_pvars + 0x30);
    vec_sub_ab(&outward, &point, &owner->position);
    vec_set_length(&outward, &outward, ring_arc_bow_height * random_scale * ((0.5f - fabs_asm(tail_fraction - 0.5f)) + (0.5f - fabs_asm(tail_fraction - 0.5f))) + random_bow * ring_arc_outward_offset_max);
    vec_add_ab(&point, &point, &outward);
    memcpy(&particle->p1, &point, 12);

    particle->col0 = (colour_lerp(fraction, ring_arc_start_color, ring_arc_end_color) & 0xFFFFFF) + ((s32)(fraction * 64.0f + 63.0f) << 24);
    colour_lerp(tail_fraction, ring_arc_start_color, ring_arc_end_color);
    particle->col1 = (particle->col0 & 0xFFFFFF) + ((s32)(tail_fraction * 64.0f + 63.0f) << 24);
}
/* localdecomp:end func_L32_003A16C8 */
