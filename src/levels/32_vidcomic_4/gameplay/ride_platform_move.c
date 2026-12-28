#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/moby.h"
#include "structs/vidcomic_4_records.h"
#include "structs/sound.h"
#include "structs/cuboid.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
extern void ride_platform_init(struct Moby *);

/* localdecomp:start func_L32_003B5F58 */
extern f32 fast_sin(f32);
extern void sphere_move_collide(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern s32 ring_boss_frame_counter;
extern u8 zero_vector_phoenix_attack;
extern s32 ride_platform_bob_period;
__asm__(".extern D_L32_001DEE4C, 4");
extern f32 ride_platform_bob_height;
__asm__(".extern D_L32_001DEE48, 4");
extern f32 ride_platform_z_accel;
__asm__(".extern D_L32_001DEE0C, 4");
extern f32 ride_platform_pitch_height_range;
__asm__(".extern D_L32_001DEE54, 4");
extern f32 ride_platform_max_pitch;
__asm__(".extern D_L32_001DEE50, 4");
extern const f32 D_L32_001DEE58;
__asm__(".extern D_L32_001DEE58, 4");
extern const f32 D_L32_001DEE7C;
__asm__(".extern D_L32_001DEE7C, 4");
extern f32 D_L32_001DEE80;
__asm__(".extern D_L32_001DEE80, 4");

/* Moves the platform for one frame: accelerates its vertical velocity toward a bobbing target
   height, braking as it nears it, pitches the model by the height error and moves it with
   collision. */
void ride_platform_move(void *moby_ptr) {
    struct Moby *moby;
    struct RidePlatformL32Vars *pvars;
    f32 gravity;
    f32 target_z;
    f32 velocity_z;
    f32 sign;
    f32 z_error;
    f32 k;
    f32 t;
    f32 w;

    moby = moby_ptr;
    pvars = moby->pvar;
    if (moby->state != 5) {
        if (moby->position.x > pvars->unk_238) {
            gravity = D_L32_001DEE7C;
        } else {
            gravity = D_L32_001DEE80;
        }
    } else {
        gravity = 0.0f;
    }
    target_z = pvars->unk_250 + ride_platform_bob_height * fast_sin((f32)(ring_boss_frame_counter % ride_platform_bob_period) * 6.2831855f / (f32)ride_platform_bob_period);
    pvars->pos.z = target_z;
    velocity_z = pvars->velocity.z;
    if (velocity_z == 0.0f) {
        if (target_z < moby->position.z) {
            pvars->velocity.z = -ride_platform_z_accel;
        } else {
            pvars->velocity.z = ride_platform_z_accel;
        }
    } else {
        sign = 1.0f;
        if (velocity_z < 0.0f) {
            sign = -1.0f;
        }
        z_error = target_z - moby->position.z;
        if (velocity_z * z_error < 0.0f || __builtin_fabsf(z_error) < __builtin_fabsf(velocity_z * (velocity_z + ride_platform_z_accel) / (ride_platform_z_accel + ride_platform_z_accel))) {
#ifdef VERSION_KR
            pvars->velocity.z = velocity_z + sign * -ride_platform_z_accel;
#else
            pvars->velocity.z = velocity_z + -sign * ride_platform_z_accel;
#endif
        } else {
            pvars->velocity.z = velocity_z + sign * ride_platform_z_accel;
        }
    }
    t = (moby->position.z - pvars->pos.z) / ride_platform_pitch_height_range;
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < -1.0f) {
        t = -1.0f;
    }
    w = D_L32_001DEE58;
    moby->rotation.y = -t * ride_platform_max_pitch;
    sphere_move_collide(moby, &moby->position, &pvars->velocity, &zero_vector_phoenix_attack, 0.5f, 0.0f, 1.0f, gravity, w, 0.0f, 1, 0, 0, 0);
}
/* localdecomp:end func_L32_003B5F58 */

