#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "pvars/vidcomic_2.h"
#include "structs/moby.h"
#include "structs/vidcomic_2_records.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L33_0034E8C0 */
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern struct VidcomicSpitterTakeHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);
extern void vidcomic_push_hero_out(void *, f32, f32);
void vidcomic_spitter_set_state(struct Moby *, s32);
extern s32 vidcomic_spitter_invuln_frames_class_173f;
extern f32 vidcomic_spitter_death_knockback_speed_x;
extern f32 vidcomic_spitter_yaw_facing_pos_x;
extern f32 vidcomic_spitter_yaw_facing_neg_x;
extern f32 vidcomic_spitter_death_knockback_speed_z;
extern f32 vidcomic_spitter_hit_knockback_speed_x;
extern f32 vidcomic_spitter_hit_knockback_speed_z;
extern f32 vidcomic_spitter_body_push_size;
extern f32 hero_position_y[];


/* Handles hits on the vid-comic spitter (damage, flash, knockback, then the hit or dying state),
   pushes the hero out of its body while it is not dying, and keeps it on the hero's depth plane.
   Does nothing while it waits hidden in state 10. */
void vidcomic_spitter_take_hits(struct Moby *moby) {
    struct MobyColourPulseVars *pvars = moby->pvar;
    struct VidcomicSpitterTakeHit *hit;
    f32 damage;

    if (moby->state == 10 && pvars->unk_9C != 0) {
        return;
    }
    timer_tick(&pvars->unk_74);
    moby_colour_pulse_update(moby, pvars);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->hit = 0xFF;
        damage = hit->damage;
        if (0.0f < damage) {
            if (moby->state != 1 && pvars->unk_74 <= 0) {
                pvars->unk_10 -= damage;
                if (hit->unk_20 != 0 && ((struct Moby *)hit->unk_20)->oclass == 0x173F) {
                    pvars->unk_74 = vidcomic_spitter_invuln_frames_class_173f;
                } else {
                    pvars->unk_74 = 0xC;
                }
                pvars->pulse.to[2] = 0;
                pvars->pulse.to[1] = 0;
                pvars->pulse.to[0] = 0xFF;
                moby_hit_flash_start_front(moby, pvars);
                if (pvars->unk_10 <= 0.0f) {
                    if (hit->unk_10 < 0.0f) {
                        pvars->unk_60 = -vidcomic_spitter_death_knockback_speed_x;
                        moby->rotation.z = vidcomic_spitter_yaw_facing_pos_x;
                    } else {
                        pvars->unk_60 = vidcomic_spitter_death_knockback_speed_x;
                        moby->rotation.z = vidcomic_spitter_yaw_facing_neg_x;
                    }
                    pvars->unk_68 = vidcomic_spitter_death_knockback_speed_z;
                    vidcomic_spitter_set_state(moby, 1);
                } else {
                    if (hit->unk_10 < 0.0f) {
                        pvars->unk_60 = -vidcomic_spitter_hit_knockback_speed_x;
                        moby->rotation.z = vidcomic_spitter_yaw_facing_pos_x;
                    } else {
                        pvars->unk_60 = vidcomic_spitter_hit_knockback_speed_x;
                        moby->rotation.z = vidcomic_spitter_yaw_facing_neg_x;
                    }
                    pvars->unk_68 = vidcomic_spitter_hit_knockback_speed_z;
                    vidcomic_spitter_set_state(moby, 6);
                }
            }
        }
    }
    if (moby->state != 1) {
        vidcomic_push_hero_out(&moby->position, vidcomic_spitter_body_push_size, vidcomic_spitter_body_push_size);
    }
    moby->position.y = hero_position_y[0];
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


extern SpitterGravity vidcomic_spitter_gravity __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_droplet_emitter __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_charge_emitter __attribute__((section(".sdata")));
extern SpitterEmitter vidcomic_spitter_streak_emitter __attribute__((section(".sdata")));

/* Sets up the vid-comic spitter's pvars (3 health if none was set, motion record, default
   activation ranges) and, the first time only, its three particle emitters. */
