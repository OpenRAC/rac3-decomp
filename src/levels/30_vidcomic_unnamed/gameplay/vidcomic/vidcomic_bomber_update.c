#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_unnamed.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* localdecomp:start func_L30_00341D88 */
extern s32 enemy_take_hit(struct Moby *, u8 *, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void enemy_select_aim_target(struct Moby *, s32, s32, s32, f32, f32);
extern f32 hero_position[];

/* Hit handling for the beam enemy: a hit sends it to state 3 (dying), otherwise it is kept on
   the roster and target search; finally locks its y to the hero's, keeping it on the
   side-scrolling plane (probably). */
void vidcomic_beam_walker_take_hit(struct Moby *moby) {
    struct VidcomicBeamWalkerVars *pvars = moby->pvar;
    if (enemy_take_hit(moby, &pvars->reaction, 0, 0, 0) != 0) {
        if (moby->state != 3 && moby->state != 0x42) {
            moby_set_state(moby, 3, -1);
        }
    }
    if (moby->state != 3 && moby->state != 0x42) {
        enemy_select_aim_target(moby, pvars->range, 0, 0, 16.0f, 8.0f);
    }
    moby->position.y = hero_position[1];
}
/* localdecomp:end func_L30_00341D88 */

/* localdecomp:start func_L30_00341E38 */
extern void moby_point_position(struct Moby *, s32, u8 *);
extern s32 vidcomic_beam_spawn(u8 *, struct Moby *, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32);

/* Sets up the beam enemy: hit reaction and walker settings scaled by its size, its home
   position, and the beam between joints 2 and 3. */
void vidcomic_beam_walker_init(struct Moby *moby) {
    struct VidcomicBeamWalkerVars *pvars = moby->pvar;
    f32 size_scale = moby->scale / moby->pclass->scale;

    pvars->reaction.state = 3;
    pvars->reaction.behavior = moby->behavior;
    pvars->team = 3;
    pvars->walker.stop_distance = size_scale * 0.05f;
    pvars->reaction.probe_range = 0.5f;
    pvars->reaction.probe_offset = 0.5f;
    pvars->reaction.repel = 0.4f;
    pvars->walker.clearance = size_scale * 0.25f;
    pvars->walker.radius = size_scale * 0.5f;
    pvars->walker.step_up = 0.4f;
    pvars->walker.step_down = 0.4f;
    pvars->walker.max_slope = 0.7853982f;
    pvars->walker.turn_accel = 0.25132743f;
    pvars->walker.turn_brake = 0.25132743f;
    pvars->walker.turn_limit = 0.5235988f;
    pvars->position = moby->position;
    pvars->walker.accel = size_scale * 0.0012f;
    pvars->walker.brake = size_scale * 0.0012f;
    pvars->walker.max_speed = size_scale * 0.24000001f;
    pvars->walker.turn_accel = 0.010053097f;
    pvars->walker.turn_brake = 0.010053097f;
    pvars->walker.max_turn_speed = 0.50265485f;
    pvars->walker.flags |= 0x10;
    moby_point_position(moby, 2, &pvars->unk_2B0);
    moby_point_position(moby, 3, &pvars->unk_2C0);
    *(s32 *)&pvars->moby = vidcomic_beam_spawn(&pvars->unk_2B0, moby, &pvars->unk_2C0, 0x32, 0x32, 0x14, 5, 0xFF0808,
                                            0.2f, 0.22f, 0.1f, 1.3f, 0xFF0808, 1, -1, 1);
    pvars->facing_positive = 0;
}
/* localdecomp:end func_L30_00341E38 */

/* localdecomp:start func_L30_00342030 */
extern void joint_layer_hook(void *, s32, void *);
extern void quat_from_axis_rotation(void *, s32, f32);
extern f32 angle_sub(f32, f32);

/* Hooks a joint layer on the moby's point 0 once and spins it about axis 2 by 10 degrees a
   frame. */
void vidcomic_beam_walker_spin_joint(struct Moby *moby) {
    struct VidcomicBeamWalkerVars *pvars = moby->pvar;

    if (pvars->layer.active == 0) {
        joint_layer_hook(moby, 0, &pvars->layer);
    }
    quat_from_axis_rotation(&pvars->layer.transform, 2, pvars->angle);
    pvars->angle = angle_sub(pvars->angle, 0.17453293f);
}
/* localdecomp:end func_L30_00342030 */

/* localdecomp:start func_L30_00342090 */
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);

