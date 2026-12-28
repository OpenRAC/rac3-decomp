#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/enemies_types.h"

extern u8 zero_vector_l07_us[] __attribute__((section(".sdata")));
extern s32 timer_tick_short_us(void *);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 dist2_xy(void *, void *);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void enemy_group_kill(void *);
extern s32 sound_stream_queue_add(u8, s32, u8, s16);
extern void sound_stream_queue_clear(void);

/* localdecomp:start func_U_L07_003B36E0 */
extern s32 walker_step_in_place(void *);
extern s32 walker_step_facing_point(void *, void *);
extern void jumping_boss_init_us(struct Moby *);
extern void jumping_boss_update_common_us(struct Moby *);
extern void jumping_boss_set_state_us(struct Moby *, s32);
extern s32 timer_tick_byte(void *);
extern f32 moby_anim_frame_number(void *);
extern f32 fast_fmod(f32, f32);
extern s32 func_00382468(s32);
extern void moby_debris_throw(void *, s32, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void jumping_boss_start_attack_us(struct Moby *, s32);
extern void jumping_boss_aim_joints(struct Moby *);
extern f32 jumping_boss_lead_yaw(struct Moby *, u8 *);
extern void jumping_boss_fire_beam_us(struct Moby *, u8);
extern s32 jumping_boss_should_switch_us(struct Moby *, u8);
extern void jumping_boss_throw_us(struct Moby *, u8);
extern void jumping_boss_strike(struct Moby *);
extern void jumping_boss_leap_around(struct Moby *);
extern void jumping_boss_leap_to_point(struct Moby *);
extern void jumping_boss_thrusters(void *);
extern void jumping_boss_face(struct Moby *);
extern void arena_boss_flame_burst_us(struct Moby *);
extern void jumping_boss_leap_back(struct Moby *);
extern u8 *annihilation_moby_base_us;
extern u8 D_L07_001DE4B8[8];
__asm__(".extern D_L07_001DE4B8, 8");
extern u8 annihilation_camera_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} JumpingBossUpdateFlags;


/* Main update of a jumping boss. It drives in, then alternates between beam volleys from its
   joints, thrown projectiles, a close-range strike and leaps to new spots, changes tactics when
   hurt, and at state 25 blows up. */
