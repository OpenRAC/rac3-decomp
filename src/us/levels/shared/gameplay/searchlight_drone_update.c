#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"
#include "structs/hero.h"
#include "structs/enemy.h"

/* localdecomp:start func_L19_003A92C8 */
#include "vu0.h"


typedef struct {
    u8 unk_00[0xA4];
    f32 unk_A4;
    u8 unk_A8[0x188];
    struct Moby *unk_230;
    s16 unk_234;
    u8 unk_236[0xA];
    s32 unk_240;
    s32 unk_244;
    f32 unk_248;
    s32 unk_24C;
    f32 goal_x;
    f32 angle_x;
    f32 unk_258;
    u8 unk_25C[8];
    s32 unk_264;
    s32 next;
    f32 unk_26C;
    s32 unk_270;
    s32 unk_274;
    s32 sound;
    s32 unk_27C;
    u8 unk_280[8];
    f32 unk_288;
    u8 unk_28C[4];
    u8 point[0x20];
    u8 unk_2B0[4];
} SearchlightDroneVars;


extern u8 sound_slots_base_us[];
extern struct MapPathTable *D_L19_0021D500_003A92C8[];
extern s32 searchlight_drone_fire_interval_us;
extern s32 searchlight_drone_fire_anim_frame_us;
extern f32 searchlight_drone_shot_speed_us;
__asm__(".extern D_L19_001DE5A4, 4");
__asm__(".extern D_L19_001DE5A0, 4");
__asm__(".extern D_L19_001DE598, 4");

