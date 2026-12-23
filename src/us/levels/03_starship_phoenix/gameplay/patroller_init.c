#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L03_003951E8 */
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

extern PatrollerMoby *moby_array_us;
extern PatrolPath *map_path_table_phoenix_us[];
extern s32 D_L03_001D6694_003951E8;
extern void patroller_init(void *);
extern s32 game_mode_in_cutscene(void);
extern void patroller_carry_passenger(void *);
extern s32 walker_step_facing_point(void *, void *);
extern s32 patroller_avoid_watched(void *);
extern s32 moby_damageable(void);
extern void patroller_set_anim(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 patroller_other_ahead(void *);
extern f32 dist2_xy(void *, void *);
extern f32 func_00388A28(f32, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern f32 func_00389468(f32, f32);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void walker_step_in_place(void *);
extern s32 func_003883C8(void *);

/* Updates a walking NPC moby on a path: switches between states (idle, walk, turn, wait) using path
 * points, atan2 and angle_between to face the next point, and changes its state with
 * moby_set_state. */
void patroller_update_us(PatrollerMoby *o) {
    PatrollerVars *s;
    PatrolPath *path;
    PatrolPath *path2;
    s32 flags;
    PatrollerMoby *other;
    s32 dir;
    f32 ang;
    f32 d;

    if (o->b20 == 0) {
        patroller_init(o);
    }
    if (o != 0 && o->b20 != 0xFE && o->b20 != 0xFD) {
        s = o->st;
        if (D_L03_001D6694_003951E8 == 2) {
            o->b31 = 0;
            o->h34 = o->h34 | 1;
            moby_array_us[s->f140].h34 = moby_array_us[s->f140].h34 | 1;
            moby_array_us[s->f140].b31 = 0;
            return;
        }
        if (game_mode_in_cutscene() == 0) {
            o->b31 = 1;
            o->h34 = o->h34 & 0xFFFE;
            moby_array_us[s->f140].h34 = moby_array_us[s->f140].h34 & 0xFFFE;
            moby_array_us[s->f140].b31 = 1;
        }
        if (o->h34 & 2) {
            return;
        }
        patroller_carry_passenger(o);
        switch (o->b20) {
        case 1:
            break;
        case 2:
            flags = walker_step_facing_point(o, &s->v120);
            patroller_avoid_watched(o);
            if (s->fB4 != 0) {
                if (s->f148 != -1 && s->fB4 == moby_array_us + s->f148) {
                    goto walk;
                }
                if (s->f158 != -1 && s->fB4 == moby_array_us + s->f158) {
                    goto walk;
                }
                if (moby_damageable() == 0) {
                    s->f174 = s->fB4;
                    patroller_set_anim(o, 6, 0, 0xC);
                    moby_set_state(o, 5, -1);
                    return;
                }
            }
        walk:
            if (flags & 0x80) {
                path2 = map_path_table_phoenix_us[s->f14C];
                s->h15C = s->h15C + s->h15E;
                if (s->h15C >= path2->n) {
                    s->h15C = path2->n - 2;
                    s->h15E = -1;
                }
                if (s->h15C < 0) {
                    s->h15C = 1;
                    s->h15E = 1;
                }
                s->v120 = *(&path2->pt[0] + s->h15C);
                s->v130 = o->v0C0;
                if (patroller_other_ahead(o) < 0.0f) {
                    moby_set_state(o, 3, -1);
                    return;
                }
            }
            break;
        case 5:
            d = dist2_xy(&s->f174->x, &o->x);
            if (!(16.0f < d)) {
                if (patroller_avoid_watched(o) == 0) {
                    break;
                }
            }
            patroller_set_anim(o, 2, 0, 0xA);
            moby_set_state(o, 2, -1);
            return;
        case 3:
            if (o->b42 == 2) {
                ang = func_00388A28(s->v120.x - o->x, s->v120.y - o->y);
                walker_step_in_place_yaw(o, ang);
                d = func_00389468(ang, o->fF8);
                if (d < 0.08726646f) {
                    if (o->b43 != 0) {
                        func_003BE4F0(o, 0, 0, 8);
                    }
                }
            } else {
                walker_step_in_place(o);
            }
            if (patroller_other_ahead(o) >= 0.0f) {
                if (s->b179 ? s->h15E == 1 : s->h15E == -1) {
                    goto fin3;
                }
                s->h17A = 0x32;
                moby_set_state(o, 4, -1);
                return;
            }
            other = moby_array_us + s->f148;
            if (other->b20 != 3) {
                return;
            }
            dir = s->h15C < other->st->h15C ? 1 : -1;
            if (dir != s->h15E) {
                path = map_path_table_phoenix_us[s->f14C];
                s->h15E = dir;
                s->h15C = s->h15C + dir;
                if (s->h15C >= path->n) {
                    s->h15C = path->n - 2;
                    s->h15E = -1;
                }
                if (s->h15C < 0) {
                    s->h15C = 1;
                    s->h15E = 1;
                }
                s->v120 = *(&path->pt[0] + s->h15C);
            }
        fin3:
            if (o->b43 != 2) {
                func_003BE4F0(o, 2, 0, 8);
            }
            moby_set_state(o, 2, -1);
            return;
        case 4:
            if (o->b42 == 2) {
                ang = func_00388A28(s->v120.x - o->x, s->v120.y - o->y);
                walker_step_in_place_yaw(o, ang);
                d = func_00389468(ang, o->fF8);
                if (d < 0.08726646f) {
                    if (o->b43 != 0) {
                        func_003BE4F0(o, 0, 0, 8);
                    }
                }
            } else {
                walker_step_in_place(o);
            }
            if (func_003883C8(&s->h17A) != 0) {
                if (o->b43 != 2) {
                    func_003BE4F0(o, 2, 0, 8);
                }
                moby_set_state(o, 2, -1);
            }
            break;
        }
    }
}
/* localdecomp:end func_L03_003951E8 */
