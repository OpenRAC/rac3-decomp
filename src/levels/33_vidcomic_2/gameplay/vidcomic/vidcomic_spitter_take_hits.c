#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L33_0034E8C0 */
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern void *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vidcomic_push_hero_out(void *, f32, f32);
void vidcomic_spitter_set_state(u8 *, s32);
extern s32 vidcomic_spitter_invuln_frames_class_173f;
extern f32 vidcomic_spitter_death_knockback_speed_x;
extern f32 vidcomic_spitter_yaw_facing_pos_x;
extern f32 vidcomic_spitter_yaw_facing_neg_x;
extern f32 vidcomic_spitter_death_knockback_speed_z;
extern f32 vidcomic_spitter_hit_knockback_speed_x;
extern f32 vidcomic_spitter_hit_knockback_speed_z;
extern f32 vidcomic_spitter_body_push_size;
extern f32 hero_position_y[];

typedef struct {
    u8 pad0[0x60];
    f32 f60;
    f32 f64;
    f32 f68;
} SpitterKnockback;

typedef struct {
    u8 pad0[0xF8];
    f32 fF8;
} P_0034E8C0;

/* Handles hits on the vid-comic spitter (damage, flash, knockback, then the hit or dying state),
   pushes the hero out of its body while it is not dying, and keeps it on the hero's depth plane.
   Does nothing while it waits hidden in state 10. */
void vidcomic_spitter_take_hits(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hit;
    f32 damage;

    if (moby[0x20] == 10 && *(s32 *)(pvars + 0x9C) != 0) {
        return;
    }
    timer_tick(pvars + 0x74);
    moby_colour_pulse_update(moby, pvars);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby[0xA8] = 0xFF;
        damage = *(f32 *)(hit + 0x2C);
        if (0.0f < damage) {
            if (moby[0x20] != 1 && *(s32 *)(pvars + 0x74) <= 0) {
                *(f32 *)(pvars + 0x10) -= damage;
                if (*(u8 **)(hit + 0x20) != 0 && *(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x173F) {
                    *(s32 *)(pvars + 0x74) = vidcomic_spitter_invuln_frames_class_173f;
                } else {
                    *(s32 *)(pvars + 0x74) = 0xC;
                }
                pvars[9] = 0;
                pvars[8] = 0;
                pvars[7] = 0xFF;
                moby_hit_flash_start_front(moby, pvars);
                if (*(f32 *)(pvars + 0x10) <= 0.0f) {
                    if (*(f32 *)(hit + 0x10) < 0.0f) {
                        ((SpitterKnockback *)pvars)->f60 = -vidcomic_spitter_death_knockback_speed_x;
                        *(f32 *)(moby + 0xF8) = vidcomic_spitter_yaw_facing_pos_x;
                    } else {
                        ((SpitterKnockback *)pvars)->f60 = vidcomic_spitter_death_knockback_speed_x;
                        *(f32 *)(moby + 0xF8) = vidcomic_spitter_yaw_facing_neg_x;
                    }
                    ((SpitterKnockback *)pvars)->f68 = vidcomic_spitter_death_knockback_speed_z;
                    vidcomic_spitter_set_state(moby, 1);
                } else {
                    if (*(f32 *)(hit + 0x10) < 0.0f) {
                        ((SpitterKnockback *)pvars)->f60 = -vidcomic_spitter_hit_knockback_speed_x;
                        *(f32 *)(moby + 0xF8) = vidcomic_spitter_yaw_facing_pos_x;
                    } else {
                        ((SpitterKnockback *)pvars)->f60 = vidcomic_spitter_hit_knockback_speed_x;
                        *(f32 *)(moby + 0xF8) = vidcomic_spitter_yaw_facing_neg_x;
                    }
                    ((SpitterKnockback *)pvars)->f68 = vidcomic_spitter_hit_knockback_speed_z;
                    vidcomic_spitter_set_state(moby, 6);
                }
            }
        }
    }
    if (moby[0x20] != 1) {
        vidcomic_push_hero_out(moby + 0x10, vidcomic_spitter_body_push_size, vidcomic_spitter_body_push_size);
    }
    *(f32 *)(moby + 0x14) = hero_position_y[0];
}
/* localdecomp:end func_L33_0034E8C0 */

