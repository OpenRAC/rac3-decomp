#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/patroller_init.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef struct {
    s32 n;
    u8 pad4[0xC];
    vu0_v4 pt[1];
} PatrolPath;


/* localdecomp:start func_L03_003967C8 */
#include "vu0.h"
extern void moby_set_state(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);
extern void tie_follow_moby(void *, void *, s32);
/* Keeps data in pvars in step with a moving, turning moby: passes its movement and old and new
   rotation to `moby_record_motion` and `tie_follow_moby`, then remembers the current position and
   rotation. */
void moby_motion_and_light_update(struct Moby *moby_arg) {
    struct Moby *moby = moby_arg;
    struct MobyMotionAndLightVars *pvars = moby_arg->pvar;
    vu0_v4 movement;
    if (moby_arg->state == 0) {
        *(vu0_q *)&pvars->unk_A0 = *(vu0_q *)&moby->position;
        *(vu0_q *)&pvars->rot = *(vu0_q *)&moby->rotation;
        moby_set_state(moby_arg, 1, -1);
    }
    vec_sub_ba(&movement, &moby->position, &pvars->unk_A0);
    moby_record_motion(&pvars->unk_00[48], &movement, &pvars->rot, &moby->rotation);
    tie_follow_moby(moby_arg, &pvars->unk_00[112], pvars->group);
    *(vu0_q *)&pvars->unk_A0 = *(vu0_q *)&moby->position;
    *(vu0_q *)&pvars->rot = *(vu0_q *)&moby->rotation;
}
/* localdecomp:end func_L03_003967C8 */

/* localdecomp:start func_L03_00396860 */
#include "vu0.h"


