#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_render_records.h"
#include "structs/render_types.h"

/* localdecomp:start func_L05_0035A2B8 */
extern u8 *D_L05_001EA758_0035A2B8[];
extern u8 *D_L05_001DFD00_0035A2B8;
extern u8 *D_L05_0021EE00_0035A2B8[];
extern u8 D_L05_001D66B0_0035A2B8[8];
extern f32 D_L05_001DD760_0035A2B8;
__asm__(".extern D_L05_001DD760_0035A2B8, 4");
extern f32 D_L05_001DD764_0035A2B8;
__asm__(".extern D_L05_001DD764_0035A2B8, 4");
extern f32 D_L05_001DD768_0035A2B8;
__asm__(".extern D_L05_001DD768_0035A2B8, 4");
extern f32 D_L05_001DD76C_0035A2B8;
__asm__(".extern D_L05_001DD76C_0035A2B8, 4");
extern f32 D_L05_001DD770_0035A2B8;
__asm__(".extern D_L05_001DD770_0035A2B8, 4");
extern f32 D_L05_001DD774_0035A2B8;
__asm__(".extern D_L05_001DD774_0035A2B8, 4");
extern f32 D_L05_001DD778_0035A2B8;
__asm__(".extern D_L05_001DD778_0035A2B8, 4");
extern f32 D_L05_001DD77C_0035A2B8;
__asm__(".extern D_L05_001DD77C_0035A2B8, 4");
extern s32 D_L05_001DD784_0035A2B8;
__asm__(".extern D_L05_001DD784_0035A2B8, 4");
extern s32 D_L05_001DD788_0035A2B8;
__asm__(".extern D_L05_001DD788_0035A2B8, 4");
extern f32 D_L05_001DD7E0_0035A2B8;
__asm__(".extern D_L05_001DD7E0_0035A2B8, 4");
extern s32 sharpshooter_update_common(struct Moby *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void triple_beam_pick_far_cuboid(void *);
extern s32 func_L01_00451078_0035A2B8(void *, void *);
extern void sharpshooter_remove(struct Moby *);
extern void death_list_add(void *, s32, s32);
extern void moby_remove_us(struct Moby *);
extern s32 rand_int_us(s32, s32);
extern s32 func_L01_00452EC8_0035A2B8(void *);
extern f32 func_L01_00436500_0035A2B8(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 fast_atan2_us(f32, f32);
extern void func_L01_00458A08_0035A2B8(void *, f32);
extern void approach_eased_us(void *, void *, f32, f32, f32, f32);
extern void walker_move_by(void *, void *);
extern void func_L01_00458A70_0035A2B8(void *, f32, f32, f32, f32);
extern s32 walker_follow_path(void *, void *);
extern void func_L01_00458E48_0035A2B8(void *, void *, s32, s32);
extern void find_open_move_point(void *, f32);
extern void triple_beam_accept_clear_goal(void *);
extern void func_L01_00457440_0035A2B8(void *, void *);
extern s32 probe_ledge_ahead(void *);
extern s32 triple_beam_target_visible(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 anim_frame_reached_us(void *, f32);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec4_transform_us(void *, void *, void *);
extern void sharpshooter_fire(void *, void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern u8 *particle_spawn_sparkle(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern void moby_point_position_us(s32, s32, void *);
extern s32 rand_below_us(s32);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern u8 *spawn_lobbed_projectile_us(void *, void *, void *, f32);
extern void ball_damage_pushed_at_joint(void *, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 vec_length_xy_us(void *);
extern void sharpshooter_frame_end(struct Moby *);
extern void timer_tick_us(void *);
extern s32 func_00388398_0035A2B8(void *);
extern s32 func_003883C8_0035A2B8(void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_v4 unk_30;
} SharpshooterUpdateData;


/* Per-frame update of the Sharpshooter: reacts to alerts and hits, then runs its states (patrol a
   path, move to a cuboid or the target, leap a gap, fire, lob a projectile) and finishes the
   frame. */
void sharpshooter_update_us(struct Moby *o) {
    struct SharpshooterVars3 *v = o->pvar;
    vu0_v4 p;
    vu0_v4 t;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 m[4];
    f32 fr;
    s32 r;
    s32 i;
    u8 *e;
    u8 *pos;

    if (sharpshooter_update_common(o) != 0) {
        return;
    }
    pos = &o->position;
    p = *(vu0_v4 *)pos;
    switch (o->behavior) {
    case 0:
        if (v->target_info.valid == 1) {
            if (o->cur_seq != 4) {
                moby_anim_blend_us(o, 4, 0, 10);
            }
            moby_set_state(o, 6, 2);
            if (v->unk_3C0 != -1) {
                triple_beam_pick_far_cuboid(o);
                moby_set_state(o, 0xC, -1);
            }
        } else if (v->alerted != 0) {
            if (func_003883C8_0035A2B8(&v->unk_2D4[2]) != 0) {
                moby_set_state(o, 4, 1);
            }
        }
        break;
    case 1:
        if (v->target_info.valid == 1) {
            moby_set_state(o, 8, 2);
        } else if (v->give_up_timer == 0) {
            moby_set_state(o, 1, 0);
        }
        break;
    case 2:
        if (v->target_info.valid != 1) {
            moby_set_state(o, 4, 1);
        }
        break;
    case 3:
        r = func_L01_00451078_0035A2B8(o, &v->unk_A8[184]);
        if (r & 1) {
            sharpshooter_remove(o);
            death_list_add(o, 0, 0);
            moby_remove_us(o);
            return;
        }
        if (r & 2) {
            if (v->target_info.valid == 1) {
                moby_set_state(o, 8, 2);
                if (vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) < 2.0f) {
                    if (o->cur_seq != 9) {
                        moby_anim_blend_us(o, 9, 5, 3);
                    }
                    moby_set_state(o, 0xB, -1);
                }
            } else {
                moby_set_state(o, 4, 1);
                v->give_up_timer = rand_int_us(0x244, 0x258);
            }
        }
        break;
    }

    switch (o->state) {
    case 1:
        if (func_L01_00452EC8_0035A2B8(o) != 0 && o->cur_seq != 0) {
            moby_anim_blend_us(o, 0, 0, 10);
        }
        break;
    case 4:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            if (o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 10);
            }
            v->alerted = 0;
            if (v->give_up_timer < 300) {
                v->give_up_timer = rand_int_us(0x1E0, 0x258);
            }
        }
        break;
    case 14:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            v->position_z = o->position.z;
        }
        if (o->prev_seq == 2) {
            f32 fr = func_L01_00436500_0035A2B8(o);
            if (7.0f < fr && fr < 19.0f) {
                vec_set_length_us(&b, o->matrix, 0.125f);
                vec_add_ba(&t, &o->position, &b);
                func_L01_00458A08_0035A2B8(o, fast_atan2_us(v->target_info.position.x - o->position.x,
                                                   v->target_info.position.y - o->position.y));
            }
            if (7.0f < fr && fr < 13.0f) {
                if (v->target < v->position_z &&
                    1.0f < fabs_asm(v->target - v->position_z)) {
                    approach_eased_us(&t.z, &v->vel, v->target + 3.0f + 1.0f, 0.05f, 0.23809525f, 0.5f);
                } else {
                    approach_eased_us(&t.z, &v->vel, v->target + 3.0f, 0.05f, 0.23809525f, 0.5f);
                }
            }
            if (fr == 13.0f) {
                v->vel = 0;
            }
            if (13.0f < fr && fr < 19.0f) {
                if (v->target < v->position_z &&
                    1.0f < fabs_asm(v->target - v->position_z)) {
                    approach_eased_us(&t.z, &v->vel, v->target, 0.071428575f, 0.25f, 0.6f);
                } else {
                    approach_eased_us(&t.z, &v->vel, v->target, 0.05f, 0.25f, 0.5f);
                }
            }
            if (7.0f < fr && fr < 19.0f) {
                vec_sub_ab(&a, &t, &o->position);
                walker_move_by(o, &a);
            }
            if (o->anim_flags & 2) {
                if (o->cur_seq != 4) {
                    moby_anim_blend_us(o, 4, 0, 10);
                }
                moby_set_state(o, 6, 2);
            }
        }
        break;
    case 2:
        func_L01_00458A70_0035A2B8(o, 0.002916666679f, 0.05000000447f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        if (walker_follow_path(o, D_L05_0021EE00_0035A2B8[v->map_path_index]) != 0) {
            moby_set_state(o, 3, -1);
            if (o->cur_seq != 1) {
                moby_anim_blend_us(o, 1, 0, 20);
            }
        }
        break;
    case 3:
        if (o->anim_flags & 2) {
            u8 *path = D_L05_0021EE00_0035A2B8[v->map_path_index];
            fr = vec_distance_xy_us(&o->position, path + 0x10);
            if (vec_distance_xy_us(&o->position, path + *(s32 *)path * 16) < fr) {
                func_L01_00458E48_0035A2B8(o, D_L05_0021EE00_0035A2B8[v->map_path_index], 0, *(s32 *)path - 1);
            } else {
                func_L01_00458E48_0035A2B8(o, D_L05_0021EE00_0035A2B8[v->map_path_index], *(s32 *)path - 1, 0);
            }
            moby_set_state(o, 2, -1);
            if (o->cur_seq != 3) {
                moby_anim_blend_us(o, 3, 0, 20);
            }
        }
        break;
    case 5:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            func_L01_00458A70_0035A2B8(o, 0.006666666828f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            v->point = ((SharpshooterPointListsPts *)((SharpshooterPointLists *)v)->pts[0])->point;
            for (i = 0; i < v->unk_380; i++) {
                fr = vec_distance_xy_us(&o->position, ((SharpshooterPointLists *)v)->pts[i] + 0x10);
                if (fr < vec_distance_xy_us(&o->position, &v->point)) {
                    v->point = ((SharpshooterPointListsPts *)((SharpshooterPointLists *)v)->pts[i])->point;
                }
            }
            v->unk_310 = v->unk_2F0 = v->unk_300 = v->point;
            find_open_move_point(o, 4.0f);
        }
        triple_beam_accept_clear_goal(o);
        t = v->point;
        if (1.0f < vec_distance_xy_us(&v->unk_310, &t)) {
            v->unk_310 = v->unk_2F0 = v->point;
            find_open_move_point(o, 4.0f);
            v->counter = 0;
        }
        v->unk_300 = v->point;
        if (v->counter >= 6 || vec_distance_xy_us(&o->position, &v->unk_2F0) <= v->stop_distance) {
            v->unk_310 = v->unk_2F0 = v->point;
            find_open_move_point(o, 4.0f);
            v->counter = 0;
        }
        func_L01_00457440_0035A2B8(o, &v->unk_2F0);
        if (vec_distance_xy_us(&o->position, &v->point) <= v->stop_distance) {
            if (v->unk_3D2 != 0) {
                v->unk_384 = 1;
                if (o->cur_seq != 5) {
                    moby_anim_blend_us(o, 5, 0, 10);
                }
                moby_set_state(o, 7, -1);
            } else {
                v->unk_384 = 1;
                if (o->cur_seq != 8) {
                    moby_anim_blend_us(o, 8, 0, 10);
                }
                moby_set_state(o, 9, -1);
            }
        }
        break;
    case 6:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            v->unk_384 = 0;
            func_L01_00458A70_0035A2B8(o, 0.006666666828f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            v->unk_310 = v->unk_2F0 = v->unk_300 = v->target_info.position;
            find_open_move_point(o, 15.0f);
        }
        triple_beam_accept_clear_goal(o);
        t = v->target_info.position;
        if (1.0f < vec_distance_xy_us(&v->unk_310, &t)) {
            v->unk_310 = v->unk_2F0 = v->target_info.position;
            find_open_move_point(o, 15.0f);
            v->counter = 0;
        }
        v->unk_300 = v->target_info.position;
        if (v->counter >= 4) {
            r = probe_ledge_ahead(o);
            if (r == 1) {
                moby_set_state(o, 0xE, -1);
                if (o->cur_seq != 2) {
                    moby_anim_blend_us(o, 2, 0, 5);
                }
            } else if (r != 2) {
                v->unk_310 = v->unk_2F0 = v->target_info.position;
                find_open_move_point(o, 15.0f);
                v->counter = 0;
            }
        }
        func_L01_00457440_0035A2B8(o, &v->unk_2F0);
        if (vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) < 8.0f && triple_beam_target_visible(o) != 0 &&
            v->unk_3D0 == 0) {
            if (o->cur_seq != 5) {
                moby_anim_blend_us(o, 5, 0, 10);
            }
            moby_set_state(o, 7, -1);
            a = o->position;
            b = v->target_info.position;
            a.z += v->step_up;
            if (coll_line_us(&a, &b, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != v->target_info.target &&
                v->unk_3D2 == 0) {
                if (o->cur_seq != 8) {
                    moby_anim_blend_us(o, 8, 0, 10);
                }
                moby_set_state(o, 9, -1);
            }
        }
        if (vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) < 2.0f) {
            if (o->cur_seq != 9) {
                moby_anim_blend_us(o, 9, 0, 10);
            }
            moby_set_state(o, 0xB, -1);
        }
        break;
    case 12:
        e = D_L05_001DFD00_0035A2B8 + ((SharpshooterPointLists *)v)->ids[v->id_index] * 0x80;
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            v->unk_384 = 0;
            func_L01_00458A70_0035A2B8(o, 0.006666666828f, 0.125f, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
            v->unk_300 = ((SharpshooterUpdateData *)e)->unk_30;
            v->unk_2F0 = ((SharpshooterUpdateData *)e)->unk_30;
            v->unk_310 = ((SharpshooterUpdateData *)e)->unk_30;
            find_open_move_point(o, 15.0f);
        }
        triple_beam_accept_clear_goal(o);
        t = v->target_info.position;
        if (1.0f < vec_distance_xy_us(&v->unk_310, &t)) {
            v->unk_2F0 = ((SharpshooterUpdateData *)e)->unk_30;
            v->unk_310 = ((SharpshooterUpdateData *)e)->unk_30;
            find_open_move_point(o, 15.0f);
            v->counter = 0;
        }
        v->unk_300 = ((SharpshooterUpdateData *)e)->unk_30;
        if (v->counter >= 4) {
            r = probe_ledge_ahead(o);
            if (r == 1) {
                moby_set_state(o, 0xE, -1);
                if (o->cur_seq != 2) {
                    moby_anim_blend_us(o, 2, 0, 5);
                }
            } else if (r != 2) {
                v->unk_2F0 = ((SharpshooterUpdateData *)e)->unk_30;
                v->unk_310 = ((SharpshooterUpdateData *)e)->unk_30;
                find_open_move_point(o, 15.0f);
                v->counter = 0;
            }
        }
        func_L01_00457440_0035A2B8(o, &v->unk_2F0);
        if (vec_distance_xy_us(&o->position, e + 0x30) < 0.5f) {
            if (o->cur_seq != 5) {
                moby_anim_blend_us(o, 5, 0, 10);
            }
            moby_set_state(o, 7, -1);
            a = o->position;
            b = v->target_info.position;
            a.z += v->step_up;
            if (coll_line_us(&a, &b, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != v->target_info.target &&
                v->unk_3D2 == 0) {
                if (o->cur_seq != 8) {
                    moby_anim_blend_us(o, 8, 0, 10);
                }
                moby_set_state(o, 9, -1);
            }
        }
        if (vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) < 2.0f) {
            if (o->cur_seq != 9) {
                moby_anim_blend_us(o, 9, 0, 10);
            }
            moby_set_state(o, 0xB, -1);
        }
        break;
    case 7:
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            f32 vertical, duration, speed;
            vec_random_direction_length(&v->unk_320[16], -D_L05_001DD774_0035A2B8, D_L05_001DD774_0035A2B8);
            vertical = -D_L05_001DD778_0035A2B8;
            duration = D_L05_001DD768_0035A2B8 + D_L05_001DD76C_0035A2B8;
            speed = D_L05_001DD770_0035A2B8;
            v->vertical = vertical;
            v->duration = duration;
            o->anim_speed = speed;
        }
        walker_step_in_place_yaw(o, fast_atan2_us(((struct SharpshooterRecord *)v->target_info.target)->unk_10 - o->position.x,
                                           ((struct SharpshooterRecord *)v->target_info.target)->unk_14 - o->position.y));
        if (vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) < 3.0f) {
            if (o->cur_seq != 9) {
                moby_anim_blend_us(o, 9, 0, 10);
            }
            moby_set_state(o, 0xB, -1);
        }
        if (v->unk_3DC == v->target_info.target) {
            f32 q = D_L05_001DD76C_0035A2B8;
            if (q < (f32)v->duration) {
                v->duration = q;
            }
        }
        if (func_00388398_0035A2B8(&v->duration) != 0) {
            if (o->cur_seq != 6) {
                moby_anim_blend_us(o, 6, 0, 4);
            }
            moby_set_state(o, 8, -1);
        }
        break;
    case 8:
        if (anim_frame_reached_us(o, 2.5f) != 0) {
            f32 k;
            moby_joint_matrix_us(o, 0, m);
            vec4_transform_us(&t, &D_L05_001DD7E0_0035A2B8, m);
            vec_add_ba(&t, &m[3], &t);
            vec_sub_ba(&a, &v->target_info.position, &t);
            sharpshooter_fire(o, &t, &a, (f32)v->damage_record.damage);
            k = rand_range_us(8.0f, 10.0f);
            particle_spawn_sparkle(&t, 0x1E, k * 0.3f, k, 0xAF40DF20, 0, 10, D_L05_001D66B0_0035A2B8, 0.0f, 0);
            particle_spawn_sparkle(&t, 0x1E, k * 0.04f, k * 0.4f, 0x20FFFFFF, 1, -10, D_L05_001D66B0_0035A2B8, 0.0f, 0);
        }
        if (o->anim_flags & 2) {
            moby_point_position_us((s32)o, 6, &t);
            if (coll_line_us(&t, &v->target_info.position, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != v->target_info.target &&
                v->unk_3D2 == 0) {
                if (o->cur_seq != 8) {
                    moby_anim_blend_us(o, 8, 0, 10);
                }
                moby_set_state(o, 9, -1);
            } else if (vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) < 13.0f && triple_beam_target_visible(o) != 0) {
                if (o->cur_seq != 5) {
                    moby_anim_blend_us(o, 5, 0, 10);
                }
                moby_set_state(o, 7, -1);
                a = o->position;
                b = v->target_info.position;
                a.z += v->step_up;
                if (coll_line_us(&a, &b, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != v->target_info.target &&
                    v->unk_340 != 0) {
                    if (o->cur_seq != 4) {
                        moby_anim_blend_us(o, 4, 0, 10);
                    }
                    moby_set_state(o, 5, -1);
                }
            } else if (v->unk_3C0 == -1) {
                if (o->cur_seq != 4) {
                    moby_anim_blend_us(o, 4, 0, 10);
                }
                moby_set_state(o, 6, -1);
            }
            if (v->unk_3C0 != -1) {
                if (vec_distance_xy_us(&o->position, &v->target_info.position) < 13.0f) {
                    triple_beam_pick_far_cuboid(o);
                    if (o->cur_seq != 4) {
                        moby_anim_blend_us(o, 4, 0, 10);
                    }
                    moby_set_state(o, 0xC, -1);
                } else {
                    moby_set_state(o, 7, -1);
                    if (o->cur_seq != 5) {
                        moby_anim_blend_us(o, 5, 0, 10);
                    }
                }
            }
            if (rand_below_us(3) != 0 || v->unk_3D2 != 0) {
                if (o->cur_seq != 7) {
                    moby_anim_blend_us(o, 7, 0, 6);
                }
                v->give_up_timer = rand_below_us(240) + 240;
                moby_set_state(o, 0xA, -1);
            }
            if (vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) < 2.0f) {
                if (o->cur_seq != 9) {
                    moby_anim_blend_us(o, 9, 0, 10);
                }
                moby_set_state(o, 0xB, -1);
            }
        }
        break;
    case 11: {
        f32 fr;
        if (func_L01_00452EC8_0035A2B8(o) != 0) {
            func_L01_00458A70_0035A2B8(o, D_L05_001DD764_0035A2B8 * 0.0002777777845f, D_L05_001DD760_0035A2B8 * NTSC_FRAME_TIME, DEG_TO_RAD(24.0f) * NTSC_FRAME_TIME,
                              DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
        }
        if (o->anim_flags & 2) {
            moby_set_state(o, 6, -1);
            if (o->cur_seq != 4) {
                moby_anim_blend_us(o, 4, 0, 10);
            }
        }
        fr = func_L01_00436500_0035A2B8(o);
        if (fr < (f32)D_L05_001DD784_0035A2B8) {
            walker_step_in_place_yaw(o, fast_atan2_us(v->target_info.position.x - o->position.x,
                                               v->target_info.position.y - o->position.y));
        } else if (fr < (f32)D_L05_001DD788_0035A2B8) {
            t = o->matrix[0];
            vec_add_ba(&t, &t, &o->position);
            func_L01_00457440_0035A2B8(o, &t);
        }
        if (16.0f < fr && fr < 22.0f) {
            ball_damage_pushed_at_joint(o, 7, v->damage_record.infected ? 0x10001 : 1, 0, 1, 0, 0.6f, (f32)v->damage_record.damage2, D_L05_001DD77C_0035A2B8);
        }
        break;
    }
    case 9:
        walker_step_in_place_yaw(o, fast_atan2_us(((struct SharpshooterRecord *)v->target_info.target)->unk_10 - o->position.x,
                                           ((struct SharpshooterRecord *)v->target_info.target)->unk_14 - o->position.y));
        if (anim_frame_reached_us(o, 16.0f) != 0) {
            struct Moby *q;
            moby_point_position_us((s32)o, 5, &t);
            vec_set_length_us(&a, o->matrix, vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) / 1.3f * NTSC_FRAME_TIME);
            a.z = ballistic_launch_vz(&t, &v->target_info.position, 0,
                                    vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) * NTSC_FRAME_TIME, -0.003055555746f);
            q = spawn_lobbed_projectile_us(&t, &a, o, (f32)v->damage_record.damage3);
            q->scale = q->scale * 1.5f;
        }
        if (o->anim_flags & 2) {
            moby_set_state(o, 7, -1);
            if (o->cur_seq != 5) {
                moby_anim_blend_us(o, 5, 0, 10);
            }
        }
        break;
    case 10:
        if (o->prev_seq == 0 || anim_frame_reached_us(o, 35.0f) != 0) {
            if (v->unk_3D2 == 0 || v->give_up_timer < o->state_time) {
                moby_point_position_us((s32)o, 6, &t);
                if (coll_line_us(&t, &v->target_info.position, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != v->target_info.target) {
                    if (vec_distance_xy_us(&o->position, &v->target_info.position) < 13.0f && v->unk_3D2 != 0) {
                        if (o->cur_seq != 8) {
                            moby_anim_blend_us(o, 8, 0, 6);
                        }
                        moby_set_state(o, 9, -1);
                    } else if (v->unk_3C0 != -1) {
                        triple_beam_pick_far_cuboid(o);
                        if (o->cur_seq != 4) {
                            moby_anim_blend_us(o, 4, 0, 10);
                        }
                        moby_set_state(o, 0xC, -1);
                    }
                } else if ((v->unk_3D2 != 0 ||
                            vec_distance_xy_us(&o->position, ((u8 *)v->target_info.target) + 0x10) < 8.0f) &&
                           triple_beam_target_visible(o) != 0 && v->unk_3D0 == 0) {
                    if (o->cur_seq != 5) {
                        moby_anim_blend_us(o, 5, 0, 10);
                    }
                    moby_set_state(o, 7, -1);
                    a = o->position;
                    b = v->target_info.position;
                    a.z += v->step_up;
                    if (coll_line_us(&a, &b, 0, o, 0) != 0 && D_L05_001EA758_0035A2B8[0] != v->target_info.target &&
                        v->unk_340 != 0) {
                        if (o->cur_seq != 4) {
                            moby_anim_blend_us(o, 4, 0, 10);
                        }
                        moby_set_state(o, 5, -1);
                    }
                } else if (v->unk_3C0 == -1) {
                    if (o->cur_seq != 4) {
                        moby_anim_blend_us(o, 4, 0, 10);
                    }
                    moby_set_state(o, 6, -1);
                }
            }
            if (o->state == 10 && o->prev_seq == 7 && o->cur_seq != 0) {
                moby_anim_blend_us(o, 0, 0, 10);
            }
        }
        break;
    }

    vec_sub_ba(&t, &o->position, &p);
    if (vec_length_xy_us(&t) < 0.05000000447f && (u8)(o->state - 5) < 2) {
        (v->counter)++;
    } else {
        timer_tick_us(&v->counter);
    }
    sharpshooter_frame_end(o);
}
/* localdecomp:end func_L05_0035A2B8 */