void vidcomic_spitter_init(struct Moby *moby) {
    struct VidcomicSpitterVars *pvars = moby->pvar;
    f32 minimum;

    if (pvars->unk_14 == 0) {
        pvars->unk_14 = 3;
        pvars->unk_10 = 3.0f;
    }
    if (pvars->damage == 0) {
        pvars->damage = 0x14;
    }
    pvars->unk_20 = 1.5f;
    vidcomic_motion_reset(moby, pvars->motion);
    *(s32 *)&pvars->minimum = 0;
    qzero(&pvars->unk_80);
    pvars->unk_A4 = 0;
    pvars->unk_A8 = 0;
    pvars->unk_AC = 0;
    pvars->unk_B0 = (pvars->unk_B0 * 5 + 2) / 6;
    minimum = pvars->minimum;
    if (pvars->unk_B4 < minimum) {
        pvars->unk_B4 = D_L33_001DD638;
    }
    if (pvars->unk_B8 < minimum) {
        pvars->unk_B8 = vidcomic_spitter_default_range_x;
    }
    if (pvars->unk_BC < minimum) {
        pvars->unk_BC = vidcomic_spitter_default_range_z;
    }
    pvars->unk_C4 = -1;
    pvars->unk_C0 = 0;
    if (vidcomic_spitter_emitters_ready == 0) {
        vidcomic_spitter_emitters_ready = 1;
        particle_emitter_init(vidcomic_spitter_charge_emitter.obj, vidcomic_spitter_charge_max_life, vidcomic_spitter_charge_min_life, vidcomic_spitter_charge_rate, vidcomic_spitter_charge_texture, vidcomic_spitter_charge_particle_update);
        vidcomic_spitter_charge_emitter.val = vidcomic_spitter_charge_blend;
        particle_emitter_init(vidcomic_spitter_droplet_emitter.obj, vidcomic_spitter_droplet_max_life, vidcomic_spitter_droplet_min_life, vidcomic_spitter_droplet_rate, vidcomic_spitter_droplet_texture, vidcomic_spitter_spray_particle_update);
        vidcomic_spitter_droplet_emitter.val = vidcomic_spitter_droplet_blend;
        particle_emitter_init(vidcomic_spitter_streak_emitter.obj, vidcomic_spitter_streak_max_life, vidcomic_spitter_streak_min_life, vidcomic_spitter_streak_rate, vidcomic_spitter_streak_texture, vidcomic_spitter_streak_particle_update);
        qzero(&vidcomic_spitter_gravity);
        vidcomic_spitter_streak_emitter.val = vidcomic_spitter_streak_blend;
        vidcomic_spitter_gravity.unk_08 = vidcomic_spitter_gravity_z;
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
void vidcomic_spitter_set_state(struct Moby *moby, s32 state) {
    moby_set_state(moby, state, -1);
    switch (moby->state) {
    case 1:
        if (moby->cur_seq != 8) {
            moby_anim_blend(moby, 8, (s32)vidcomic_spitter_dying_anim_frame, vidcomic_spitter_anim_blend_ticks);
        }
        moby->anim_speed = 1.0f;
        moby->anim_time += moby->anim_step;
        break;
    case 2:
        break;
    case 3:
        if (moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, vidcomic_spitter_anim_blend_ticks);
        }
        moby->anim_speed = 1.0f;
        break;
    case 4:
        if (moby->cur_seq != 5) {
            moby_anim_blend(moby, 5, 0, vidcomic_spitter_anim_blend_ticks);
        }
        moby->anim_speed = 1.0f;
        break;
    case 5:
        if (moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, vidcomic_spitter_anim_blend_ticks);
        }
        moby->anim_speed = 1.0f;
        break;
    case 6:
        moby_anim_blend(moby, 6, (s32)vidcomic_spitter_hit_anim_frame, vidcomic_spitter_hit_anim_blend_ticks);
        moby->anim_speed = 1.0f;
        moby->anim_time += moby->anim_step;
        break;
    case 7:
        if (rand_int(0, 1) == 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, vidcomic_spitter_anim_blend_ticks);
            }
        } else {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, vidcomic_spitter_anim_blend_ticks);
            }
        }
        moby->anim_speed = 1.0f;
        break;
    case 8:
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, vidcomic_spitter_anim_blend_ticks);
        }
    /* State 8 falls through to here, with the same test. */
    case 9:
        if (moby->cur_seq != 0) {
            moby_anim_blend(moby, 0, 0, vidcomic_spitter_anim_blend_ticks);
        }
        break;
    case 10:
        if (rand_int(0, 1) == 0) {
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, vidcomic_spitter_anim_blend_ticks);
            }
        } else {
            if (moby->cur_seq != 3) {
                moby_anim_blend(moby, 3, 0, vidcomic_spitter_anim_blend_ticks);
            }
        }
        moby->anim_speed = 1.0f;
        break;
    }
}
/* localdecomp:end func_L33_0034EC28 */
