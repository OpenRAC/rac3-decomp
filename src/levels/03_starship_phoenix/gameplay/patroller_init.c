#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/patroller_init.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));
typedef struct PatrollerMoby {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[8];
    u8 b20;
    u8 pad21[0x10];
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0xC];
    u8 b42;
    u8 b43;
    u8 pad44[0x24];
    struct PatrollerVars *st;
    u8 pad6C[0x54];
    vu0_v4 v0C0;
    u8 padD0[0x28];
    f32 fF8;
    u8 padFC[4];
} PatrollerMoby;
typedef struct PatrollerVars {
    u8 pad0[0xB4];
    PatrollerMoby *fB4;
    u8 padB8[0x68];
    vu0_v4 v120;
    vu0_v4 v130;
    s32 f140;
    u8 pad144[4];
    s32 f148;
    s32 f14C;
    u8 pad150[8];
    s32 f158;
    s16 h15C;
    s16 h15E;
    u8 pad160[0x14];
    PatrollerMoby *f174;
    u8 pad178;
    u8 b179;
    s16 h17A;
} PatrollerVars;
typedef struct {
    s32 n;
    u8 pad4[0xC];
    vu0_v4 pt[1];
} PatrolPath;

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L03_003967C8 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_q v10; u8 pad20[0x40]; s32 f68; u8 pad6C[0x84]; vu0_q vF0; } A_003967C8;
typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x30]; vu0_q vA0; vu0_q vB0; s32 fC0; } P_003967C8;
extern void moby_set_state(void *, s32, s32);
extern void moby_record_motion(void *, void *, void *, void *);
extern void tie_follow_moby(void *, void *, s32);
/* Keeps data in pvars in step with a moving, turning moby: passes its movement and old and new
   rotation to `moby_record_motion` and `tie_follow_moby`, then remembers the current position and
   rotation. */
void moby_motion_and_light_update(void *moby_arg) {
    A_003967C8 *moby = moby_arg;
    P_003967C8 *pvars = *(P_003967C8 **)((u8 *)moby_arg + 0x68);
    vu0_v4 movement;
    if (*(u8 *)((u8 *)moby_arg + 0x20) == 0) {
        pvars->vA0 = moby->v10;
        pvars->vB0 = moby->vF0;
        moby_set_state(moby_arg, 1, -1);
    }
    vec_sub_ba(&movement, &moby->v10, &pvars->vA0);
    moby_record_motion(pvars->b30, &movement, &pvars->vB0, &moby->vF0);
    tie_follow_moby(moby_arg, pvars->b70, pvars->fC0);
    pvars->vA0 = moby->v10;
    pvars->vB0 = moby->vF0;
}
/* localdecomp:end func_L03_003967C8 */

/* localdecomp:start func_L03_00396860 */
/* PAL port of the NTSC-U match src/us/levels/func_L03_003951E8.c */
#include "vu0.h"


