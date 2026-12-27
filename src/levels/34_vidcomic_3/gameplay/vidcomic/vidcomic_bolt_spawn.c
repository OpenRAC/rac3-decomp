#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_34.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_3.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_3_records.h"
#include "structs/sound.h"
#include "structs/globals_gameplay.h"
#include "structs/particle.h"

/* localdecomp:start func_L34_003515A0 */
s32 moby_spawn(s32, s32);
void moby_follow_parent(s32, s32);
void moby_update_bounds(s32);
void moby_set_state(s32, s32, s32);

/* Spawns a class 0x16F4 shot from the given moby and returns it, or 0. With small set it is
   shrunk to 0.4 of its size and starts in state 2. */
s32 vidcomic_bolt_spawn(s32 owner, s32 small) {
    struct Moby *shot = (struct Moby *)moby_spawn(0x16F4, 0x80);
    struct VidcomicBoltVars *pvars;

    if (shot != 0) {
        moby_follow_parent((s32)shot, owner);
        *(s32 *)&shot->rotation.y = 0;
        moby_update_bounds((s32)shot);
        pvars = shot->pvar;
        pvars->unk_00 = 0x14D;
        pvars->unk_10 = -1;
        pvars->unk_14 = 0;
        if (small != 0) {
            shot->scale = shot->scale * 0.4f;
            moby_set_state((s32)shot, 2, -1);
        }
    }
    return (s32)shot;
}
/* localdecomp:end func_L34_003515A0 */

/* localdecomp:start func_L34_00351648 */

typedef struct {
    s32 count;
    u8 pad4[0xC];
    struct LevelSplinesX e[1];
} VidcomicGunshipSpline;