extern u8 *moby_array;
extern vu0_q *map_path_table[];
extern s32 game_mode_current;
extern void patroller_init(struct Moby *self);
extern s32 game_mode_in_cutscene(void);
extern void patroller_carry_passenger(void *);
extern s32 walker_step_facing_point(void *, void *);
extern s32 patroller_avoid_watched(void *);
extern s32 moby_damageable(void);
extern void patroller_set_anim(void *, s32, s32, s32);
extern f32 patroller_other_ahead(void *);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2(f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern f32 angle_between(f32, f32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void walker_step_in_place(void *);
extern s32 timer_tick_short(void *);

/* Update of a patrolling character that carries a second moby: walks its path, turns back to
   keep clear of a watched moby, keeps order with another patroller, and pauses when something is
   in its way. */
void patroller_update(struct Moby *moby) {
    PatrollerInitPatrollerVars *pvars;
    PatrolPath *node_path;
    PatrolPath *walk_path;
    s32 walk_flags;
    struct Moby *other_walker;
    s32 wanted_direction;
    f32 yaw;
    f32 distance;

    if (moby->state == 0) {
        patroller_init(moby);
    }
    if (moby != 0 && moby->state != 0xFE && moby->state != 0xFD) {
        pvars = moby->pvar;
        if (game_mode_current == 2) {
            moby->in_view = 0;
            moby->mode_flags = moby->mode_flags | 1;
            ((struct Moby *)moby_array)[pvars->moby_index].mode_flags = ((struct Moby *)moby_array)[pvars->moby_index].mode_flags | 1;
            ((struct Moby *)moby_array)[pvars->moby_index].in_view = 0;
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            moby->in_view = 1;
            moby->mode_flags = moby->mode_flags & 0xFFFE;
            ((struct Moby *)moby_array)[pvars->moby_index].mode_flags = ((struct Moby *)moby_array)[pvars->moby_index].mode_flags & 0xFFFE;
            ((struct Moby *)moby_array)[pvars->moby_index].in_view = 1;
        }
        if (moby->mode_flags & 2) {
            return;
        }
        patroller_carry_passenger(moby);
        switch (moby->state) {
        case 1:
            break;
        case 2:
            walk_flags = walker_step_facing_point(moby, &pvars->point);
            patroller_avoid_watched(moby);
            if (pvars->walker.contact_moby != 0) {
                if (pvars->unk_148 != -1 && pvars->walker.contact_moby == ((struct Moby *)moby_array) + pvars->unk_148) {
                    goto walk;
                }
                if (pvars->unk_158 != -1 && pvars->walker.contact_moby == ((struct Moby *)moby_array) + pvars->unk_158) {
                    goto walk;
                }
                if (moby_damageable() == 0) {
                    pvars->unk_174 = pvars->walker.contact_moby;
                    patroller_set_anim(moby, 6, 0, 10);
                    moby_set_state(moby, 5, -1);
                    return;
                }
            }
        walk:
            if (walk_flags & 0x80) {
                walk_path = (PatrolPath *)map_path_table[pvars->map_path_index];
                pvars->unk_15C = pvars->unk_15C + pvars->unk_15E;
                if (pvars->unk_15C >= walk_path->n) {
                    pvars->unk_15C = walk_path->n - 2;
                    pvars->unk_15E = -1;
                }
                if (pvars->unk_15C < 0) {
                    pvars->unk_15C = 1;
                    pvars->unk_15E = 1;
                }
                pvars->point = *(&walk_path->pt[0] + pvars->unk_15C);
                pvars->unk_130 = moby->matrix[0];
                if (patroller_other_ahead(moby) < 0.0f) {
                    moby_set_state(moby, 3, -1);
                    return;
                }
            }
            break;
        case 5:
            distance = dist2_xy(&pvars->unk_174->position.x, &moby->position.x);
            if (!(16.0f < distance)) {
                if (patroller_avoid_watched(moby) == 0) {
                    break;
                }
            }
            patroller_set_anim(moby, 2, 0, 8);
            moby_set_state(moby, 2, -1);
            return;
        case 3:
            if (moby->prev_seq == 2) {
                yaw = fast_atan2(pvars->point.x - moby->position.x, pvars->point.y - moby->position.y);
                walker_step_in_place_yaw(moby, yaw);
                distance = angle_between(yaw, moby->rotation.z);
                if (distance < 0.08726646f) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 7);
                    }
                }
            } else {
                walker_step_in_place(moby);
            }
            if (patroller_other_ahead(moby) >= 0.0f) {
                if (pvars->unk_179 ? pvars->unk_15E == 1 : pvars->unk_15E == -1) {
                    goto fin3;
                }
                pvars->timer = 42;
                moby_set_state(moby, 4, -1);
                return;
            }
            other_walker = ((struct Moby *)moby_array) + pvars->unk_148;
            if (other_walker->state != 3) {
                return;
            }
            wanted_direction = pvars->unk_15C < ((PatrollerInitPatrollerVars *)other_walker->pvar)->unk_15C ? 1 : -1;
            if (wanted_direction != pvars->unk_15E) {
                node_path = (PatrolPath *)map_path_table[pvars->map_path_index];
                pvars->unk_15E = wanted_direction;
                pvars->unk_15C = pvars->unk_15C + wanted_direction;
                if (pvars->unk_15C >= node_path->n) {
                    pvars->unk_15C = node_path->n - 2;
                    pvars->unk_15E = -1;
                }
                if (pvars->unk_15C < 0) {
                    pvars->unk_15C = 1;
                    pvars->unk_15E = 1;
                }
                pvars->point = *(&node_path->pt[0] + pvars->unk_15C);
            }
        fin3:
            if (moby->cur_seq != 2) {
                moby_anim_blend(moby, 2, 0, 7);
            }
            moby_set_state(moby, 2, -1);
            return;
        case 4:
            if (moby->prev_seq == 2) {
                yaw = fast_atan2(pvars->point.x - moby->position.x, pvars->point.y - moby->position.y);
                walker_step_in_place_yaw(moby, yaw);
                distance = angle_between(yaw, moby->rotation.z);
                if (distance < 0.08726646f) {
                    if (moby->cur_seq != 0) {
                        moby_anim_blend(moby, 0, 0, 7);
                    }
                }
            } else {
                walker_step_in_place(moby);
            }
            if (timer_tick_short(&pvars->timer) != 0) {
                if (moby->cur_seq != 2) {
                    moby_anim_blend(moby, 2, 0, 7);
                }
                moby_set_state(moby, 2, -1);
            }
            break;
        }
    }
}
/* localdecomp:end func_L03_00396860 */

/* localdecomp:start func_L03_00396E00 */
extern u8 story_flag_08[];
__asm__(".extern D_L03_001DF99C, 16");

extern void moby_remove(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} PatrollerInitPath;


