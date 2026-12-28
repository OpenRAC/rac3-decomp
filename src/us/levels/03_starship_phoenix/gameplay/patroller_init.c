#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L03_003951E8 */

extern struct Moby *moby_array_us;
extern struct MapPathTable *map_path_table_phoenix_us[];
extern s32 D_L03_001D6694_003951E8;
extern void patroller_init_us(void *);
extern s32 game_mode_in_cutscene(void);
extern void patroller_carry_passenger_us(void *);
extern s32 walker_step_facing_point(void *, void *);
extern s32 patroller_avoid_watched(void *);
extern s32 moby_damageable(void);
extern void patroller_set_anim(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 patroller_other_ahead(void *);
extern f32 dist2_xy(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern f32 angle_between_us(f32, f32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void walker_step_in_place(void *);
extern s32 timer_tick_short_us(void *);

/* Updates a walking NPC moby on a path: switches between states (idle, walk, turn, wait) using path
 * points, atan2 and angle_between to face the next point, and changes its state with
 * moby_set_state. */
void patroller_update_us(struct Moby *o) {
    PatrollerInitPatrollerVars *s;
    struct MapPathTable *path;
    struct MapPathTable *path2;
    s32 flags;
    struct Moby *other;
    s32 dir;
    f32 ang;
    f32 d;

    if (o->state == 0) {
        patroller_init_us(o);
    }
    if (o != 0 && o->state != 0xFE && o->state != 0xFD) {
        s = o->pvar;
        if (D_L03_001D6694_003951E8 == 2) {
            o->in_view = 0;
            o->mode_flags = o->mode_flags | 1;
            moby_array_us[s->moby_index].mode_flags = moby_array_us[s->moby_index].mode_flags | 1;
            moby_array_us[s->moby_index].in_view = 0;
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            o->in_view = 1;
            o->mode_flags = o->mode_flags & 0xFFFE;
            moby_array_us[s->moby_index].mode_flags = moby_array_us[s->moby_index].mode_flags & 0xFFFE;
            moby_array_us[s->moby_index].in_view = 1;
        }
        if (o->mode_flags & 2) {
            return;
        }
        patroller_carry_passenger_us(o);
        switch (o->state) {
        case 1:
            break;
        case 2:
            flags = walker_step_facing_point(o, &s->point);
            patroller_avoid_watched(o);
            if (s->walker.contact_moby != 0) {
                if (s->unk_148 != -1 && s->walker.contact_moby == moby_array_us + s->unk_148) {
                    goto walk;
                }
                if (s->unk_158 != -1 && s->walker.contact_moby == moby_array_us + s->unk_158) {
                    goto walk;
                }
                if (moby_damageable() == 0) {
                    s->unk_174 = s->walker.contact_moby;
                    patroller_set_anim(o, 6, 0, 0xC);
                    moby_set_state(o, 5, -1);
                    return;
                }
            }
        walk:
            if (flags & 0x80) {
                path2 = map_path_table_phoenix_us[s->map_path_index];
                s->unk_15C = s->unk_15C + s->unk_15E;
                if (s->unk_15C >= path2->count) {
                    s->unk_15C = path2->count - 2;
                    s->unk_15E = -1;
                }
                if (s->unk_15C < 0) {
                    s->unk_15C = 1;
                    s->unk_15E = 1;
                }
                s->point = *(&path2->pts[0] + s->unk_15C);
                s->unk_130 = o->matrix[0];
                if (patroller_other_ahead(o) < 0.0f) {
                    moby_set_state(o, 3, -1);
                    return;
                }
            }
            break;
        case 5:
            d = dist2_xy(&s->unk_174->position.x, &o->position.x);
            if (16.0f < d) {
            } else {
                if (patroller_avoid_watched(o) == 0) {
                    break;
                }
            }
            patroller_set_anim(o, 2, 0, 0xA);
            moby_set_state(o, 2, -1);
            return;
        case 3:
            if (o->prev_seq == 2) {
                ang = fast_atan2_us(s->point.x - o->position.x, s->point.y - o->position.y);
                walker_step_in_place_yaw(o, ang);
                d = angle_between_us(ang, o->rotation.z);
                if (d < DEG_TO_RAD(5.0f)) {
                    if (o->cur_seq != 0) {
                        moby_anim_blend_us(o, 0, 0, 8);
                    }
                }
            } else {
                walker_step_in_place(o);
            }
            if (patroller_other_ahead(o) >= 0.0f) {
                if (s->unk_179 ? s->unk_15E == 1 : s->unk_15E == -1) {
                    goto fin3;
                }
                s->timer = 0x32;
                moby_set_state(o, 4, -1);
                return;
            }
            other = moby_array_us + s->unk_148;
            if (other->state != 3) {
                return;
            }
            dir = s->unk_15C < ((PatrollerInitPatrollerVars *)other->pvar)->unk_15C ? 1 : -1;
            if (dir != s->unk_15E) {
                path = map_path_table_phoenix_us[s->map_path_index];
                s->unk_15E = dir;
                s->unk_15C = s->unk_15C + dir;
                if (s->unk_15C >= path->count) {
                    s->unk_15C = path->count - 2;
                    s->unk_15E = -1;
                }
                if (s->unk_15C < 0) {
                    s->unk_15C = 1;
                    s->unk_15E = 1;
                }
                s->point = *(&path->pts[0] + s->unk_15C);
            }
        fin3:
            if (o->cur_seq != 2) {
                moby_anim_blend_us(o, 2, 0, 8);
            }
            moby_set_state(o, 2, -1);
            return;
        case 4:
            if (o->prev_seq == 2) {
                ang = fast_atan2_us(s->point.x - o->position.x, s->point.y - o->position.y);
                walker_step_in_place_yaw(o, ang);
                d = angle_between_us(ang, o->rotation.z);
                if (d < DEG_TO_RAD(5.0f)) {
                    if (o->cur_seq != 0) {
                        moby_anim_blend_us(o, 0, 0, 8);
                    }
                }
            } else {
                walker_step_in_place(o);
            }
            if (timer_tick_short_us(&s->timer) != 0) {
                if (o->cur_seq != 2) {
                    moby_anim_blend_us(o, 2, 0, 8);
                }
                moby_set_state(o, 2, -1);
            }
            break;
        }
    }
}
/* localdecomp:end func_L03_003951E8 */
