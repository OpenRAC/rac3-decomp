#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/globals_gameplay.h"
#include "structs/enemy.h"

extern f32 vec_distance_squared(void *a, void *b);
extern u8 *moby_get_guber(void *);

/* localdecomp:start func_L40_004269C0 */
#include "vu0.h"


extern struct SiegeMatchState siege_match_state_us;
extern u8 scramble_table_us[];
extern f32 *moby_damage_record_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);

/*
 * Tracks the target with the turret's barrel: takes the target's position (a player aimed at
 * slightly ahead, or at the player's lowered hit point when he is in the state 4 or +0x24FD set),
 * smooths it from the last frame's (faster with the team's node share `siege_match_state` +0x00)
 * and sets the aim angles pVar +0xE0 (pitch, clamped to +-0.61 rad) and +0xE8 (yaw), then drives
 * the joint layer. With no target it levels the barrel.
 * @param turret the turret moby.
 */
void gatling_aim_step_us(struct Moby *a0) {
    vu0_v4 pos;
    vu0_v4 old;
    vu0_v4 d;
    u32 buf[2];
    struct GatlingAimStepVars *v;
    struct DamageRecord *dmg;
    u8 *g;
    u8 *r;
    f32 f;
    f32 s;
    s32 x;

    v = a0->pvar;
    if (&v->unk_230->bsphere != 0 && v->unk_2A0 == 0) {
        g = 0;
        dmg = moby_damage_record_us(&v->unk_230->bsphere);
        pos = *(vu0_v4 *)&v->unk_230->position;
        r = moby_get_guber(&v->unk_230->bsphere);
        if (r != 0 && (r[3] & 0xF) == 0) {
            g = r;
        }
        f = 0.0f;
        if (dmg != 0 && g != 0) {
            vec_scale_us(&d, &v->unk_230->matrix[2], dmg->aim_height * -0.4f);
            vec_add_ab(&pos, &pos, &d);
            {
                u8 *p = g + 0x19E4;
                u8 *b;
                s32 m;
                s32 k;
                s32 n;
                s32 i;
                long t;

                t = *p;
                x = 0;
                if (t != 0) {
                    n = *p;
                    m = n + 1;
                    k = ((s32)p - n) & 7;
                    b = (u8 *)buf;
                    for (i = 0; i < 40; i += 5) {
                        *b++ = scramble_table_us[m + ((k + i) & 7) * 255];
                    }
                    buf[0] ^= (u32)p;
                    buf[1] ^= buf[0];
                    x = buf[1];
                }
            }
            if ((x ^ 4) == 0 || g[0x24FD] != 0) {
                f = -0.25f;
            }
        }
        old = pos;
        if (vec_distance_squared(&v->unsmoothed_point, &pos) < 0.0001f) {
            if (dmg != 0) {
                pos = *(vu0_v4 *)&v->unk_230->position;
                vec_scale_us(&d, &v->unk_230->matrix[2], dmg->aim_height + f);
            } else {
                v->aim_point.x = v->unk_230->bsphere.x * 0.0009765625f;
                v->aim_point.y = v->unk_230->bsphere.y * 0.0009765625f;
                v->aim_point.z = v->unk_230->bsphere.z * 0.0009765625f;
                v->aim_point.w = 0.0f;
                goto store;
            }
        } else {
            vec_sub_ab(&d, &pos, &v->unsmoothed_point);
            f = 1.0f;
            s = siege_match_state_us.unk_1F8[v->unk_27C] * 4.5f;
            if (s < f) {
                s = f;
            }
            vec_scale_us(&d, &d, s);
            if (g != 0) {
                if (f < d.z) {
                    d.z = f;
                } else if (d.z < -1.0f) {
                    d.z = -1.0f;
                }
            }
        }
        vec_add_ab(&pos, &pos, &d);
store:
        *(vu0_v4 *)&v->unsmoothed_point = old;
        *(vu0_v4 *)&v->aim_point = pos;
        moby_point_position_us(a0, 0, &d);
        v->unk_E0.x = -fast_atan2_us(vec_distance_xy_us(&v->aim_point, &d), d.z - v->aim_point.z);
        v->unk_E0.z = angle_add_us(fast_atan2_us(d.x - v->aim_point.x, d.y - v->aim_point.y),
                               -(a0->rotation.z - 1.5707964f));
        if (DEG_TO_RAD(35.0f) < v->unk_E0.x) {
            v->unk_E0.x = DEG_TO_RAD(35.0f);
        }
        if (v->unk_E0.x < -DEG_TO_RAD(35.0f)) {
            v->unk_E0.x = -DEG_TO_RAD(35.0f);
        }
    } else {
        qzero(&v->unk_E0.x);
    }
    joint_layer_drive(a0, &v->unk_00[128], 0, v->unk_274 + siege_match_state_us.unk_1F8[v->unk_27C] * 0.009f,
                      v->damping);
}
/* localdecomp:end func_L40_004269C0 */