/* First-frame setup of the patroller: removes it and its passenger when `story_flag_08` selects the
   other variant, otherwise puts it on the first node of its path with walking parameters. */
void patroller_init(struct Moby *moby) {
    struct PatrollerVars *pvars = moby->pvar;
    PatrollerInitPath *path;
    s32 path_index;

    if (story_flag_08[0] == 0) {
        if (pvars->unk_17C == 1) {
            moby_remove(moby);
            moby_remove(moby_array + (pvars->moby_index << 8));
            return;
        }
    } else {
        if (pvars->unk_17C == 2) {
            moby_remove(moby);
            moby_remove(moby_array + (pvars->moby_index << 8));
            return;
        }
    }
    path_index = pvars->path_index;
    if (path_index != -1) {
        path = map_path_table[path_index];
        if (*(s32 *)path >= 2) {
            pvars->unk_170 = 0;
            pvars->unk_15E = 1;
            pvars->unk_15C = 1;
            *(vu0_q *)&moby->position = path->unk_10;
            moby->position.z = raycast_down_height_front(&moby->position, 0, 0, 0.5f);
            *(vu0_q *)&pvars->unk_120 = ((vu0_q *)path)[pvars->unk_15C + 1];
            pvars->walker.radius = 0.6f;
            pvars->walker.step_up = 1.0f;
            pvars->walker.clearance = 0.4f;
            pvars->walker.step_down = 1.0f;
            pvars->walker.accel = 0.0050265486f;
            pvars->walker.max_slope = 1.4835298f;
            pvars->walker.turn_limit = 0.34906584f;
            pvars->walker.gravity = 0.00392f;
            pvars->walker.stop_distance = 0.01f;
            pvars->walker.max_speed = 0.050000004f;
            pvars->walker.max_turn_speed = 0.25132743f;
            pvars->walker.brake = 0.0050265486f;
            patroller_set_anim(moby, 2, 0, 0);
            moby_set_state(moby, 2, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
    } else {
        moby_set_state(moby, 1, -1);
    }
}
/* localdecomp:end func_L03_00396E00 */

/* localdecomp:start func_L03_00396FF0 */
extern struct Moby *moby_array_00396FF0;
extern struct Moby *moby_array_sda;
__asm__(".extern D_001DF99C_sda, 4");
extern u8 game_camera_position[];
extern void moby_point_position(void *, s32, void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
/* Keeps the passenger moby attached to the patroller's point 0 and turned with it, and
   ground-probes both when they are near the camera. */
void patroller_carry_passenger(void *moby_arg) {
    struct Moby *moby = moby_arg;
    PatrollerInitView *pvars = moby->pvar;
    moby_point_position(moby, 0, ((u8 *)&moby_array_00396FF0[pvars->idx].bsphere) + 0x10);
    angle_approach(((u8 *)&moby_array_00396FF0[pvars->idx].bsphere) + 0xF8, pvars->unk_144, 0, moby->rotation.z, 0.0025132743f, 0.0025132743f, 0.12566371f);
    if (moby->in_view) {
        if (vec_distance_squared(game_camera_position, (u8 *)&moby->position) < 576.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x16;
        }
    }
    {
        struct Moby *passenger;
        if (moby_array_00396FF0[pvars->idx].in_view) {
            passenger = moby_array_00396FF0 + pvars->idx;
            if (vec_distance_squared(game_camera_position, ((u8 *)&passenger->bsphere) + 0x10) < 576.0f) {
                moby_ground_probe((&moby_array_sda[pvars->idx].bsphere));
                moby_array_00396FF0[pvars->idx].shadow_range = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L03_00396FF0 */

/* localdecomp:start func_L03_00397138 */
typedef struct {
    /* 0x00 */ u8 pad0[0x43];
    /* 0x43 */ u8 st;
    /* 0x44 */ u8 pad1[0x24];
    /* 0x68 */ PatrollerInitView *pvars;
} A_00397138;
/* Changes the animation of both the patroller and its passenger, unless the patroller already
   plays it. */
void patroller_set_anim(void *moby, s32 anim, s32 start_frame, s32 blend) {
    A_00397138 *walker = moby;
    PatrollerInitView *pvars;
    if (walker->st != anim) {
        pvars = walker->pvars;
        moby_anim_blend(moby, anim, start_frame, blend);
        moby_anim_blend(moby_array + (pvars->idx << 8), anim, start_frame, blend);
    }
}
/* localdecomp:end func_L03_00397138 */

/* localdecomp:start func_L03_003971B0 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} E_003971B0;
typedef struct {
    /* 0x000 */ u8 pad0[0x120];
    /* 0x120 */ vu0_v4 unk_120;
    /* 0x130 */ vu0_v4 unk_130;
    /* 0x140 */ u8 pad140[8];
    /* 0x148 */ s32 moby_index;
    /* 0x14C */ u8 pad14C[0x12];
    /* 0x15E */ s16 unk_15E;
    /* 0x160 */ u8 pad160[0x19];
    /* 0x179 */ u8 unk_179;
} P_003971B0;
extern f32 vec3_dot(void *, void *);
/* Returns a value that is positive when the other patroller (pvars+0x148) is ahead in the
   walking direction, and 0 when there is none. */
f32 patroller_other_ahead(void *moby_arg) {
    struct Moby *moby = moby_arg;
    P_003971B0 *pvars = (P_003971B0 *)moby->pvar;
    vu0_v4 to_other;
    vu0_v4 to_goal;
    E_003971B0 *other;
    if (pvars->moby_index != -1) {
        other = (E_003971B0 *)&moby_array_sda[pvars->moby_index].bsphere;
        vec_sub_ba(&to_other, &other->unk_10, &moby->position);
        if (pvars->unk_179 != 0 ? pvars->unk_15E == 1 : pvars->unk_15E == -1) {
            vec_sub_ab(&to_goal, &pvars->unk_120, &moby->position);
            return vec3_dot(&to_other, &to_goal);
        }
        return vec3_dot(&to_other, &pvars->unk_130) + 0.1f;
    }
    return 0.0f;
}
/* localdecomp:end func_L03_003971B0 */

/* localdecomp:start func_L03_00397260 */
typedef struct {
    char pad0[0x120];
    vu0_q unk_120;
    char pad130[0x18];
    int moby_index;
    int map_path_index;
    int unk_150;
    int unk_154;
    char pad158[4];
    short node;
    short direction;
} S_00397260;
typedef struct {
    char pad0[0x68];
    S_00397260 *pvars;
} O_00397260;
__asm__(".extern D_L03_0021D8C0, 16");
extern f32 patroller_watched_on_path(void *);
extern void patroller_set_direction(void *, int, int);

/* If the watched moby is on the patroller's stretch of path, turns the walk direction away from
   it, tells the other patroller and returns 1. */
int patroller_avoid_watched(void *moby) {
    O_00397260 *walker = moby;
    S_00397260 *pvars = walker->pvars;
    vu0_q *path = map_path_table[pvars->map_path_index];
    int previous_node, node;
    f32 side;
    if (pvars->unk_150 != -1) {
        node = pvars->node;
        previous_node = node - pvars->direction;
        if (node >= pvars->unk_150) {
            if (pvars->unk_154 >= node) {
                side = patroller_watched_on_path(moby);
                if (side != 0.0f) {
                    if (side > 0.0f) {
                        pvars->direction = -1;
                        pvars->node = previous_node < pvars->node ? previous_node : pvars->node;
                    } else if (side < 0.0f) {
                        pvars->direction = 1;
                        pvars->node = pvars->node < previous_node ? previous_node : pvars->node;
                    }
                    pvars->unk_120 = path[pvars->node + 1];
                    if (pvars->moby_index != -1) patroller_set_direction(moby_array + (pvars->moby_index << 8), pvars->node, pvars->direction);
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L03_00397260 */

/* localdecomp:start func_L03_00397390 */
#include "vu0.h"
typedef struct {
    char pad0[0x14C];
    int map_path_index;
    int unk_150;
    int unk_154;
    int moby_index;
} S_00397390;
typedef struct {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 pad4[3];
    /* 0x10 */ vu0_q pts[1];
} P_00397390;
__asm__(".extern D_L03_0021D8C0, 16");
extern int world_up_axis_phoenix;
__asm__(".extern D_L03_001D9BE0, 16");
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Tests whether the watched moby is within a 4-unit-wide band around the patroller's path
   segment and returns its signed distance along that segment from the patroller, or 0. Only the
   first valid segment of the range is tested. */
f32 patroller_watched_on_path(void *moby_arg) {
    struct Moby *moby = moby_arg;
    S_00397390 *pvars = moby->pvar;
    P_00397390 *path;
    u8 *watched;
    int i;
    if (pvars->moby_index != -1 && pvars->map_path_index != -1) {
        path = (P_00397390 *)map_path_table[pvars->map_path_index];
        watched = moby_array + (pvars->moby_index << 8);
        for (i = pvars->unk_150; i < pvars->unk_154; i++) {
            if (i >= 0 && i + 1 < path->count) {
                vu0_v4 start;
                vu0_v4 segment;
                vu0_v4 normal;
                vu0_v4 offset;
                vu0_v4 corner;
                f32 r;
                vu0_q *cur = &path->pts[i];
                *(vu0_q *)&start = *cur;
                vec_sub_ba(&segment, &path->pts[i + 1], &start);
                vec3_cross(&normal, &world_up_axis_phoenix, &segment);
                vec_set_length(&normal, &normal, 2.0f);
                vec_add_ab(&corner, &start, &normal);
                vec_sub_ab(&offset, watched + 0x10, &corner);
                r = vec3_dot(&normal, &offset);
                vec_sub_ab(&corner, &start, &normal);
                vec_sub_ab(&offset, watched + 0x10, &corner);
                if (r * vec3_dot(&normal, &offset) >= 0.0f) return 0.0f;
                r = vec3_dot(&segment, &offset);
                vec_add_ab(&corner, &corner, &segment);
                vec_sub_ab(&offset, watched + 0x10, &corner);
                if (r * vec3_dot(&segment, &offset) >= 0.0f) return 0.0f;
                vec_sub_ab(&offset, watched + 0x10, &moby->position);
                return vec3_dot(&segment, &offset);
            }
        }
    }
    return 0.0f;
}
/* localdecomp:end func_L03_00397390 */

/* localdecomp:start func_L03_003975A8 */
typedef struct {
    char pad0[0x120];
    vu0_q unk_120;
    char pad130[0x1C];
    int map_path_index;
    char pad150[0xC];
    short node;
    short direction;
} S_003975A8;
typedef struct {
    char pad0[0x68];
    S_003975A8 *pvars;
    char pad6C[0x3E];
    short unk_AA;
} O_003975A8;
__asm__(".extern D_L03_0021D8C0, 16");

/* For a moby of class 0x18DE with a path, sets its walk direction and node and the matching goal
   point, if the direction differs. */
void patroller_set_direction(void *moby, int node, int direction) {
    O_003975A8 *walker = moby;
    S_003975A8 *pvars;
    if (walker->unk_AA == 0x18DE) {
        pvars = walker->pvars;
        if (pvars->map_path_index != -1 && pvars->direction != direction) {
            vu0_q *path = map_path_table[pvars->map_path_index];
            pvars->direction = direction;
            pvars->node = node;
            pvars->unk_120 = path[node + 1];
        }
    }
}
/* localdecomp:end func_L03_003975A8 */

/* localdecomp:start func_L03_00397608 */
extern u8 D_001DE308_sda[4];
__asm__(".extern D_001DE308_sda, 4");
extern void *D_001DE310_sda;
__asm__(".extern D_001DE310_sda, 8");
extern s32 D_00142C10[];
extern void level_visit_start(s32);

/* Starts vid-comic issue idx (probably) by going to its level, once flag 0x80000 of D_00142C10
   is set. */
void vidcomic_play_issue(s32 issue) {
    if (D_00142C10[0] & 0x80000) {
        level_visit_start(D_001DE308_sda[issue]);
        moby_set_state(D_001DE310_sda, 3, 0);
    }
}
/* localdecomp:end func_L03_00397608 */

/* localdecomp:start func_L03_00397650 */
__asm__(".extern D_001DE308_sda, 4");
extern u8 item_owned_flags[8];
/* Returns 1 if vid-comic issue i (probably) is available, going by `item_owned_flags` for its level. */
s32 vidcomic_issue_found(s32 issue) { return item_owned_flags[D_001DE308_sda[issue]] != 0; }
/* localdecomp:end func_L03_00397650 */