extern s32 level_chunk_is_current_at(void *);
extern s32 searchlight_drone_common_step();
extern void moby_remove_us(void *);
extern s32 moby_substate_entered(void *);
extern s32 moby_state_entered(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void sound_stop_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern void quat_from_axis_rotation_us(void *, s32, f32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void walker_step_facing_point(void *, void *);
extern f32 vec_length_xy_us(void *);
extern void approach_eased_us(f32 *, f32, f32 *, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void walker_move_by(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void walker_step(void *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern s32 timer_tick_us(void *);
extern f32 moby_anim_frame_number(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_scale_us(void *, void *, f32);
extern char *drone_shot_spawn_us(s32, void *, void *, s32, s32, s32);
extern f32 rand_range_us(f32, f32);
extern void draw_callback2_add(void *, void *);
extern void searchlight_drone_draw_us(void *);
extern void searchlight_drone_colour_update(void *);

/* Update of a hovering searchlight enemy. It patrols a path or returns to its starting point,
   deploys when it has a target, keeps its distance to it and fires pairs of shots from joints 6
   and 7, then retracts. It also holds its hover height above the ground and queues its effects.
   */
void searchlight_drone_update_us(struct Moby *m) {
    SearchlightDroneVars *v;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 mtx[4];
    vu0_v4 c;
    f32 speed;
    struct SoundSlot *e;
    s32 h;

    if (level_chunk_is_current_at(&m->position) == 0) {
        return;
    }
    v = m->pvar;
    if (searchlight_drone_common_step(m) != 0) {
        moby_remove_us(m);
        return;
    }
    switch (m->behavior) {
    case 1:
        if (moby_substate_entered(m) != 0) {
            if (m->cur_seq != 0) {
                moby_anim_blend_us(m, 0, 0, 6);
            }
            h = v->sound;
            if (h != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
                if (e->owner == m && e->state != 0) {
                    sound_stop_us(h);
                }
            }
            v->sound = -1;
        }
        {
            s32 h2 = v->sound;
            struct SoundSlot *e2;
            if (h2 == -1 || (e2 = (struct SoundSlot *)(sound_slots_base_us + (h2 << 7)), e2->owner != m) || e2->state == 0) {
                v->sound = moby_play_sound_us(0, 4, m);
            }
        }
        if (v->unk_27C > 0) {
            v->unk_234 = 0;
            v->unk_230 = 0;
        }
        if (v->unk_234 == 1) {
            v->unk_27C = 600;
            moby_set_state(m, 3, 2);
        }
        angle_approach(&v->angle_x, 1.5707964f, &v->goal_x, 0.00043633234f, 0.00043633234f, 0.026179942f, 0);
        quat_from_axis_rotation_us(v->unk_2B0, 1, v->angle_x);
        break;
    case 2:
        if (moby_substate_entered(m) != 0) {
            h = v->sound;
            if (h != -1) {
                e = (struct SoundSlot *)(sound_slots_base_us + (h << 7));
                if (e->owner == m && e->state != 0) {
                    sound_stop_us(h);
                }
            }
            v->sound = -1;
        }
        {
            s32 h2 = v->sound;
            struct SoundSlot *e2;
            if (h2 == -1 || (e2 = (struct SoundSlot *)(sound_slots_base_us + (h2 << 7)), e2->owner != m) || e2->state == 0) {
                v->sound = moby_play_sound_us(2, 4, m);
            }
        }
        if (v->unk_230 != 0) {
            struct DamageRecord *p = moby_damage_record_us(v->unk_230);
            if (p != 0) {
                p->unk_31[0] = 0xFF;
            }
        }
        if (v->unk_234 == 0 || v->unk_27C == 0) {
            v->unk_27C = 600;
            moby_set_state(m, 4, 1);
        }
        break;
    case 3:
        break;
    }

    switch (m->state) {
    case 1:
        moby_state_entered(m);
        if (v->unk_244 >= 0) {
            moby_set_state(m, 2, -1);
        } else {
            walker_step_facing_point(m, v->point);
        }
        break;
    case 2: {
        struct MapPathTable *path = D_L19_0021D500_003A92C8[v->unk_244];
        s32 dir = (v->unk_264 < v->next) ? -1 : 1;
        s32 next = v->next + dir;
        f32 len;
        a = *(((vu0_v4 *)&path->pts[0].x) + next);
        vec_sub_ba(&b, &a, &m->position);
        len = vec_length_xy_us(&b);
        speed = 0.0f;
        approach_eased_us(&speed, len, &v->unk_26C, 0.0016666667f, 0.0016666667f, 0.050000004f);
        vec_set_length_us(&b, &b, speed);
        walker_move_by(m, &b);
        walker_turn_towards(m, fast_atan2_us(b.x, b.y));
        vec_sub_ba(&b, &m->position, &a);
        if (len < speed || vec_length_xy_us(&b) < v->unk_A4) {
            v->next = next;
            if ((dir > 0 && next >= path->count - 1) || (dir < 0 && next <= 0)) {
                speed = 0.0f;
                v->unk_264 = (dir > 0) ? 0 : path->count - 1;
            }
        }
        break;
    }
    case 3:
        if (moby_state_entered(m) != 0) {
            v->unk_274 = 1;
            if (m->cur_seq != 1) {
                moby_anim_blend_us(m, 1, 0, 6);
            }
        } else if (m->anim_flags & 2) {
            v->unk_240 = 1;
            moby_set_state(m, 5, -1);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            v->unk_274 = 0;
            if (m->cur_seq != 5) {
                moby_anim_blend_us(m, 5, 0, 6);
            }
        } else if (m->anim_flags & 2) {
            v->unk_240 = 0;
            moby_set_state(m, 1, 1);
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            if (m->cur_seq != 2) {
                moby_anim_blend_us(m, 2, 0, 6);
            }
            v->unk_270 = searchlight_drone_fire_interval_us;
        }
        if (vec_distance_xy_us(&m->position, &v->unk_230->position) > 8.0f) {
            moby_set_state(m, 6, -1);
        }
        walker_step(m, &m->position, fast_atan2_us(v->unk_230->position.x - m->position.x, v->unk_230->position.y - m->position.y));
        moby_point_position_us(m, 0, &a);
        {
            f32 d = vec_distance_xy_us(&a, &v->unk_230->position);
            f32 ang = -fast_atan2_us(d, v->unk_230->position.z - a.z);
            angle_approach(&v->angle_x, ang, &v->goal_x, 0.00043633234f, 0.00043633234f, 0.026179942f, 0);
        }
        quat_from_axis_rotation_us(v->unk_2B0, 1, v->angle_x);
        if (timer_tick_us(&v->unk_270) != 0) {
            moby_anim_blend_us(m, 3, 0, 6);
            v->unk_24C = 1;
            v->unk_270 = searchlight_drone_fire_interval_us;
        }
        if (v->unk_24C != 0 && moby_anim_frame_number(m) > (f32)searchlight_drone_fire_anim_frame_us) {
            s32 i;
            v->unk_24C = 0;
            for (i = 6; i < 8; i++) {
                s32 t;
                s32 k;
                moby_joint_matrix_us(m, i, mtx);
                vec_sub_ba(&a, &v->unk_230->position, &m->position);
                vec_scale_us(&a, &a, 1.1f);
                vec_add_ba(&b, &m->position, &a);
                b.z += 0.3f;
                vec_sub_ab(&c, &b, &mtx[3]);
                vec_set_length_us(&c, &c, searchlight_drone_shot_speed_us);
                t = v->unk_230->oclass;
                k = 0;
                if (t == 0x57) {
                    k = 1;
                }
                if (t == 0x1AA0) {
                    k = 2;
                }
                if (t == 0x1BD3) {
                    k = 2;
                }
                drone_shot_spawn_us((s32)m, &mtx[3], &c, (s32)v->unk_230, 120, k);
            }
        }
        if (m->prev_seq == 3 && (m->anim_flags & 2) && m->cur_seq != 2) {
            moby_anim_blend_us(m, 2, 0, 6);
        }
        break;
    case 6:
        walker_step_facing_point(m, &v->unk_230->position);
        if (vec_distance_xy_us(&m->position, &v->unk_230->position) < 8.0f) {
            moby_set_state(m, 5, -1);
        }
        break;
    case 7:
        break;
    }

    a = m->position;
    approach_eased_us(&a.z, v->unk_288 + v->unk_258 + rand_range_us(-0.1f, 0.1f), &v->unk_248, 0.0011111111f, 0.0011111111f, 0.033333335f);
    vec_sub_ab(&b, &a, &m->position);
    walker_move_by(m, &b);
    draw_callback2_add(searchlight_drone_draw_us, m);
    searchlight_drone_colour_update(m);
}
/* localdecomp:end func_L19_003A92C8 */
