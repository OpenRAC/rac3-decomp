#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `lobber_enemy_aim_landing` in
 * src/levels/03_starship_phoenix/enemies/lobber_enemy_approach.c. Constants changed from PAL to
 * NTSC-U: 0.904 -> 0.92.
 */
void moby_point_position_us(void *, s32, void *);
void vec_set_length_us(void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
void moby_point_position_us(void *, s32, void *);
void vec_set_length_us(void *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
void moby_point_position_us(void *, s32, void *);
void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L03_0039FCE8 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad0[0x130];
    /* 0x130 */ struct TargetInfo target_info;
    /* 0x150 */ u8 unk_150[0x1B0];
    /* 0x300 */ void *moby;
} LobberAimVars;
extern f32 vec_length_us(void *);
extern f32 raycast_down_height_us(void *, s32, s32, f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);

/* Computes a follow position: from a point on the object's path it takes the XY offset from the
 * stored position, clamps its length to 4..6, adds it back, sets Z from `raycast_down_height_front`, and writes
 * or eases the result into out. */
void lobber_enemy_aim_landing_us(struct Moby *a, void *out, void *opt, s32 flag) {
    LobberAimVars *p = a->pvar;
    vu0_v4 v0;
    vu0_v4 d;
    vu0_v4 pos;
    vu0_v4 t;
    f32 len;
    u8 f = flag;
    pos = p->target_info.position;
    moby_point_position_us(p->moby, 0, &v0);
    if (opt != 0) *(vu0_v4 *)opt = v0;
    vec_sub_ab(&d, &pos, &v0);
    d.z = 0;
    len = vec_length_us(&d);
    if (len > 6.0f) len = 6.0f;
    else if (len < 4.0f) len = 4.0f;
    vec_set_length_us(&pos, &d, len);
    vec_add_ab(&pos, &v0, &pos);
    pos.z = raycast_down_height_us(&pos, 0, 0, 0.5f);
    if (f != 0) {
        *(vu0_v4 *)out = pos;
    } else {
        t = *(vu0_v4 *)out;
        math_lerp_vec4_us(out, &pos, &t, 0.920000017f);
    }
}
/* localdecomp:end func_L03_0039FCE8 */