/* Damages everything within 1 unit of the given point on the moby's behalf, with the strength
   taken from the byte at pvars +0x44. The second argument is not used. */
void vidcomic_beam_walker_damage_point(struct Moby *moby, s32 damage, u8 *center) {
    struct VidcomicBeamWalkerVars *pvars = moby->pvar;
    ball_damage_pushed(moby, center, 0x10001, 0, 1, 0, 1.0f, (f32)pvars->second, 0.0f);
}
/* localdecomp:end func_L30_00342090 */

/* localdecomp:start func_L30_003420E0 */
#include "vu0.h"
__asm__(".extern D_L30_001DCE24, 4");
extern s32 vidcomic_bomber_anim_blend_frames;
__asm__(".extern D_L30_001DCE30, 2");
extern s16 vidcomic_bomber_default_health;
__asm__(".extern D_L30_001DCE38, 4");
extern f32 vidcomic_bomber_charge_accel;
extern u8 zero_vector[8];
extern struct Hero hero;
extern s32 moby_state_entered(struct Moby *);
extern void moby_play_sound(s32, s32, void *);
extern void moby_remove(void *);
extern void moby_sounds_stop(void *, s32);
extern s32 vidcomic_point_in_view(void *, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void vidcomic_bomber_fall(struct Moby *);
extern s32 vidcomic_bomber_snap_to_ground(struct Moby *);
extern void vidcomic_bomber_burst(struct Moby *);
extern f32 vec_distance(void *, void *);
extern void vidcomic_ball_damage(struct Moby *, s32, s32, s32, vu0_q *, s32, f32, f32);
extern s32 explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void vidcomic_bomber_take_hit(struct Moby *);


/* Update of a vid-comic enemy that patrols, attacks and then rushes the hero, exploding when
   close (state 4). State 0x42 is dead: it returns home and is removed, or hides until its home
   has left the view and come back. */
void vidcomic_bomber_update(struct Moby *moby) {
    struct VidcomicBomberVars *pvars = moby->pvar;
    s32 flags;

    switch (moby->state) {
    case 0x42:
        if (moby_state_entered(moby)) {
            moby->position = pvars->position;
            moby_play_sound(2, 0, moby);
            flags = pvars->flags;
            pvars->flags = flags & ~4;
            if ((flags & 2) || (((u8)pvars->flags ^ 1) & 1)) {
                moby_remove(moby);
                return;
            }
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
        }
        if (vidcomic_point_in_view(&moby->position, 1.5f) != 0) {
            flags = pvars->flags;
            if (flags & 1) {
                if (flags & 4) {
                struct MobyClass *class_data;
                moby->mode_flags &= 0xFFBE;
                class_data = moby->pclass;
                moby->mode_flags |= class_data->mode_flags & 0x1000;
                moby->collision = class_data->collision;
                moby_set_state(moby, 0, -1);
                }
            }
        } else {
            pvars->flags |= 4;
        }
        break;
    case 1:
        if (moby_state_entered(moby) && moby->cur_seq != 1) {
            moby_anim_blend(moby, 1, 0, (vidcomic_bomber_anim_blend_frames * 5 + 2) / 6);
        }
        vidcomic_bomber_fall(moby);
        if (vidcomic_bomber_snap_to_ground(moby)) {
            vidcomic_bomber_burst(moby);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby) && moby->cur_seq != 5) {
            moby_anim_blend(moby, 5, 0, (vidcomic_bomber_anim_blend_frames * 5 + 2) / 6);
        }
        if (__builtin_fabsf(hero_position[0] - moby->position.x) <= pvars->unk_78) {
            moby_set_state(moby, 1, -1);
        }
        break;
    case 0:
        if (pvars->unk_04 <= 0) {
            pvars->unk_04 = vidcomic_bomber_default_health;
        }
        pvars->pulse.fade_in_frames = 4;
        pvars->pulse.fade_out_frames = 0xF;
        pvars->unk_00 = (f32)pvars->unk_04;
        pvars->position = moby->position;
        pvars->unk_70 = moby->scale * 1.6f / moby->pclass->scale;
        pvars->unk_74 = moby->scale * 1.6f / moby->pclass->scale;
        pvars->timer = 0;
        if (pvars->flags & 2) {
            moby_set_state(moby, 5, -1);
        } else {
            qzero(&pvars->unk_60);
            moby_set_state(moby, 2, -1);
        }
        break;
    case 3:
        if (moby_state_entered(moby) && moby->cur_seq != 2) {
            moby_anim_blend(moby, 2, 0, (vidcomic_bomber_anim_blend_frames * 5 + 2) / 6);
        }
        if (moby->anim_flags & 2) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) && moby->cur_seq != 4) {
            moby_anim_blend(moby, 4, 0, (vidcomic_bomber_anim_blend_frames * 5 + 2) / 6);
        }
        {
            f32 speed = pvars->unk_60.x;
            pvars->unk_60.x = hero_position[0] < moby->position.x ? speed - vidcomic_bomber_charge_accel : speed + vidcomic_bomber_charge_accel;
        }
        vidcomic_bomber_fall(moby);
        if (vec_distance(&hero.pos, &moby->position) < pvars->unk_7C) {
            vidcomic_ball_damage(moby, (s32)zero_vector, 1, -1, 0, 0, (f32)pvars->damage, pvars->unk_7C * 1.5f);
            explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, pvars->unk_7C / 3.0f, 1.0f, 0.0f, 0.0f,
                              1, 1, 0, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            moby_set_state(moby, 0x42, -1);
        }
        break;
    case 5:
        moby_state_entered(moby);
        moby_set_state(moby, 1, -1);
        break;
    }
    vidcomic_bomber_take_hit(moby);
}
/* localdecomp:end func_L30_003420E0 */

