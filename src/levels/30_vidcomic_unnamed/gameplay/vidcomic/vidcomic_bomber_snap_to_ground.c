#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/moby.h"
#include "structs/vidcomic_unnamed_records.h"
#include "structs/vector.h"
#include "vu0.h"


/* declared by functions of L30_00341D88.c, which this file was cut from */
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 vidcomic_bomber_snap_to_ground(struct Moby *);
extern void vidcomic_bomber_burst(struct Moby *);

/* localdecomp:start func_L30_00342980 */
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern f32 vidcomic_bomber_ground_probe_margin;
__asm__(".extern D_L30_001DCE2C, 4");
extern u8 vidcomic_coll_hit_height[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} VidcomicBomberSnapToGroundProbe;


/* Probes for the ground with the moby's collision sphere. When the contact is no higher than the
   probe's center, snaps the moby's z to it and returns 1; otherwise returns 0. */
s32 vidcomic_bomber_snap_to_ground(struct Moby *moby) {
    vu0_q probe = *(vu0_q *)&moby->position;
    struct VidcomicBomberVars *pvars = moby->pvar;
    ((VidcomicBomberSnapToGroundProbe *)(&probe))->unk_08 += *(f32 *)&pvars->unk_74;
    if (coll_sphere_push(&probe, 2, moby, pvars->unk_70 + vidcomic_bomber_ground_probe_margin) != 0) {
        if (*(f32 *)vidcomic_coll_hit_height <= ((VidcomicBomberSnapToGroundProbe *)(&probe))->unk_08) {
            moby->position.z = *(f32 *)vidcomic_coll_hit_height;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L30_00342980 */

/* localdecomp:start func_L30_00342A08 */
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern f32 fast_sin(f32);
extern f32 fast_cos(f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void particle_spawn_glare(void *, void *, s32, f32);
__asm__(".extern D_L30_001DCE44, 4");
extern f32 vidcomic_bomber_burst_smoke_speed;

typedef struct {
    /* 0x00 */ u8 pad_00[0xA];
    /* 0x0A */ s16 unk_0A;
} VidcomicBomberSnapToGroundParticle;


/* The bomber's landing burst: spawns a ring of 48 smoke particles flying out from the moby in
   the x-y plane and, for about one in nine of them, a glare streak thrown upwards from nearby. */
void vidcomic_bomber_burst(struct Moby *moby) {
    Vec4f ring_velocity __attribute__((aligned(16)));
    Vec4f glare_velocity __attribute__((aligned(16)));
    Vec4f glare_position __attribute__((aligned(16)));
    s32 i;
    s32 texture;
    u8 *particle;
    f32 angle;

    *(vu0_q *)&ring_velocity = 0;
    *(vu0_q *)&glare_velocity = 0;
    ring_velocity.w = 1.0f;
    glare_velocity.w = 1.0f;
    for (i = 0; i < 48; i++) {
        angle = (f32)i / 48.0f * 6.2831855f;
        ring_velocity.x = vidcomic_bomber_burst_smoke_speed * 0.020000001f * fast_sin(angle);
        ring_velocity.y = vidcomic_bomber_burst_smoke_speed * 0.020000001f * fast_cos(angle);
        texture = rand_int(0, 2) - 1;
        particle = particle_spawn_smoke(&moby->position, 0.1f, 1.0f, 1.0f, rand_range(0.25f, 1.0f) * 210000.0f, texture, &ring_velocity, 0x207F7F7F, 0);
        if (particle != 0) {
            struct VidcomicBomberBurstParticleData *particle_data = particle + 0x20;
            ((VidcomicBomberSnapToGroundParticle *)particle)->unk_0A = 50;
            particle_data->unk_04 = 2;
            particle_data->unk_0A = 0x20;
            particle_data->unk_0B = particle[0xA];
        }
        if (rand_below(9) != 0) {
            continue;
        }
        *(vu0_q *)&glare_position = *(vu0_q *)&moby->position;
        glare_velocity.x = ring_velocity.x * rand_range(1.0f, 3.0f);
        glare_velocity.y = ring_velocity.y * rand_range(1.0f, 3.0f);
        glare_velocity.z = rand_range(1.0f, 4.0f) * 0.020000001f;
        glare_position.x += rand_range_signed(0.0f, 0.4f);
        glare_position.y += rand_range_signed(0.0f, 0.4f);
        particle_spawn_glare(&glare_position, &glare_velocity, (rand_int(20, 30) * 5 + 2) / 6, 0.0f);
    }
}
/* localdecomp:end func_L30_00342A08 */

/* localdecomp:start func_L30_00342C80 */
extern struct Moby *moby_spawn(s32, s32);

/*
 * Spawns a moby of class 0x1398 (probably the vid-comic bomber enemy) at pos with the given
 * velocity, with its class scale multiplied by scale and value stored in its pvars. Returns the
 * moby, or 0 when none is free.
 */
struct Moby *vidcomic_bomber_spawn(void *pos, void *velocity, f32 scale, f32 value) {
    struct Moby *moby = moby_spawn(0x1398, 0x80);
    struct VidcomicBomberL30Vars *pvars;

    if (moby == 0) {
        return 0;
    }
    *(vu0_q *)&moby->position = *(vu0_q *)pos;
    moby->update_dist = 0xFF;
    moby->draw_dist = 0x40;
    pvars = moby->pvar;
    moby->scale = scale * moby->pclass->scale;
    *(vu0_q *)&pvars->unk_60 = *(vu0_q *)velocity;
    pvars->unk_7C = value;
    pvars->unk_84 = 3;
    moby_set_state(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L30_00342C80 */
