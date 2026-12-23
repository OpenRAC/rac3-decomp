#include "common.h"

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
extern f32 D_L39_0024B3E0;
extern f32 D_L39_0024B3FC;
extern f32 D_L39_0024B400;
extern T_0055F8D8 D_L39_00352940;
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L39_0061D7B0(void *);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038CED8(void *);

/* Computes the turret's aim yaw and pitch towards its target, leading a moving hero by his
   velocity scaled by distance over shot speed; turrets with pvars +0x230 set (probably the
   anti-vehicle ones) have their pitch clamped. */
void func_L39_0055F8D8(void *turret, u8 *vars) {
    V_0055F8D8 muzzle;
    V_0055F8D8 aim_point;
    V_0055F8D8 delta;
    V_0055F8D8 target_pos;
    u8 *guber;
    u8 *hero;
    f32 shot_speed;
    f32 team_bonus;
    f32 distance;
    s32 i;

    hero = 0;
    target_pos.x = ((f32 *)*(void **)(vars + 0x220))[0] * 0.0009765625f;
    target_pos.y = ((f32 *)*(void **)(vars + 0x220))[1] * 0.0009765625f;
    target_pos.z = ((f32 *)*(void **)(vars + 0x220))[2] * 0.0009765625f;
    target_pos.w = 0;
    func_003C2F58(turret, 2, &muzzle);
    aim_point = target_pos;
    guber = func_L39_0061D7B0(*(void **)(vars + 0x220));
    if (guber != 0 && (guber[3] & 0xF) == 0) {
        hero = guber;
    }
    if (hero != 0) {
        shot_speed = 23.0f;
        if (func_L01_0040E548(&target_pos, &muzzle) < 4.0f) {
            shot_speed = 15.0f;
        }
        shot_speed = shot_speed + shot_speed * *(f32 *)(vars + 0x218);
        i = *(s32 *)(vars + 0x22C);
        if (i >= 0) {
            team_bonus = D_L39_00352940.f1F8[i];
        } else {
            team_bonus = 0.0f;
        }
        distance = func_0038CF00(&target_pos, &muzzle);
        func_0038CE20(&delta, hero + 0x140, distance / (shot_speed * 0.020000001f));
        func_0038CE20(&delta, &delta, team_bonus);
        vec_add_ab(&aim_point, &aim_point, &delta);
    }
    vec_sub_ab(&delta, &aim_point, &muzzle);
    *(f32 *)(vars + 0x210) = func_0038DAB8(func_0038D160(delta.x, delta.y), D_L39_0024B3E0 * 0.017453292f);
    *(f32 *)(vars + 0x214) = -func_0038D160(func_0038CED8(&delta), delta.z);
    if (*(s32 *)(vars + 0x230) != 0) {
        if (D_L39_0024B400 < *(f32 *)(vars + 0x214)) {
            *(f32 *)(vars + 0x214) = D_L39_0024B400;
        }
        if (*(f32 *)(vars + 0x214) < D_L39_0024B3FC) {
            *(f32 *)(vars + 0x214) = D_L39_0024B3FC;
        }
    }
}
/* localdecomp:end func_L39_0055F8D8 */