/* localdecomp:start func_L30_00342600 */
extern f32 hero_position_y[];
__asm__(".extern D_L30_001DCE34, 4");
extern s32 vidcomic_bomber_hit_cooldown_frames;
extern s32 timer_tick(void *);
extern void moby_colour_pulse_update(void *, void *);
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern void moby_hit_flash_start_front(void *, void *);

/* Damage handling for the exploding enemy: a hit takes its damage from the health at pvars +0
   and flashes it, exploding it at zero. Also pins its y to the hero's and, for respawning ones,
   retires it once it leaves the view. */
void vidcomic_bomber_take_hit(struct Moby *moby) {
    struct VidcomicBomberVars *pvars = moby->pvar;
    struct MobyHit *hit;
    f32 damage;

    timer_tick(&pvars->timer);
    moby_colour_pulse_update(moby, &pvars->pulse);
    hit = damage_queue_get(moby, 0x10000, 0);
    if (hit != 0) {
        moby->hit = 0xFF;
        damage = hit->damage;
        if (damage > 0.0f && moby->state != 0x42 && pvars->timer == 0) {
            pvars->pulse.to[0] = 0xFF;
            pvars->unk_00 -= damage;
            moby_hit_flash_start_front(moby, &pvars->pulse);
            pvars->timer = vidcomic_bomber_hit_cooldown_frames;
            if (pvars->unk_00 <= 0.0f) {
                explosion_spawn(&moby->position, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, pvars->unk_7C / 3.0f, 1.0f, 0.0f, 0.0f,
                                  1, 1, 0, 0, 1, 1, 0, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                                  0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                moby_set_state(moby, 0x42, -1);
            }
        }
    }
    moby->position.y = hero_position_y[0];
    if (moby->state != 0x42 && (pvars->flags & 1) && !vidcomic_point_in_view(&moby->position, 1.5f)) {
        moby_set_state(moby, 0x42, -1);
    }
}
/* localdecomp:end func_L30_00342600 */