/* localdecomp:start func_L33_0034EA80 */
#include "vu0.h"

extern void vidcomic_motion_reset(void *, void *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
void vidcomic_spitter_charge_particle_update(u8 *, u8 *);
void vidcomic_spitter_spray_particle_update(u8 *, u8 *);
void vidcomic_spitter_streak_particle_update(u8 *, u8 *);
extern f32 D_L33_001DD638;
extern f32 vidcomic_spitter_default_range_x;
extern f32 vidcomic_spitter_default_range_z;
extern s32 vidcomic_spitter_emitters_ready;
extern s32 vidcomic_spitter_charge_max_life;
extern s32 vidcomic_spitter_charge_min_life;
extern f32 vidcomic_spitter_charge_rate;
extern s32 vidcomic_spitter_charge_texture;
extern s32 vidcomic_spitter_charge_blend;
extern s32 vidcomic_spitter_droplet_max_life;
extern s32 vidcomic_spitter_droplet_min_life;
extern f32 vidcomic_spitter_droplet_rate;
extern s32 vidcomic_spitter_droplet_texture;
extern s32 vidcomic_spitter_droplet_blend;
extern s32 vidcomic_spitter_streak_max_life;
extern s32 vidcomic_spitter_streak_min_life;
extern f32 vidcomic_spitter_streak_rate;
extern s32 vidcomic_spitter_streak_texture;
extern s32 vidcomic_spitter_streak_blend;
extern f32 vidcomic_spitter_gravity_z;

typedef struct {
    u8 pad0[0xC0];
    s32 fC0;
    s32 fC4;
} S_0034EA80;

typedef struct {
    u8 obj[0x10];
    s32 val;
} SpitterEmitter;

typedef struct {
    u8 pad0[8];
    f32 f8;
    u8 padC[4];
} SpitterGravity;

extern SpitterGravity vidcomic_spitter_gravity __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_droplet_emitter __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_charge_emitter __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_streak_emitter __attribute__((section(".sdata")));

/* Sets up the vid-comic spitter's pvars (3 health if none was set, motion record, default
   activation ranges) and, the first time only, its three particle emitters. */
void vidcomic_spitter_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 minimum;

    if (*(s16 *)(pvars + 0x14) == 0) {
        *(s16 *)(pvars + 0x14) = 3;
        *(f32 *)(pvars + 0x10) = 3.0f;
    }
    if (pvars[0x24] == 0) {
        pvars[0x24] = 0x14;
    }
    *(f32 *)(pvars + 0x20) = 1.5f;
    vidcomic_motion_reset(moby, pvars + 0x50);
    *(s32 *)(pvars + 0xA0) = 0;
    qzero(pvars + 0x80);
    *(s32 *)(pvars + 0xA4) = 0;
    *(s32 *)(pvars + 0xA8) = 0;
    *(s32 *)(pvars + 0xAC) = 0;
    *(s32 *)(pvars + 0xB0) = (*(s32 *)(pvars + 0xB0) * 5 + 2) / 6;
    minimum = *(f32 *)(pvars + 0xA0);
    if (*(f32 *)(pvars + 0xB4) < minimum) {
        *(f32 *)(pvars + 0xB4) = D_L33_001DD638;
    }
    if (*(f32 *)(pvars + 0xB8) < minimum) {
        *(f32 *)(pvars + 0xB8) = vidcomic_spitter_default_range_x;
    }
    if (*(f32 *)(pvars + 0xBC) < minimum) {
        *(f32 *)(pvars + 0xBC) = vidcomic_spitter_default_range_z;
    }
    ((S_0034EA80 *)pvars)->fC4 = -1;
    ((S_0034EA80 *)pvars)->fC0 = 0;
    if (vidcomic_spitter_emitters_ready == 0) {
        vidcomic_spitter_emitters_ready = 1;
        particle_emitter_init(vidcomic_spitter_charge_emitter.obj, vidcomic_spitter_charge_max_life, vidcomic_spitter_charge_min_life, vidcomic_spitter_charge_rate, vidcomic_spitter_charge_texture, (void *)vidcomic_spitter_charge_particle_update);
        vidcomic_spitter_charge_emitter.val = vidcomic_spitter_charge_blend;
        particle_emitter_init(vidcomic_spitter_droplet_emitter.obj, vidcomic_spitter_droplet_max_life, vidcomic_spitter_droplet_min_life, vidcomic_spitter_droplet_rate, vidcomic_spitter_droplet_texture, (void *)vidcomic_spitter_spray_particle_update);
        vidcomic_spitter_droplet_emitter.val = vidcomic_spitter_droplet_blend;
        particle_emitter_init(vidcomic_spitter_streak_emitter.obj, vidcomic_spitter_streak_max_life, vidcomic_spitter_streak_min_life, vidcomic_spitter_streak_rate, vidcomic_spitter_streak_texture, (void *)vidcomic_spitter_streak_particle_update);
        qzero(&vidcomic_spitter_gravity);
        vidcomic_spitter_streak_emitter.val = vidcomic_spitter_streak_blend;
        vidcomic_spitter_gravity.f8 = vidcomic_spitter_gravity_z;
    }
}
/* localdecomp:end func_L33_0034EA80 */

