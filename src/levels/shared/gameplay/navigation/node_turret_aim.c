#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0055F8D8 */
#include "vu0.h"
typedef struct { f32 x, y, z; s32 w; } __attribute__((aligned(16))) V_0055F8D8;
typedef struct {
    u8 pad0[0x1F8];
    f32 f1F8[1];
} T_0055F8D8;
__asm__(".extern D_L39_0024B3E0, 4");
__asm__(".extern D_L39_0024B3FC, 4");
__asm__(".extern D_L39_0024B400, 4");
extern f32 node_turret_yaw_offset;
extern f32 node_turret_pitch_min;
extern f32 node_turret_pitch_max;
extern T_0055F8D8 mp_score_table;
extern void moby_point_position(void *, s32, void *);
extern u8 *moby_get_guber(void *);
extern f32 vec_distance_squared(void *, void *);
extern f32 vec_distance(void *, void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 vec_length_xy(void *);

/* Computes the turret's aim yaw and pitch towards its target, leading a moving hero by his
   velocity scaled by distance over shot speed; turrets with pvars +0x230 set (probably the
   anti-vehicle ones) have their pitch clamped. */
void node_turret_aim(void *turret, u8 *vars) {
    V_0055F8D8 muzzle;
    V_0055F8D8 aim_point;
    V_0055F8D8 delta;
    V_0055F8D8 target_pos;
    u8 *guber;
    u8 *ratchet;
    f32 shot_speed;
    f32 team_bonus;
    f32 distance;
    s32 i;

    ratchet = 0;
    target_pos.x = ((f32 *)*(void **)(vars + 0x220))[0] * 0.0009765625f;
    target_pos.y = ((f32 *)*(void **)(vars + 0x220))[1] * 0.0009765625f;
    target_pos.z = ((f32 *)*(void **)(vars + 0x220))[2] * 0.0009765625f;
    target_pos.w = 0;
    moby_point_position(turret, 2, &muzzle);
    aim_point = target_pos;
    guber = moby_get_guber(*(void **)(vars + 0x220));
    if (guber != 0 && (guber[3] & 0xF) == 0) {
        ratchet = guber;
    }
    if (ratchet != 0) {
        shot_speed = 23.0f;
        if (vec_distance_squared(&target_pos, &muzzle) < 4.0f) {
            shot_speed = 15.0f;
        }
        shot_speed = shot_speed + shot_speed * *(f32 *)(vars + 0x218);
        i = *(s32 *)(vars + 0x22C);
        if (i >= 0) {
            team_bonus = mp_score_table.f1F8[i];
        } else {
            team_bonus = 0.0f;
        }
        distance = vec_distance(&target_pos, &muzzle);
        vec_scale(&delta, ratchet + 0x140, distance / (shot_speed * 0.020000001f));
        vec_scale(&delta, &delta, team_bonus);
        vec_add_ab(&aim_point, &aim_point, &delta);
    }
    vec_sub_ab(&delta, &aim_point, &muzzle);
    *(f32 *)(vars + 0x210) = angle_add(fast_atan2(delta.x, delta.y), node_turret_yaw_offset * 0.017453292f);
    *(f32 *)(vars + 0x214) = -fast_atan2(vec_length_xy(&delta), delta.z);
    if (*(s32 *)(vars + 0x230) != 0) {
        if (node_turret_pitch_max < *(f32 *)(vars + 0x214)) {
            *(f32 *)(vars + 0x214) = node_turret_pitch_max;
        }
        if (*(f32 *)(vars + 0x214) < node_turret_pitch_min) {
            *(f32 *)(vars + 0x214) = node_turret_pitch_min;
        }
    }
}
/* localdecomp:end func_L39_0055F8D8 */