extern u8 *moby_array;
extern u128_t *map_path_table[];
extern s32 game_mode_current;
extern void patroller_init(u8 *self);
extern s32 game_mode_in_cutscene(void);
extern void patroller_carry_passenger(void *);
extern s32 walker_step_facing_point(void *, void *);
extern s32 patroller_avoid_watched(void *);
extern s32 moby_damageable(void);
extern void patroller_set_anim(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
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
void patroller_update(PatrollerMoby *moby) {
    PatrollerVars *pvars;
    PatrolPath *node_path;
    PatrolPath *walk_path;
    s32 walk_flags;
    PatrollerMoby *other_walker;
    s32 wanted_direction;
    f32 yaw;
    f32 distance;

    if (moby->b20 == 0) {
        patroller_init(moby);
    }
    if (moby != 0 && moby->b20 != 0xFE && moby->b20 != 0xFD) {
        pvars = moby->st;
        if (game_mode_current == 2) {
            moby->b31 = 0;
            moby->h34 = moby->h34 | 1;
            ((PatrollerMoby *)moby_array)[pvars->f140].h34 = ((PatrollerMoby *)moby_array)[pvars->f140].h34 | 1;
            ((PatrollerMoby *)moby_array)[pvars->f140].b31 = 0;
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            moby->b31 = 1;
            moby->h34 = moby->h34 & 0xFFFE;
            ((PatrollerMoby *)moby_array)[pvars->f140].h34 = ((PatrollerMoby *)moby_array)[pvars->f140].h34 & 0xFFFE;
            ((PatrollerMoby *)moby_array)[pvars->f140].b31 = 1;
        }
        if (moby->h34 & 2) {
            return;
        }
        patroller_carry_passenger(moby);
        switch (moby->b20) {
        case 1:
            break;
        case 2:
            walk_flags = walker_step_facing_point(moby, &pvars->v120);
            patroller_avoid_watched(moby);
            if (pvars->fB4 != 0) {
                if (pvars->f148 != -1 && pvars->fB4 == ((PatrollerMoby *)moby_array) + pvars->f148) {
                    goto walk;
                }
                if (pvars->f158 != -1 && pvars->fB4 == ((PatrollerMoby *)moby_array) + pvars->f158) {
                    goto walk;
                }
                if (moby_damageable() == 0) {
                    pvars->f174 = pvars->fB4;
                    patroller_set_anim(moby, 6, 0, 10);
                    moby_set_state(moby, 5, -1);
                    return;
                }
            }
        walk:
            if (walk_flags & 0x80) {
                walk_path = (PatrolPath *)map_path_table[pvars->f14C];
                pvars->h15C = pvars->h15C + pvars->h15E;
                if (pvars->h15C >= walk_path->n) {
                    pvars->h15C = walk_path->n - 2;
                    pvars->h15E = -1;
                }
                if (pvars->h15C < 0) {
                    pvars->h15C = 1;
                    pvars->h15E = 1;
                }
                pvars->v120 = *(&walk_path->pt[0] + pvars->h15C);
                pvars->v130 = moby->v0C0;
                if (patroller_other_ahead(moby) < 0.0f) {
                    moby_set_state(moby, 3, -1);
                    return;
                }
            }
            break;
        case 5:
            distance = dist2_xy(&pvars->f174->x, &moby->x);
            if (!(16.0f < distance)) {
                if (patroller_avoid_watched(moby) == 0) {
                    break;
                }
            }
            patroller_set_anim(moby, 2, 0, 8);
            moby_set_state(moby, 2, -1);
            return;
        case 3:
            if (moby->b42 == 2) {
                yaw = fast_atan2(pvars->v120.x - moby->x, pvars->v120.y - moby->y);
                walker_step_in_place_yaw(moby, yaw);
                distance = angle_between(yaw, moby->fF8);
                if (distance < 0.08726646f) {
                    if (moby->b43 != 0) {
                        moby_anim_blend(moby, 0, 0, 7);
                    }
                }
            } else {
                walker_step_in_place(moby);
            }
            if (patroller_other_ahead(moby) >= 0.0f) {
                if (pvars->b179 ? pvars->h15E == 1 : pvars->h15E == -1) {
                    goto fin3;
                }
                pvars->h17A = 42;
                moby_set_state(moby, 4, -1);
                return;
            }
            other_walker = ((PatrollerMoby *)moby_array) + pvars->f148;
            if (other_walker->b20 != 3) {
                return;
            }
            wanted_direction = pvars->h15C < other_walker->st->h15C ? 1 : -1;
            if (wanted_direction != pvars->h15E) {
                node_path = (PatrolPath *)map_path_table[pvars->f14C];
                pvars->h15E = wanted_direction;
                pvars->h15C = pvars->h15C + wanted_direction;
                if (pvars->h15C >= node_path->n) {
                    pvars->h15C = node_path->n - 2;
                    pvars->h15E = -1;
                }
                if (pvars->h15C < 0) {
                    pvars->h15C = 1;
                    pvars->h15E = 1;
                }
                pvars->v120 = *(&node_path->pt[0] + pvars->h15C);
            }
        fin3:
            if (moby->b43 != 2) {
                moby_anim_blend(moby, 2, 0, 7);
            }
            moby_set_state(moby, 2, -1);
            return;
        case 4:
            if (moby->b42 == 2) {
                yaw = fast_atan2(pvars->v120.x - moby->x, pvars->v120.y - moby->y);
                walker_step_in_place_yaw(moby, yaw);
                distance = angle_between(yaw, moby->fF8);
                if (distance < 0.08726646f) {
                    if (moby->b43 != 0) {
                        moby_anim_blend(moby, 0, 0, 7);
                    }
                }
            } else {
                walker_step_in_place(moby);
            }
            if (timer_tick_short(&pvars->h17A) != 0) {
                if (moby->b43 != 2) {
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
/* PAL port of the NTSC-U match src/us/levels/func_L03_00395788.c */


extern u8 story_flag_08[];
extern u8 *moby_array;
extern u128_t *map_path_table[];
__asm__(".extern D_L03_001DF99C, 16");

extern void moby_remove(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void patroller_set_anim(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);

/* First-frame setup of the patroller: removes it and its passenger when `story_flag_08` selects the
   other variant, otherwise puts it on the first node of its path with walking parameters. */
void patroller_init(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *path;
    s32 path_index;

    if (story_flag_08[0] == 0) {
        if (pvars[0x17C] == 1) {
            moby_remove(moby);
            moby_remove(moby_array + (*(s32 *)(pvars + 0x140) << 8));
            return;
        }
    } else {
        if (pvars[0x17C] == 2) {
            moby_remove(moby);
            moby_remove(moby_array + (*(s32 *)(pvars + 0x140) << 8));
            return;
        }
    }
    path_index = *(s32 *)(pvars + 0x14C);
    if (path_index != -1) {
        path = map_path_table[path_index];
        if (*(s32 *)path >= 2) {
            *(s32 *)(pvars + 0x170) = 0;
            *(s16 *)(pvars + 0x15E) = 1;
            *(s16 *)(pvars + 0x15C) = 1;
            *(s128 *)(moby + 0x10) = *(s128 *)(path + 0x10);
            *(f32 *)(moby + 0x18) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
            *(s128 *)(pvars + 0x120) = *(s128 *)(path + 0x10 + (*(s16 *)(pvars + 0x15C) << 4));
            *(f32 *)(pvars + 0x30) = 0.6f;
            *(f32 *)(pvars + 0x38) = 1.0f;
            *(f32 *)(pvars + 0x34) = 0.4f;
            *(f32 *)(pvars + 0x3C) = 1.0f;
            *(f32 *)(pvars + 0x50) = 0.0050265486f;
            *(f32 *)(pvars + 0x40) = 1.4835298f;
            *(f32 *)(pvars + 0x60) = 0.34906584f;
            *(f32 *)(pvars + 0x5C) = 0.00392f;
            *(f32 *)(pvars + 0x64) = 0.01f;
            *(f32 *)(pvars + 0x58) = 0.050000004f;
            *(f32 *)(pvars + 0x4C) = 0.25132743f;
            *(f32 *)(pvars + 0x54) = 0.0050265486f;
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
typedef struct { u8 b[0x100]; } E_00396FF0;
typedef struct { u8 pad0[0x140]; s32 idx; } S_00396FF0;
typedef struct { u8 pad0[0x10]; f32 pos[4]; u8 pad1[0x11]; u8 on; u8 pad2[0x35]; S_00396FF0 *p; u8 pad3[0x8c]; f32 f; } A_00396FF0;
extern E_00396FF0 *moby_array_00396FF0;
extern E_00396FF0 *moby_array_sda;
__asm__(".extern D_001DF99C_sda, 4");
extern u8 game_camera_position[];
extern void moby_point_position(void *, s32, void *);
extern void angle_approach(void *, void *, s32, f32, f32, f32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
/* Keeps the passenger moby attached to the patroller's point 0 and turned with it, and
   ground-probes both when they are near the camera. */
void patroller_carry_passenger(void *moby_arg) {
    A_00396FF0 *moby = moby_arg;
    S_00396FF0 *pvars = moby->p;
    moby_point_position(moby, 0, moby_array_00396FF0[pvars->idx].b + 0x10);
    angle_approach(moby_array_00396FF0[pvars->idx].b + 0xF8, (u8 *)pvars + 0x144, 0, moby->f, 0.0025132743f, 0.0025132743f, 0.12566371f);
    if (moby->on) {
        if (vec_distance_squared(game_camera_position, moby->pos) < 576.0f) {
            moby_ground_probe(moby);
            ((u8 *)moby)[0x6F] = 0x16;
        }
    }
    {
        E_00396FF0 *passenger;
        if (moby_array_00396FF0[pvars->idx].b[0x31]) {
            passenger = moby_array_00396FF0 + pvars->idx;
            if (vec_distance_squared(game_camera_position, passenger->b + 0x10) < 576.0f) {
                moby_ground_probe(moby_array_sda[pvars->idx].b);
                moby_array_00396FF0[pvars->idx].b[0x6F] = 0x16;
            }
        }
    }
}
/* localdecomp:end func_L03_00396FF0 */

/* localdecomp:start func_L03_00397138 */
typedef struct { u8 pad0[0x140]; s32 idx; } S_00397138;
typedef struct { u8 pad0[0x43]; u8 st; u8 pad1[0x24]; S_00397138 *p; } A_00397138;
extern u8 *moby_array;
extern void moby_anim_blend(void *, s32, s32, s32);
/* Changes the animation of both the patroller and its passenger, unless the patroller already
   plays it. */
void patroller_set_anim(void *moby, s32 anim, s32 start_frame, s32 blend) {
    A_00397138 *walker = moby;
    S_00397138 *pvars;
    if (walker->st != anim) {
        pvars = walker->p;
        moby_anim_blend(moby, anim, start_frame, blend);
        moby_anim_blend(moby_array + (pvars->idx << 8), anim, start_frame, blend);
    }
}
/* localdecomp:end func_L03_00397138 */

/* localdecomp:start func_L03_003971B0 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 v10; u8 pad20[0x48]; u8 *p68; } A_003971B0;
typedef struct { u8 pad0[0x10]; vu0_v4 v10; } E_003971B0;
typedef struct { u8 pad0[0x120]; vu0_v4 v120; vu0_v4 v130; u8 pad140[8]; s32 i148; u8 pad14C[0x12]; s16 h15E; u8 pad160[0x19]; u8 b179; } P_003971B0;
extern f32 vec3_dot(void *, void *);
/* Returns a value that is positive when the other patroller (pvars+0x148) is ahead in the
   walking direction, and 0 when there is none. */
f32 patroller_other_ahead(void *moby_arg) {
    A_003971B0 *moby = moby_arg;
    P_003971B0 *pvars = (P_003971B0 *)moby->p68;
    vu0_v4 to_other;
    vu0_v4 to_goal;
    E_003971B0 *other;
    if (pvars->i148 != -1) {
        other = (E_003971B0 *)moby_array_sda[pvars->i148].b;
        vec_sub_ba(&to_other, &other->v10, &moby->v10);
        if (pvars->b179 != 0 ? pvars->h15E == 1 : pvars->h15E == -1) {
            vec_sub_ab(&to_goal, &pvars->v120, &moby->v10);
            return vec3_dot(&to_other, &to_goal);
        }
        return vec3_dot(&to_other, &pvars->v130) + 0.1f;
    }
    return 0.0f;
}
/* localdecomp:end func_L03_003971B0 */

/* localdecomp:start func_L03_00397260 */
typedef struct {
    char pad0[0x120];
    u128_t v120;
    char pad130[0x18];
    int i148;
    int i14C;
    int i150;
    int i154;
    char pad158[4];
    short s15C;
    short s15E;
} S_00397260;
typedef struct {
    char pad0[0x68];
    S_00397260 *p68;
} O_00397260;
extern u128_t *map_path_table[];
__asm__(".extern D_L03_0021D8C0, 16");
extern u8 *moby_array;
extern f32 patroller_watched_on_path(void *);
extern void patroller_set_direction(void *, int, int);

/* If the watched moby is on the patroller's stretch of path, turns the walk direction away from
   it, tells the other patroller and returns 1. */
int patroller_avoid_watched(void *moby) {
    O_00397260 *walker = moby;
    S_00397260 *pvars = walker->p68;
    u128_t *path = map_path_table[pvars->i14C];
    int previous_node, node;
    f32 side;
    if (pvars->i150 != -1) {
        node = pvars->s15C;
        previous_node = node - pvars->s15E;
        if (node >= pvars->i150) {
            if (pvars->i154 >= node) {
                side = patroller_watched_on_path(moby);
                if (side != 0.0f) {
                    if (side > 0.0f) {
                        pvars->s15E = -1;
                        pvars->s15C = previous_node < pvars->s15C ? previous_node : pvars->s15C;
                    } else if (side < 0.0f) {
                        pvars->s15E = 1;
                        pvars->s15C = pvars->s15C < previous_node ? previous_node : pvars->s15C;
                    }
                    pvars->v120 = path[pvars->s15C + 1];
                    if (pvars->i148 != -1) patroller_set_direction(moby_array + (pvars->i148 << 8), pvars->s15C, pvars->s15E);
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
    int i14C;
    int i150;
    int i154;
    int i158;
} S_00397390;
typedef struct { s32 count; s32 pad4[3]; u128_t pts[1]; } P_00397390;
typedef struct { char pad0[0x10]; vu0_v4 pos; char pad20[0x48]; S_00397390 *p68; } O_00397390;
extern u128_t *map_path_table[];
__asm__(".extern D_L03_0021D8C0, 16");
extern u8 *moby_array;
extern int world_up_axis_phoenix;
__asm__(".extern D_L03_001D9BE0, 16");
extern f32 vec3_dot(void *, void *);
extern void vec3_cross(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);

/* Tests whether the watched moby is within a 4-unit-wide band around the patroller's path
   segment and returns its signed distance along that segment from the patroller, or 0. Only the
   first valid segment of the range is tested. */
f32 patroller_watched_on_path(void *moby_arg) {
    O_00397390 *moby = moby_arg;
    S_00397390 *pvars = moby->p68;
    P_00397390 *path;
    u8 *watched;
    int i;
    if (pvars->i158 != -1 && pvars->i14C != -1) {
        path = (P_00397390 *)map_path_table[pvars->i14C];
        watched = moby_array + (pvars->i158 << 8);
        for (i = pvars->i150; i < pvars->i154; i++) {
            if (i >= 0 && i + 1 < path->count) {
                vu0_v4 start;
                vu0_v4 segment;
                vu0_v4 normal;
                vu0_v4 offset;
                vu0_v4 corner;
                f32 r;
                u128_t *cur = &path->pts[i];
                *(u128_t *)&start = *cur;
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
                vec_sub_ab(&offset, watched + 0x10, &moby->pos);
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
    u128_t v120;
    char pad130[0x1C];
    int i14C;
    char pad150[0xC];
    short s15C;
    short s15E;
} S_003975A8;
typedef struct {
    char pad0[0x68];
    S_003975A8 *p68;
    char pad6C[0x3E];
    short sAA;
} O_003975A8;
extern u128_t *map_path_table[];
__asm__(".extern D_L03_0021D8C0, 16");

/* For a moby of class 0x18DE with a path, sets its walk direction and node and the matching goal
   point, if the direction differs. */
void patroller_set_direction(void *moby, int node, int direction) {
    O_003975A8 *walker = moby;
    S_003975A8 *pvars;
    if (walker->sAA == 0x18DE) {
        pvars = walker->p68;
        if (pvars->i14C != -1 && pvars->s15E != direction) {
            u128_t *path = map_path_table[pvars->i14C];
            pvars->s15E = direction;
            pvars->s15C = node;
            pvars->v120 = path[node + 1];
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
extern void moby_set_state(void *, s32, s32);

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
extern u8 D_001DE308_sda[4];
__asm__(".extern D_001DE308_sda, 4");
extern u8 item_owned_flags[8];
/* Returns 1 if vid-comic issue i (probably) is available, going by `item_owned_flags` for its level. */
s32 vidcomic_issue_found(s32 issue) { return item_owned_flags[D_001DE308_sda[issue]] != 0; }
/* localdecomp:end func_L03_00397650 */