/* localdecomp:start func_L32_003B6170 */
extern f32 lerp(f32, f32, f32);
extern void particle_emitter_update(void *, void *);
extern void particle_l03_emitter_update(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern u8 sound_slots_base[];
typedef struct {
    s32 unk_00;
    f32 unk_04;
} RidePlatformEmitter;
extern RidePlatformEmitter ride_platform_damage_emitter;
extern s32 ride_platform_streak_emitter;
extern s32 ride_platform_smoke_emitter;
extern f32 ride_platform_damage_rate_min;
__asm__(".extern D_L32_001DEEB8, 4");
extern f32 ride_platform_damage_rate_max;
__asm__(".extern D_L32_001DEEBC, 4");

/* Keeps the platform's particle emitters and looping sounds going according to how far in x it
   has travelled: one set past the first damage mark, another inside certain x ranges, and the
   default otherwise. */
void ride_platform_effects_update(void *moby_ptr) {
    struct Moby *moby;
    struct RidePlatformVars *pvars;
    f32 t;
    s32 slot;
    s32 held_slot;
    struct SoundSlot *sound_slot;

    moby = moby_ptr;
    pvars = moby->pvar;
    if (moby->position.x > pvars->unk_238) {
        t = (moby->position.x - pvars->unk_238) / (pvars->unk_22C - pvars->unk_238);
        if (t > 1.0f) {
            t = 1.0f;
        }
        ride_platform_damage_emitter.unk_04 = lerp(ride_platform_damage_rate_min, ride_platform_damage_rate_max, t);
        particle_emitter_update(&ride_platform_damage_emitter, moby);
        held_slot = pvars->held_slot;
        if (held_slot == -1 || (sound_slot = (held_slot << 7) + sound_slots_base, sound_slot->owner != moby) || sound_slot->state == 0) {
            pvars->held_slot = moby_play_sound(2, 4, moby);
        }
    } else {
        slot = pvars->held_slot;
        if (slot != -1) {
            sound_slot = (slot << 7) + sound_slots_base;
            if (sound_slot->owner == moby && sound_slot->state != 0) {
                sound_stop(slot);
            }
        }
        pvars->held_slot = -1;
    }
    if (moby->position.x > pvars->unk_22C
        || (moby->position.x > pvars->unk_D0 && moby->position.x < pvars->unk_D4)
        || (moby->position.x > pvars->unk_D8 && moby->position.x < pvars->unk_DC)) {
        particle_emitter_update(&ride_platform_smoke_emitter, moby);
        if (pvars->unk_260 != 0) {
            slot = pvars->unk_258;
            if (slot != -1) {
                sound_slot = (slot << 7) + sound_slots_base;
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(slot);
                }
            }
            pvars->unk_258 = -1;
            pvars->unk_258 = moby_play_sound(3, 4, moby);
        }
        pvars->unk_260 = 0;
    } else {
        particle_l03_emitter_update(&ride_platform_streak_emitter, moby);
        if (pvars->unk_260 == 0) {
            slot = pvars->unk_258;
            if (slot != -1) {
                sound_slot = (slot << 7) + sound_slots_base;
                if (sound_slot->owner == moby && sound_slot->state != 0) {
                    sound_stop(slot);
                }
            }
            pvars->unk_258 = -1;
            if (moby->position.x < pvars->unk_D8) {
                pvars->unk_258 = moby_play_sound(0, 4, moby);
            } else {
                pvars->unk_258 = moby_play_sound(6, 4, moby);
            }
        }
        pvars->unk_260 = 1;
    }
}
/* localdecomp:end func_L32_003B6170 */

/* localdecomp:start func_L32_003B6408 */
extern u8 *cuboid_table;
extern s32 ride_platform_emitters_ready;
extern s32 ride_platform_damage_emitter_blend;
extern s32 ride_platform_damage_max_life;
extern s32 ride_platform_damage_min_life;
extern s32 ride_platform_damage_textures;
extern s32 ride_platform_streak_emitter_blend;
extern s32 ride_platform_streak_life;
extern f32 ride_platform_streak_rate;
extern s32 ride_platform_streak_texture;
extern s32 ride_platform_smoke_emitter_blend;
extern s32 ride_platform_smoke_max_life;
extern s32 ride_platform_smoke_min_life;
extern f32 ride_platform_smoke_rate;
extern s32 ride_platform_smoke_texture;
#include "vu0.h"
__asm__(".extern D_L32_001DEE8C, 4");
__asm__(".extern D_L32_001DEEA0, 4");
__asm__(".extern D_L32_001DEEA4, 4");
__asm__(".extern D_L32_001DEEA8, 4");
__asm__(".extern D_L32_001DEEB8, 4");
__asm__(".extern D_L32_001DEEC8, 4");
__asm__(".extern D_L32_001DEEF8, 4");
__asm__(".extern D_L32_001DEF08, 4");
__asm__(".extern D_L32_001DEF0C, 4");
__asm__(".extern D_L32_001DEF10, 4");
__asm__(".extern D_L32_001DEF34, 4");
__asm__(".extern D_L32_001DEF3C, 4");
__asm__(".extern D_L32_001DEF40, 4");
__asm__(".extern D_L32_001DEF54, 4");
__asm__(".extern D_L32_001DEF5C, 4");
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void ride_platform_damage_particle_update(void *, void *);
extern void ride_platform_streak_update(void *, void *);
extern void ride_platform_smoke_particle_update(void *, void *);