extern u8 sound_slots_base[];
extern struct Hero hero;
extern VidcomicGunshipSpline *level_splines[];
extern s32 moby_play_sound(s32, s32, void *);
extern void vidcomic_gunship_upkeep(struct Moby *);
extern void vidcomic_gunship_strafe_init(struct Moby *);
extern void vidcomic_gunship_spin_joints(struct Moby *);
extern void vidcomic_gunship_strafe(struct Moby *);
extern f32 angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 approach_eased(f32 *, void *, f32, f32, f32, f32);
extern s32 timer_tick(void *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 fabsf(f32);

/* Update of a flying vid-comic craft: it comes down to its attack height (state 1), moves into
   the hero's y plane (2), then strafes along its spline, firing bursts of three shots when the
   hero is close ahead (3). Keeps its engine sound going. */
void vidcomic_gunship_update(struct Moby *moby) {
    struct VidcomicGunshipVars *pvars = moby->pvar;
    s32 sound_slot;
    u8 sequence;
    VidcomicGunshipSpline *spline;
    struct SoundSlot *sound;

    sound_slot = pvars->sound_slot;
    if (sound_slot == -1 || (sound = sound_slots_base + (sound_slot << 7), sound->owner != moby) || sound->state == 0) {
        pvars->sound_slot = moby_play_sound(0, 4, moby);
    }
    vidcomic_gunship_upkeep(moby);
    switch (moby->state) {
    case 0:
        vidcomic_gunship_strafe_init(moby);
        moby_set_state((s32)moby, 3, -1);
        break;
    case 1:
        pvars->layer_0.target.y = 0.2617994f;
        angle_approach(&moby->rotation.z, &pvars->rate, 0, -1.5707964f, 0.0069813174f, 0.0034906587f, 0.17453294f);
        approach_eased((&moby->position.z), pvars->vel2, pvars->target, 0.006f, 0.0028000001f, 0.14000002f);
        vidcomic_gunship_spin_joints(moby);
        if (fabsf(moby->position.z - pvars->target) < 2.5f) {
            moby_set_state((s32)moby, 2, -1);
        }
        break;
    case 2: {
        struct Hero *ratchet;

        pvars->layer_0.target.y = 0.7853982f;
        angle_approach(&moby->rotation.z, &pvars->rate, 0, -1.5707964f, 0.0069813174f, 0.0034906587f, 0.17453294f);
        approach_eased((&moby->position.z), pvars->vel2, pvars->target, 0.006f, 0.0028000001f, 0.10000001f);
        ratchet = &hero;
        approach_eased((&moby->position.y), pvars->vel3, ratchet->pos.y, 0.0028000001f, 0.002f, 0.10000001f);
        vidcomic_gunship_spin_joints(moby);
        if (fabsf(moby->position.y - ratchet->pos.y) < 1.5f) {
            pvars->position_z = moby->position.z;
            pvars->phase = 0;
            moby_set_state((s32)moby, 3, -1);
        }
        break;
    }
    case 3: {
        struct Hero *ratchet = &hero;

        approach_eased((&moby->position.y), pvars->vel3, ratchet->pos.y, 0.0028000001f, 0.002f, 0.10000001f);
        if (pvars->unk_17C == 0 && timer_tick(&pvars->timer_188) != 0) {
            if (angle_between(moby->rotation.z,
                              fast_atan2(ratchet->pos.x - moby->position.x,
                                            ratchet->pos.y - moby->position.y)) < 1.5707964f
                && fabsf(ratchet->pos.x - moby->position.x) < 3.0f) {
                pvars->unk_17C = 1;
                pvars->timer = 3;
            }
        }
        if (pvars->unk_17C != 0) {
            sequence = moby->cur_seq;
            if (sequence == 0) {
                moby_anim_blend(moby, 1, 0, 2);
            } else if ((moby->anim_flags & 2) && sequence != 2) {
                moby_anim_blend(moby, 2, 0, 2);
            }
            if (timer_tick(&pvars->timer_184) != 0) {
                vidcomic_bolt_spawn((s32)moby, 1);
                pvars->timer_184 = rand_int(6, 12);
                if (--pvars->timer <= 0) {
                    pvars->unk_17C = 0;
                    pvars->timer_188 = 100;
                }
            }
        } else {
            sequence = moby->cur_seq;
            if (sequence == 2) {
                moby_anim_blend(moby, 3, 0, 2);
            } else if ((moby->anim_flags & 2) && sequence != 0) {
                moby_anim_blend(moby, 0, 0, 2);
            }
        }
        if (pvars->level_spline_index != -1) {
            spline = level_splines[pvars->level_spline_index];
            if (moby->position.x < spline->e[0].x && moby->position.x < spline->e[spline->count - 1].x) {
                pvars->unk_144 = 1;
            } else if (spline->e[0].x < moby->position.x && spline->e[spline->count - 1].x < moby->position.x) {
                pvars->unk_144 = -1;
            }
            vidcomic_gunship_strafe(moby);
        }
        break;
    }
    }
}
/* localdecomp:end func_L34_00351648 */

/* localdecomp:start func_L34_00351B58 */
extern s32 damage_queue_get(void *, s32, s32);
extern void sound_stop(s32);
extern void vidcomic_gunship_explode(struct Moby *);
extern void moby_remove(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/* Destroys the craft when it has been hit (stops its sound, explodes and removes it); otherwise
   runs its joint layer. */
void vidcomic_gunship_upkeep(struct Moby *moby) {
    struct VidcomicGunshipVars *pvars = moby->pvar;
    s32 sound_slot;

    if (damage_queue_get(moby, 0x10000, 0) != 0) {
        sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            struct SoundSlot *sound = sound_slots_base + (sound_slot << 7);
            if (sound->owner == moby && sound->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        vidcomic_gunship_explode(moby);
        moby_remove(moby);
    } else {
        joint_layer_drive(moby, pvars, 3, 0.028800001f, 0.43200004f);
    }
}
/* localdecomp:end func_L34_00351B58 */

/* localdecomp:start func_L34_00351C18 */
s32 moby_spawn(s32, s32);
void moby_follow_parent(s32, s32);

/* Spawns a flying craft (class 0x16F5) from the given moby and returns it, or 0. */
s32 vidcomic_gunship_spawn(s32 owner) {
    s32 moby;

    moby = moby_spawn(0x16F5, 0x1C0);
    if (moby != 0) {
        moby_follow_parent(moby, owner);
    }
    return moby;
}
/* localdecomp:end func_L34_00351C18 */

/* localdecomp:start func_L34_00351C68 */
#include "vu0.h"


extern void joint_layer_hook(void *, s32, void *);
extern f32 angle_add(f32, f32);
extern void matrix_from_angles_xyz(void *, void *);

/* Spins the craft's three animated joints, adding their layers the first time. */
void vidcomic_gunship_spin_joints(struct Moby *moby) {
    struct VidcomicGunshipVars *pvars = moby->pvar;
    vu0_v4 angles;

    if (pvars->layer_80.active == 0) {
        joint_layer_hook(moby, 0, &pvars->layer_80);
    }
    qzero(&angles);
    pvars->angle = angle_add(pvars->angle, 0.38397247f);
    angles.z = pvars->angle;
    matrix_from_angles_xyz(&pvars->layer_80.transform, &angles);
    pvars->angle2 = angle_add(pvars->angle2, 0.12915437f);
    if (pvars->layer_C0.active == 0) {
        joint_layer_hook(moby, 1, &pvars->layer_C0);
    }
    qzero(&angles);
    angles.y = pvars->angle2;
    matrix_from_angles_xyz(&pvars->layer_C0.transform, &angles);
    if (pvars->layer_100.active == 0) {
        joint_layer_hook(moby, 2, &pvars->layer_100);
    }
    matrix_from_angles_xyz(&pvars->layer_100.transform, &angles);
}
/* localdecomp:end func_L34_00351C68 */

/* localdecomp:start func_L34_00351D48 */
#include "vu0.h"
extern void moby_bob(void *, void *, void *, f32, f32, f32);

/* One tick of strafing: eases the x speed toward the maximum in the current direction, turns to
   face it, moves and bobs the craft and updates its joints. */
void vidcomic_gunship_strafe(struct Moby *moby) {
    struct VidcomicGunshipVars *pvars = moby->pvar;
    f32 facing;

    approach_eased(&pvars->pos_x, pvars->vel, (f32)pvars->unk_144 * pvars->unk_178,
                  0.020000001f, 0.020000001f, 0.0028000001f);
    facing = 0.0f;
    if ((f32)pvars->unk_144 < 0.0f) {
        facing = 3.1415927f;
    }
    angle_approach(&moby->rotation.z, &pvars->rate, 0, facing, 0.0069813174f, 0.0034906587f, 0.17453294f);
    moby->position.x += pvars->pos_x;
    moby_bob(moby, &pvars->phase, pvars->offset, 0.25f, 0.06981318f, pvars->position_z);
    pvars->layer_0.target.y = fabs_asm(pvars->pos_x) * 0.47123888f / pvars->unk_178;
    pvars->layer_0.target.x = -(pvars->rate * 0.5235988f) / 0.17453294f;
    vidcomic_gunship_spin_joints(moby);
}
/* localdecomp:end func_L34_00351D48 */

/* localdecomp:start func_L34_00351EB0 */

extern u8 vidcomic_zero_vector[8];
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void *explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* follows `delayed_effect_fire`'s call of `explosion_spawn` */
void vidcomic_gunship_explode(struct Moby *moby) {
    vu0_q position;
    vu0_q *position_ptr = &position;

    position = *(vu0_q *)&moby->position;
    crate_debris_spawn(moby, 0xF, vidcomic_zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    moby_play_sound(2, 0, moby);
    explosion_spawn(position_ptr, 1, 25, 20, 20, 20, 45, 2, 0.5f, 0.0f, 0.0f, 2.0f,
                      1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
}
/* localdecomp:end func_L34_00351EB0 */

/* localdecomp:start func_L34_00352018 */
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);

/* Sets up the craft's strafing: direction, a random top speed around 0.1, a random bob phase and
   its current height as the base. */
void vidcomic_gunship_strafe_init(struct Moby *moby) {
    struct VidcomicGunshipStrafeVars *pvars = moby->pvar;
    f32 speed;

    pvars->unk_144 = 1;
    speed = rand_range(0.8f, 1.2f) * 0.10000001f;
    pvars->speed = speed;
    pvars->angle = rand_angle();
    pvars->position_z = moby->position.z;
}
/* localdecomp:end func_L34_00352018 */

/* localdecomp:start func_L34_00352090 */
#include "vu0.h"


extern struct VidcomicParticleTypeTextures vidcomic_particle_type_textures_l34;
extern f32 vidcomic_flame_jet_puff_size;
extern f32 vidcomic_flame_jet_puff_speed_min;
extern f32 vidcomic_flame_jet_puff_speed_max;
extern s32 vidcomic_flame_jet_flake_life_max;
extern s32 vidcomic_flame_jet_flake_life_min;
extern f32 vidcomic_flame_jet_flake_speed_min;
extern f32 vidcomic_flame_jet_flake_speed_max;
extern f32 vidcomic_flame_jet_flake_lift;
extern f32 vidcomic_flame_jet_puffs_per_frame;
extern f32 vidcomic_flame_jet_flakes_per_frame;
extern f32 vidcomic_flame_jet_sprites_per_frame;
__asm__(".extern D_L34_001DD758, 4");
__asm__(".extern D_L34_001DD75C, 4");
__asm__(".extern D_L34_001DD760, 4");
__asm__(".extern D_L34_001DD768, 4");
__asm__(".extern D_L34_001DD76C, 4");
__asm__(".extern D_L34_001DD770, 4");
__asm__(".extern D_L34_001DD774, 4");
__asm__(".extern D_L34_001DD778, 4");
__asm__(".extern D_L34_001DD77C, 4");
__asm__(".extern D_L34_001DD780, 4");
__asm__(".extern D_L34_001DD784, 4");

extern s32 colour_swap_channels(u32, s32);
extern void rand_direction(void *, f32, f32);
extern struct Particle *particle_spawn_fire_puff(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void particle_spawn_ash_flake(void *, void *, s32);
extern void vec_scale(void *, void *, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 rand_below(s32);

/* Emits this frame's particles of the flame jet at the given position: fire puffs, sparks and
   two layers of spinning sprites, each at its own rate. */
void vidcomic_flame_jet_spawn_particles(struct Moby *moby, void *position) {
    struct VidcomicFlameJetSpawnParticlesVars *pvars = moby->pvar;
    f32 velocity[4];
    f32 puff_size;
    f32 abs_speed;
    f32 axis_speed;
    s32 color_start;
    s32 color_end;
    struct Particle *particle;

    puff_size = vidcomic_flame_jet_puff_size;
    color_start = colour_swap_channels(0x4F007FFF, 0);
    color_end = colour_swap_channels(0x1F00007F, 0);
    pvars->unk_2C += vidcomic_flame_jet_puffs_per_frame;
    while (pvars->unk_2C >= 1.0f) {
        pvars->unk_2C -= 1.0f;
        rand_direction(velocity, vidcomic_flame_jet_puff_speed_min * 0.020000001f, vidcomic_flame_jet_puff_speed_max * 0.020000001f);
        axis_speed = -(vidcomic_flame_jet_puff_speed_max * 3.0f * 0.020000001f * moby->matrix[2].z);
        velocity[2] = fabs_asm(velocity[2]) + axis_speed;
        particle_spawn_fire_puff(position, velocity, color_start, color_end, rand_int(0x11, 0x1D), 1, -1, -1, 0, puff_size * 40000.0f);
    }
    pvars->unk_28 += vidcomic_flame_jet_flakes_per_frame;
    while (pvars->unk_28 >= 1.0f) {
        pvars->unk_28 -= 1.0f;
        rand_direction(velocity, vidcomic_flame_jet_flake_speed_min * 0.020000001f, vidcomic_flame_jet_flake_speed_max * 0.020000001f);
        abs_speed = fabs_asm(velocity[2]);
        axis_speed = -(rand_range(vidcomic_flame_jet_puff_speed_max, vidcomic_flame_jet_puff_speed_max * 4.0f) * 0.020000001f * moby->matrix[2].z);
        velocity[2] = abs_speed + axis_speed + vidcomic_flame_jet_flake_lift;
        particle_spawn_ash_flake(position, velocity, rand_int(vidcomic_flame_jet_flake_life_min, vidcomic_flame_jet_flake_life_max));
    }
    pvars->unk_20 += vidcomic_flame_jet_sprites_per_frame;
    while (pvars->unk_20 >= 1.0f) {
        pvars->unk_20 -= 1.0f;
        vec_scale(velocity, &moby->matrix[2], -0.18f);
        particle = particle_spawn_spinning_sprite(position, velocity, 0x19, 1, 0x7F00B4FF, 0x3000B4FF, 147000.0f, 42000.0f, -5.0f, 0);
        if (particle != 0) {
            particle->texture = *vidcomic_particle_type_textures_l34.unk_10;
            particle->blend = rand_below(2) ? 0x44 : 0x48;
        }
        particle = particle_spawn_spinning_sprite(position, velocity, 0xC, 1, 0x7F007EFF, 0x40007EFF, 63000.004f, 21000.0f, 0.0f, 0);
        if (particle != 0) {
            particle->texture = *vidcomic_particle_type_textures_l34.unk_16C;
            particle->blend = 0x48;
        }
    }
}
/* localdecomp:end func_L34_00352090 */
