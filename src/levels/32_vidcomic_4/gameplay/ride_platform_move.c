#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_32.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

/* declared by functions of L32_003B5828.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern void ride_platform_init(void *);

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
    u8 *moby;
    u8 *pvars;
    f32 gravity;
    f32 target_z;
    f32 velocity_z;
    f32 sign;
    f32 z_error;
    f32 k;
    f32 t;
    f32 w;

    moby = moby_ptr;
    pvars = *(u8 **)(moby + 0x68);
    if (*(u8 *)(moby + 0x20) != 5) {
        if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x238)) {
            gravity = D_L32_001DEE7C;
        } else {
            gravity = D_L32_001DEE80;
        }
    } else {
        gravity = 0.0f;
    }
    target_z = *(f32 *)(pvars + 0x250) + ride_platform_bob_height * fast_sin((f32)(ring_boss_frame_counter % ride_platform_bob_period) * 6.2831855f / (f32)ride_platform_bob_period);
    *(f32 *)(pvars + 0x138) = target_z;
    velocity_z = *(f32 *)(pvars + 0x148);
    if (velocity_z == 0.0f) {
        if (target_z < *(f32 *)(moby + 0x18)) {
            *(f32 *)(pvars + 0x148) = -ride_platform_z_accel;
        } else {
            *(f32 *)(pvars + 0x148) = ride_platform_z_accel;
        }
    } else {
        sign = 1.0f;
        if (velocity_z < 0.0f) {
            sign = -1.0f;
        }
        z_error = target_z - *(f32 *)(moby + 0x18);
        if (velocity_z * z_error < 0.0f || __builtin_fabsf(z_error) < __builtin_fabsf(velocity_z * (velocity_z + ride_platform_z_accel) / (ride_platform_z_accel + ride_platform_z_accel))) {
            *(f32 *)(pvars + 0x148) = velocity_z + -sign * ride_platform_z_accel;
        } else {
            *(f32 *)(pvars + 0x148) = velocity_z + sign * ride_platform_z_accel;
        }
    }
    t = (*(f32 *)(moby + 0x18) - *(f32 *)(pvars + 0x138)) / ride_platform_pitch_height_range;
    if (t > 1.0f) {
        t = 1.0f;
    } else if (t < -1.0f) {
        t = -1.0f;
    }
    w = D_L32_001DEE58;
    *(f32 *)(moby + 0xF4) = -t * ride_platform_max_pitch;
    sphere_move_collide(moby, moby + 0x10, pvars + 0x140, &zero_vector_phoenix_attack, 0.5f, 0.0f, 1.0f, gravity, w, 0.0f, 1, 0, 0, 0);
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
    s32 x0;
    f32 x4;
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
    u8 *moby;
    u8 *pvars;
    f32 t;
    s32 slot;
    s32 held_slot;
    u8 *sound_slot;

    moby = moby_ptr;
    pvars = *(u8 **)(moby + 0x68);
    if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x238)) {
        t = (*(f32 *)(moby + 0x10) - *(f32 *)(pvars + 0x238)) / (*(f32 *)(pvars + 0x22C) - *(f32 *)(pvars + 0x238));
        if (t > 1.0f) {
            t = 1.0f;
        }
        ride_platform_damage_emitter.x4 = lerp(ride_platform_damage_rate_min, ride_platform_damage_rate_max, t);
        particle_emitter_update(&ride_platform_damage_emitter, moby);
        held_slot = *(s32 *)(pvars + 0x25C);
        if (held_slot == -1 || (sound_slot = (held_slot << 7) + sound_slots_base, *(void **)(sound_slot + 0xDC) != moby) || *(u8 *)(sound_slot + 0xD0) == 0) {
            *(s32 *)(pvars + 0x25C) = moby_play_sound(2, 4, moby);
        }
    } else {
        slot = *(s32 *)(pvars + 0x25C);
        if (slot != -1) {
            sound_slot = (slot << 7) + sound_slots_base;
            if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                sound_stop(slot);
            }
        }
        *(s32 *)(pvars + 0x25C) = -1;
    }
    if (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0x22C)
        || (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0xD0) && *(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0xD4))
        || (*(f32 *)(moby + 0x10) > *(f32 *)(pvars + 0xD8) && *(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0xDC))) {
        particle_emitter_update(&ride_platform_smoke_emitter, moby);
        if (*(s32 *)(pvars + 0x260) != 0) {
            slot = *(s32 *)(pvars + 0x258);
            if (slot != -1) {
                sound_slot = (slot << 7) + sound_slots_base;
                if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                    sound_stop(slot);
                }
            }
            *(s32 *)(pvars + 0x258) = -1;
            *(s32 *)(pvars + 0x258) = moby_play_sound(3, 4, moby);
        }
        *(s32 *)(pvars + 0x260) = 0;
    } else {
        particle_l03_emitter_update(&ride_platform_streak_emitter, moby);
        if (*(s32 *)(pvars + 0x260) == 0) {
            slot = *(s32 *)(pvars + 0x258);
            if (slot != -1) {
                sound_slot = (slot << 7) + sound_slots_base;
                if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                    sound_stop(slot);
                }
            }
            *(s32 *)(pvars + 0x258) = -1;
            if (*(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0xD8)) {
                *(s32 *)(pvars + 0x258) = moby_play_sound(0, 4, moby);
            } else {
                *(s32 *)(pvars + 0x258) = moby_play_sound(6, 4, moby);
            }
        }
        *(s32 *)(pvars + 0x260) = 1;
    }
}
/* localdecomp:end func_L32_003B6170 */

