#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "pvars/vidcomic_2.h"
#include "structs/moby.h"
#include "structs/vidcomic_2_records.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* declared by functions of L33_0034D190.c, which this file was cut from */
void vidcomic_spitter_streak_particle_update(struct VidcomicSpitterStreakRecord *, struct VidcomicSpitterStreakRecord2 *);
extern struct VidcomicSpitterStreakEmitter vidcomic_spitter_streak_emitter __attribute__((section(".sdata")));


/* localdecomp:start func_L33_0034F530 */
#include "vu0.h"
extern f32 rand_range(f32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern f32 vec_distance(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vidcomic_spitter_spray_extra_distance;
extern f32 D_L33_001DD754_0034F530;
extern f32 D_L33_001DD750_0034F530;
extern f32 D_L33_001DD75C_0034F530;
extern f32 D_L33_001DD758_0034F530;
extern f32 D_L33_001DD748_0034F530;
extern f32 D_L33_001DD730_0034F530;
extern f32 D_L33_001DD734_0034F530;
extern f32 D_L33_001DD728_0034F530;
extern f32 D_L33_001DD724_0034F530;
extern const s32 D_L33_001DD710_0034F530;
extern const s32 D_L33_001DD714_0034F530;
extern const s32 D_L33_001DD718_0034F530;
extern const s32 D_L33_001DD71C_0034F530;
extern u8 vidcomic_spitter_coll_result[];


__asm__(".extern D_L33_001DD598, 4");
__asm__(".extern D_L33_001DD754_0034F530, 4");
__asm__(".extern D_L33_001DD750_0034F530, 4");
__asm__(".extern D_L33_001DD75C_0034F530, 4");
__asm__(".extern D_L33_001DD758_0034F530, 4");
__asm__(".extern D_L33_001DD748_0034F530, 4");
__asm__(".extern D_L33_001DD730_0034F530, 4");
__asm__(".extern D_L33_001DD734_0034F530, 4");
__asm__(".extern D_L33_001DD728_0034F530, 4");
__asm__(".extern D_L33_001DD724_0034F530, 4");
__asm__(".extern D_L33_001DD710_0034F530, 4");
__asm__(".extern D_L33_001DD714_0034F530, 4");
__asm__(".extern D_L33_001DD718_0034F530, 4");
__asm__(".extern D_L33_001DD71C_0034F530, 4");

/* Particle update for a streak shot from the owner's joint 1: the head flies at a fixed angle
   until it hits something, then stays stuck to that moby and follows it, while the tail trails
   behind at a limited length. */
void vidcomic_spitter_streak_particle_update(struct VidcomicSpitterStreakRecord *particle, struct VidcomicSpitterStreakRecord2 *data) {
    struct Moby *owner;
    struct VidcomicSpitterVars *pvars;
    struct VidcomicSpitterStreakEmitter *emitter;
    s32 frames;
    f32 speed, tail_length, elapsed, dx, dz;
    f32 offset[4] __attribute__((aligned(16)));
    f32 target[4] __attribute__((aligned(16)));

    if (data == 0) {
        return;
    }
    owner = data->owner;
    pvars = owner->pvar;
    emitter = &vidcomic_spitter_streak_emitter;
    if ((owner == 0 && !(data->unk_09 & 2)) || emitter == 0) {
        return;
    }
    speed = lerp(D_L33_001DD754_0034F530, D_L33_001DD750_0034F530, (f32)data->unk_0A * 0.0000152587890625f);
    if (data->unk_09 & 1) {
        f32 ang, ang2;
        frames = (s32)(vidcomic_spitter_spray_extra_distance / speed);
        data->unk_08 = (frames / 4) + 1;
        particle->unk_0A = data->unk_08 * 4;
        data->unk_0C = angle_wrap_front(rand_range(-pvars->unk_B4, pvars->unk_B4));
        ang = angle_wrap_front(rand_range(0.0f, 6.2831855f));
        moby_point_position(owner, 1, &particle->unk_10);
        if (particle->unk_10.x < owner->position.x) {
            data->unk_0C = angle_add(data->unk_0C, 3.1415927f);
        }
        particle->unk_20 = particle->unk_10;
        target[0] = fast_cos(ang) * D_L33_001DD748_0034F530;
        target[2] = fast_sin(ang) * D_L33_001DD748_0034F530;
        target[1] = 0.0f;
        vec_add_ab(&particle->unk_10, &particle->unk_10, target);
        particle->unk_10.w = rand_range(D_L33_001DD75C_0034F530, D_L33_001DD758_0034F530);
    }
    elapsed = 1.0f - (f32)particle->unk_0A * 0.25f / (f32)data->unk_08;
    tail_length = lerp(D_L33_001DD730_0034F530, D_L33_001DD734_0034F530, elapsed);
    if (!(data->unk_09 & 2)) {
        offset[0] = fast_cos(data->unk_0C) * speed;
        offset[2] = fast_sin(data->unk_0C) * speed;
        offset[1] = 0.0f;
        vec_add_ab(target, &particle->unk_10, offset);
        if (coll_line(&particle->unk_10, target, 1, owner, 0) != 0) {
            data->unk_09 |= 2;
            owner = data->owner = ((struct VidcomicSpitterCollResult *)vidcomic_spitter_coll_result)->hit_moby;
            if (owner != 0) {
                data->unk_0C = owner->position.x;
                data->unk_0A = (u32)(owner->position.z * 32.0f);
            }
        } else {
            particle->unk_10.x = target[0];
            particle->unk_10.z = target[2];
        }
    } else if (owner != 0) {
        dx = owner->position.x - data->unk_0C;
        dz = owner->position.z - (f32)data->unk_0A * 0.03125f;
        particle->unk_10.x += dx;
        particle->unk_20.x += dx;
        particle->unk_10.z += dz;
        particle->unk_20.z += dz;
        data->unk_0C = owner->position.x;
        data->unk_0A = (u32)(owner->position.z * 32.0f);
    }
    if (tail_length < vec_distance(&particle->unk_10, &particle->unk_20)) {
        vec_sub_ba(offset, &particle->unk_20, &particle->unk_10);
        vec_set_length(offset, offset, tail_length);
        vec_add_ab(&particle->unk_20, &particle->unk_10, offset);
    }
    particle->unk_20.w = lerp(D_L33_001DD724_0034F530, D_L33_001DD728_0034F530, elapsed);
    particle->color = colour_lerp(D_L33_001DD710_0034F530, D_L33_001DD714_0034F530, elapsed);
    particle->color2 = colour_lerp(D_L33_001DD718_0034F530, D_L33_001DD71C_0034F530, elapsed);
}
/* localdecomp:end func_L33_0034F530 */