/* localdecomp:start func_L33_0034EC28 */
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 rand_int(s32, s32);
extern s32 vidcomic_spitter_anim_blend_ticks;
extern s32 vidcomic_spitter_hit_anim_blend_ticks;
extern f32 vidcomic_spitter_dying_anim_frame;
extern f32 vidcomic_spitter_hit_anim_frame;

/* Sets the spitter's state and starts the matching animation; state 7 and state 10 pick one of
   two idle animations at random. */
void vidcomic_spitter_set_state(u8 *moby, s32 state) {
    moby_set_state(moby, state, -1);
    switch (moby[0x20]) {
    case 1:
        if (moby[0x43] != 8) {
            moby_anim_blend(moby, 8, (s32)vidcomic_spitter_dying_anim_frame, vidcomic_spitter_anim_blend_ticks);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        *(f32 *)(moby + 0x44) += *(f32 *)(moby + 0x4C);
        break;
    case 2:
        break;
    case 3:
        if (moby[0x43] != 1) {
            moby_anim_blend(moby, 1, 0, vidcomic_spitter_anim_blend_ticks);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 4:
        if (moby[0x43] != 5) {
            moby_anim_blend(moby, 5, 0, vidcomic_spitter_anim_blend_ticks);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 5:
        if (moby[0x43] != 4) {
            moby_anim_blend(moby, 4, 0, vidcomic_spitter_anim_blend_ticks);
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 6:
        moby_anim_blend(moby, 6, (s32)vidcomic_spitter_hit_anim_frame, vidcomic_spitter_hit_anim_blend_ticks);
        *(f32 *)(moby + 0x48) = 1.0f;
        *(f32 *)(moby + 0x44) += *(f32 *)(moby + 0x4C);
        break;
    case 7:
        if (rand_int(0, 1) == 0) {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, vidcomic_spitter_anim_blend_ticks);
            }
        } else {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, vidcomic_spitter_anim_blend_ticks);
            }
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    case 8:
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, vidcomic_spitter_anim_blend_ticks);
        }
    /* State 8 falls through to here, with the same test. */
    case 9:
        if (moby[0x43] != 0) {
            moby_anim_blend(moby, 0, 0, vidcomic_spitter_anim_blend_ticks);
        }
        break;
    case 10:
        if (rand_int(0, 1) == 0) {
            if (moby[0x43] != 2) {
                moby_anim_blend(moby, 2, 0, vidcomic_spitter_anim_blend_ticks);
            }
        } else {
            if (moby[0x43] != 3) {
                moby_anim_blend(moby, 3, 0, vidcomic_spitter_anim_blend_ticks);
            }
        }
        *(f32 *)(moby + 0x48) = 1.0f;
        break;
    }
}
/* localdecomp:end func_L33_0034EC28 */