/* localdecomp:start func_L32_003B6408 */
extern u8 *cuboid_table;
extern s32 ride_platform_emitters_ready;
extern s32 ride_platform_damage_emitter_blend;
extern s32 ride_platform_damage_max_life;
extern s32 ride_platform_damage_min_life;
extern f32 ride_platform_damage_rate_min;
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
    u8 pad0[0x30];
    f32 f30;
    u8 pad34[0x4C];
} RidePlatformCuboid;

typedef struct {
    u8 pad0[0x70];
    s32 idx16[16];
    f32 val16[16];
    u8 padF0[0x40];
    u128_t pos;
    u128_t vel;
    s32 w150[48];
    s32 w210[2];
    s32 idx3[3];
    f32 val3[3];
    u8 pad230[4];
    s32 idx;
    f32 val;
    s32 w23C;
    u8 pad240[0xC];
    s32 w24C;
    f32 f250;
    s32 w254;
    s32 w258;
    s32 w25C;
    s32 w260;
} RidePlatformVars;

/* Initializes the platform: reads the x positions of its marker cuboids into pvars, clears
   velocity and the carried mobys, remembers the start position and sets up the three particle
   emitters the first time. */
void ride_platform_init(void *moby_ptr) {
    u8 *moby = (u8 *)moby_ptr;
    RidePlatformVars *pvars;
    s32 i;

    moby[0x30] = 0xFF;
    pvars = *(RidePlatformVars **)(moby + 0x68);
    for (i = 1; i >= 0; i--) {
        pvars->w210[i] = 0;
    }
    if (pvars->idx != -1) {
        pvars->val = ((RidePlatformCuboid *)cuboid_table)[pvars->idx].f30;
    } else {
        pvars->val = 0.0f;
    }
    for (i = 0; i < 3; i++) {
        if (pvars->idx3[i] != -1) {
            pvars->val3[i] = ((RidePlatformCuboid *)cuboid_table)[pvars->idx3[i]].f30;
        } else {
            pvars->val3[i] = 0.0f;
        }
    }
    pvars->w23C = 0;
    pvars->w24C = 0;
    pvars->w254 = 0;
    pvars->w258 = -1;
    pvars->w25C = -1;
    pvars->w260 = 0;
    for (i = 0; i < 16; i++) {
        if (pvars->idx16[i] != -1) {
            pvars->val16[i] = ((RidePlatformCuboid *)cuboid_table)[pvars->idx16[i]].f30;
        } else {
            pvars->val16[i] = -1.0f;
        }
    }
    pvars->pos = *(u128_t *)(moby + 0x10);
    qzero(&pvars->vel);
    pvars->f250 = *(f32 *)((u8 *)&pvars->pos + 8);
    for (i = 47; i >= 0; i--) {
        pvars->w150[i] = 0;
    }
    if (ride_platform_emitters_ready == 0) {
        ride_platform_emitters_ready = 1;
        particle_emitter_init((u8 *)&ride_platform_damage_emitter, ride_platform_damage_max_life, ride_platform_damage_min_life, ride_platform_damage_rate_min, ride_platform_damage_textures, (void *)ride_platform_damage_particle_update);
        *(s32 *)((u8 *)&ride_platform_damage_emitter + 0x10) = ride_platform_damage_emitter_blend;
        particle_emitter_init((u8 *)&ride_platform_smoke_emitter, ride_platform_smoke_max_life, ride_platform_smoke_min_life, ride_platform_smoke_rate, ride_platform_smoke_texture, (void *)ride_platform_smoke_particle_update);
        *(s32 *)((u8 *)&ride_platform_smoke_emitter + 0x10) = ride_platform_smoke_emitter_blend;
        particle_emitter_init((u8 *)&ride_platform_streak_emitter, ride_platform_streak_life, ride_platform_streak_life, ride_platform_streak_rate, ride_platform_streak_texture, (void *)ride_platform_streak_update);
        *(s32 *)((u8 *)&ride_platform_streak_emitter + 0x10) = ride_platform_streak_emitter_blend;
    }
}
/* localdecomp:end func_L32_003B6408 */