void jumping_boss_update_us(struct Moby *obj) {
    struct JumpingBossVars *p;
    u8 *target;
    JumpingBossUpdateFlags *flags;
    f32 a;
    f32 step;
    f32 f;
    u8 n;
    s32 x;
    vu0_v4 v;

    if (obj->state == 0) {
        jumping_boss_init_us(obj);
    }
    jumping_boss_update_common_us(obj);
    p = obj->pvar;
    switch (obj->state) {
    case 1:
        break;
    case 2:
        walker_step_in_place(obj);
        if (timer_tick_short_us(p->unk_19E)) {
            jumping_boss_set_state_us(obj, 3);
        }
        break;
    case 3:
        jumping_boss_set_state_us(obj, 4);
        break;
    case 4:
        if (moby_state_entered(obj)) {
            obj->mode_flags |= 0x5000;
        }
        walker_step_facing_point(obj, (u8 *)p->anim + 0x10);
        if (dist2_xy((u8 *)p->anim + 0x10, &obj->position) < 484.0f) {
            p->unk_1AE = 1;
            jumping_boss_set_state_us(obj, 5);
        }
        break;
    case 5:
        walker_step_in_place(obj);
        jumping_boss_start_attack_us(obj, 0);
        break;
    case 6:
        if (moby_state_entered(obj) && p->timer_328 == 0) {
            sound_stream_queue_add(2, (s32)obj, 0, 120);
            p->timer_328 = 600;
        }
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            jumping_boss_set_state_us(obj, 7);
        }
        break;
    case 7:
        if (moby_state_entered(obj)) {
            if (p->unk_32A == 0) {
                sound_stream_queue_add(14, (s32)(annihilation_moby_base_us + (p->child_index << 8)), 0, 120);
                p->unk_32A = 1200;
            }
            moby_set_triggered(obj, 0);
        }
        walker_step_in_place(obj);
        jumping_boss_aim_joints(obj);
        if (dist2_xy(&obj->position, &p->target_info.position) < 64.0f) {
            jumping_boss_set_state_us(obj, 0x11);
        } else if (obj->anim_flags & 2) {
            jumping_boss_set_state_us(obj, 8);
        }
        break;
    case 8:
        if (moby_state_entered(obj)) {
            p->timer_31A = 90;
            if (p->phase == 5) {
                p->timer_318 = 400;
            } else {
                p->timer_318 = 600;
            }
            p->unk_31C = 6;
            p->shot = func_00382468(4);
        }
        target = &p->target_info.position;
        walker_step_in_place(obj);
        jumping_boss_aim_joints(obj);
        a = jumping_boss_lead_yaw(obj, target);
        step = (angle_between_us(obj->rotation.z, a) / (DEG_TO_RAD(30.0f)) * 0.7f + 0.3f) * (DEG_TO_RAD(60.0f) * NTSC_FRAME_TIME);
        if (obj->prev_seq == 8) {
            obj->rotation.z = angle_sub_us(obj->rotation.z, step);
            if (angle_sub_us(obj->rotation.z, a) < -DEG_TO_RAD(30.0f) && obj->cur_seq != 7) {
                moby_anim_blend_us(obj, 7, 0, 3);
            }
        } else if (obj->prev_seq == 7) {
            obj->rotation.z = angle_add_us(obj->rotation.z, step);
            if ((DEG_TO_RAD(30.0f)) < angle_sub_us(obj->rotation.z, a) && obj->cur_seq != 8) {
                moby_anim_blend_us(obj, 8, 0, 3);
            }
        }
        timer_tick_short_us(&p->timer_31A);
        if (timer_tick_byte(&p->unk_31C)) {
            jumping_boss_fire_beam_us(obj, p->shot);
            p->unk_31C = 6;
            p->shot = (p->shot + 1) % 4;
        }
        if (dist2_xy(&obj->position, &p->target_info.position) < 64.0f) {
            jumping_boss_set_state_us(obj, 0x11);
        } else if (timer_tick_short_us(&p->timer_318) || jumping_boss_should_switch_us(obj, 1)) {
            p->walker.flags &= ~0x10;
            jumping_boss_set_state_us(obj, 9);
        }
        break;
    case 9:
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            jumping_boss_set_state_us(obj, 10);
        }
        break;
    case 10:
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            p->counter++;
            if (p->phase == 0 || p->phase == 5) {
                jumping_boss_leap_around(obj);
            } else if (p->counter >= 2) {
                p->counter = 0;
                jumping_boss_leap_around(obj);
            } else {
                if (p->timer_328 == 0) {
                    sound_stream_queue_add(4, (s32)obj, 0, 120);
                    p->timer_328 = 600;
                }
                jumping_boss_set_state_us(obj, 12);
            }
        }
        break;
    case 11:
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            jumping_boss_set_state_us(obj, 12);
        }
        break;
    case 12:
        if (moby_state_entered(obj)) {
            moby_set_triggered(obj, 0);
        }
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            jumping_boss_set_state_us(obj, 13);
        }
        break;
    case 13:
        walker_step_in_place(obj);
        if (moby_state_entered(obj)) {
            p->throw_window = 0xFF;
            p->timer_318 = 240;
            if (p->phase == 2) {
                p->timer_318 = 120;
            }
        }
        n = (s32)(fast_fmod(moby_anim_frame_number(obj) + 1.0f, 10.0f) * 0.5f);
        if (p->throw_window != 0xFF && p->throw_window != n) {
            jumping_boss_throw_us(obj, D_L07_001DE4B8[n]);
        }
        p->throw_window = n;
        if (p->phase == 3) {
            if ((annihilation_moby_base_us + (p->child_index << 8))[0x20] == 1) {
                p->phase = 4;
                jumping_boss_set_state_us(obj, 14);
            } else if (timer_tick_short_us(&p->timer_318)) {
                jumping_boss_set_state_us(obj, 14);
            }
        } else if (timer_tick_short_us(&p->timer_318) || jumping_boss_should_switch_us(obj, 1)) {
            jumping_boss_set_state_us(obj, 14);
        }
        break;
    case 14:
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            if (p->phase == 5) {
                jumping_boss_set_state_us(obj, 7);
            } else if (p->phase == 3) {
                jumping_boss_set_state_us(obj, 0x16);
            } else if (p->phase == 4) {
                p->phase = 5;
                jumping_boss_leap_back(obj);
            } else {
                jumping_boss_set_state_us(obj, 15);
            }
        }
        break;
    case 15:
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            p->counter++;
            if (p->phase == 0) {
                jumping_boss_leap_around(obj);
            } else if (p->counter >= 2) {
                p->counter = 0;
                jumping_boss_leap_around(obj);
            } else {
                jumping_boss_set_state_us(obj, 7);
            }
        }
        break;
    case 17:
        f = moby_anim_frame_number(obj);
        if (obj->prev_seq == 14 && 10.0f <= f && f <= 20.0f) {
            jumping_boss_strike(obj);
        }
        if (obj->anim_flags & 2) {
            jumping_boss_leap_around(obj);
        }
        break;
    case 18:
        if (moby_state_entered(obj)) {
            p->walker.flags &= ~0x415;
            obj->mode_flags &= 0xAFFF;
            if (0.0f < p->walker.velocity.z) {
                p->walker.velocity.z = 0.0f;
            }
        }
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            jumping_boss_leap_to_point(obj);
        }
        break;
    case 19:
        if (moby_state_entered(obj)) {
            flags = &p->walker.radius;
            flags->unk_38 |= 0x415;
        }
        if (obj->prev_seq == 2 && 5.0f < moby_anim_frame_number(obj)) {
            jumping_boss_thrusters(obj);
            jumping_boss_face(obj);
            v = *(vu0_v4 *)&obj->position;
            v.z += 50.0f;
            walker_step_facing_point(obj, &v);
        } else {
            walker_step_in_place(obj);
        }
        if (obj->anim_flags & 2) {
            jumping_boss_set_state_us(obj, 0x14);
        }
        break;
    case 20:
        if (moby_state_entered(obj)) {
            p->distance = vec_distance_xy_us(&obj->position, &p->destination);
        }
        jumping_boss_thrusters(obj);
        jumping_boss_face(obj);
        v = *(vu0_v4 *)&p->destination;
        v.z += vec_distance_xy_us(&obj->position, &v) * 20.0f / p->distance + 5.0f;
        if (walker_step_facing_point(obj, &v) & 0x80) {
            jumping_boss_set_state_us(obj, 0x15);
        }
        break;
    case 21:
        if (obj->prev_seq != 4 || moby_anim_frame_number(obj) <= 15.0f) {
            jumping_boss_thrusters(obj);
            jumping_boss_face(obj);
            walker_step_facing_point(obj, &p->destination);
        } else {
            if (moby_state_entered(obj)) {
                if (p->state != 0x16) {
                    WheeledBossExhaustCameraShake *fx = (WheeledBossExhaustCameraShake *)annihilation_camera_us;
                    fx[1].rate = 0.05f;
                    fx[1].count = 15;
                    fx[2].rate = 0.05f;
                    fx[2].count = 15;
                    fx[1].phase = 0;
                }
                arena_boss_flame_burst_us(obj);
            }
            walker_step_in_place(obj);
        }
        if (obj->anim_flags & 2) {
            p->walker.flags &= ~0x415;
            if (p->state == 0xFF) {
                x = p->attack_set;
                if (p->phase == 5) {
                    x = 1;
                } else if (p->phase == 1 || jumping_boss_should_switch_us(obj, 0)) {
                    if (x) {
                        x = 0;
                    } else {
                        x = 1;
                    }
                }
                jumping_boss_start_attack_us(obj, x);
            } else {
                jumping_boss_set_state_us(obj, p->state);
            }
            if (p->phase == 5) {
                sound_stream_queue_add(5, (s32)obj, 0, 120);
            }
        }
        break;
    case 22:
        walker_step_in_place(obj);
        if (moby_state_entered(obj)) {
            p->timer_318 = func_00382468(120) + 240;
        }
        timer_tick_short_us(&p->timer_318);
        if (p->phase == 3) {
            if ((annihilation_moby_base_us + (p->child_index << 8))[0x20] == 1) {
                p->phase = 5;
                sound_stream_queue_add(7, (s32)obj, 0, 120);
                jumping_boss_leap_back(obj);
            } else if (p->timer_318 == 0) {
                jumping_boss_set_state_us(obj, 12);
            }
        } else {
            if ((obj->class_byte) == 4) {
                p->phase = 3;
                jumping_boss_set_state_us(obj, 12);
                obj->class_byte = 0;
            } else if ((obj->class_byte) == 3) {
                jumping_boss_leap_back(obj);
                obj->class_byte = 0;
            } else if (p->timer_318 == 0) {
                if ((obj->class_byte) == 2) {
                    jumping_boss_set_state_us(obj, 0x17);
                    obj->class_byte = 0;
                } else if ((obj->class_byte) == 1) {
                    jumping_boss_set_state_us(obj, 0x18);
                    obj->class_byte = 0;
                }
            }
        }
        break;
    case 23:
    case 24:
        walker_step_in_place(obj);
        if (obj->anim_flags & 2) {
            jumping_boss_set_state_us(obj, 0x16);
        }
        break;
    case 25:
        if (obj->anim_flags & 2) {
            sound_stream_queue_clear();
            if (func_00382468(2)) {
                sound_stream_queue_add(0x4F, (s32)obj, 0, 120);
            } else {
                sound_stream_queue_add(0x50, (s32)obj, 0, 120);
            }
            moby_debris_throw(obj, 0x1FFF, zero_vector_l07_us, 2, 3, 0xFF, 0xB4, 0,
                3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f);
            enemy_group_kill(obj);
        }
        break;
    }
}
/* localdecomp:end func_U_L07_003B36E0 */