typedef struct {
    u8 pad0[0x70];
    s32 idx16[16];
    f32 val16[16];
    u8 padF0[0x40];
    vu0_q pos;
    vu0_q vel;
    s32 unk_150[48];
    s32 unk_210[2];
    s32 idx3[3];
    f32 val3[3];
    u8 pad230[4];
    s32 idx;
    f32 val;
    s32 unk_23C;
    u8 pad240[0xC];
    s32 unk_24C;
    f32 unk_250;
    s32 unk_254;
    s32 unk_258;
    s32 unk_25C;
    s32 unk_260;
} RidePlatformVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ f32 unk_08;
} RidePlatformMovePos;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} RidePlatformMoveRidePlatformSmokeEmitter;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} RidePlatformMoveRidePlatformDamageEmitter;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} RidePlatformMoveRidePlatformStreakEmitter;


/* Initializes the platform: reads the x positions of its marker cuboids into pvars, clears
   velocity and the carried mobys, remembers the start position and sets up the three particle
   emitters the first time. */
void ride_platform_init(struct Moby *moby_ptr) {
    struct Moby *moby = moby_ptr;
    RidePlatformVars *pvars;
    s32 i;

    moby->update_dist = 0xFF;
    pvars = moby->pvar;
    for (i = 1; i >= 0; i--) {
        pvars->unk_210[i] = 0;
    }
    if (pvars->idx != -1) {
        pvars->val = ((Cuboid *)cuboid_table)[pvars->idx].position.x;
    } else {
        pvars->val = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        if (pvars->idx3[i] != -1) {
            pvars->val3[i] = ((Cuboid *)cuboid_table)[pvars->idx3[i]].position.x;
        } else {
            pvars->val3[i] = 0.0f;
        }
    }
    pvars->unk_23C = 0;
    pvars->unk_24C = 0;
    pvars->unk_254 = 0;
    pvars->unk_258 = -1;
    pvars->unk_25C = -1;
    pvars->unk_260 = 0;
    for (i = 0; i < 16; i++) {
        if (pvars->idx16[i] != -1) {
            pvars->val16[i] = ((Cuboid *)cuboid_table)[pvars->idx16[i]].position.x;
        } else {
            pvars->val16[i] = -1.0f;
        }
    }
    pvars->pos = *(vu0_q *)&moby->position;
    qzero(&pvars->vel);
    pvars->unk_250 = ((RidePlatformMovePos *)(&pvars->pos))->unk_08;
    for (i = 47; i >= 0; i--) {
        pvars->unk_150[i] = 0;
    }
    if (ride_platform_emitters_ready == 0) {
        ride_platform_emitters_ready = 1;
        particle_emitter_init((u8 *)&ride_platform_damage_emitter, ride_platform_damage_max_life, ride_platform_damage_min_life, ride_platform_damage_rate_min, ride_platform_damage_textures, ride_platform_damage_particle_update);
        ((RidePlatformMoveRidePlatformDamageEmitter *)(&ride_platform_damage_emitter))->unk_10 = ride_platform_damage_emitter_blend;
        particle_emitter_init((u8 *)&ride_platform_smoke_emitter, ride_platform_smoke_max_life, ride_platform_smoke_min_life, ride_platform_smoke_rate, ride_platform_smoke_texture, ride_platform_smoke_particle_update);
        ((RidePlatformMoveRidePlatformSmokeEmitter *)(&ride_platform_smoke_emitter))->unk_10 = ride_platform_smoke_emitter_blend;
        particle_emitter_init((u8 *)&ride_platform_streak_emitter, ride_platform_streak_life, ride_platform_streak_life, ride_platform_streak_rate, ride_platform_streak_texture, ride_platform_streak_update);
        ((RidePlatformMoveRidePlatformStreakEmitter *)(&ride_platform_streak_emitter))->unk_10 = ride_platform_streak_emitter_blend;
    }
}
/* localdecomp:end func_L32_003B6408 */
