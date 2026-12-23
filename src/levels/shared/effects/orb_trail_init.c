#include "common.h"

/* declared by functions of L40_003DA2D0.c, which this file was cut from */
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);

/* localdecomp:start func_L40_003DA6A8 */
#include "vu0.h"

extern void func_0038CE20(void *, void *, f32);
extern void func_003C5278(void *, void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern s32 func_L39_005B43C8(s32, s32);

typedef struct { f32 x, y, z; } Vec3_003DA6A8;
typedef struct {
    u8 pad0[0x1C];
    s16 t0;
    s16 t1;
} S_003DA6A8;

/* Starts a trail orb on a target player: stores the target, sets state 3 and a 250 frame timer,
   and gives each of the four particles a curve end point on a circle around the line to the
   target and a random life of 20 to 80 ticks (scaled by 5/6). moby_addr is the orb moby passed
   as an integer; target has its position at +0xA0 and its up vector at +0x250. */
void func_L40_003DA6A8(s32 moby_addr, u8 *target) {
    u8 *moby = (u8 *)moby_addr;
    vu0_v4 side;
    vu0_v4 off;
    vu0_v4 dir;
    vu0_v4 aim_point;
    vu0_v4 normal;
    vu0_v4 half;
    vu0_v4 pos;
    u8 *pvars;
    u8 **particle_slot;
    u8 *particle;
    S_003DA6A8 *life;
    Vec3_003DA6A8 *particle_pos;
    Vec3_003DA6A8 *curve_end;
    Vec3_003DA6A8 *curve_start;
    s32 i;
    s32 ticks;

    pvars = *(u8 **)(moby + 0x68);
    *(u8 **)(pvars + 0x4C) = target;
    moby[0x20] = 3;
    *(s16 *)(pvars + 0x40) = 250;
    func_0038CE20(&aim_point, target + 0x250, -0.75f);
    vec_add_ba(&aim_point, target + 0xA0, &aim_point);
    func_0038CE20(&side, target + 0x250, -5.0f);
    vec_sub_ab(&dir, &aim_point, moby + 0x10);
    func_003C5278(moby + 0x10, &dir, &dir, 0.5f);
    func_0038CE90(&normal, &dir, &side);
    func_0038CE90(&side, &normal, &dir);
    func_0038D890(&side, &side, &dir, -1.5707964f);
    func_0038CF68(&side, &side, 5.0f);
    func_0038CE20(&half, &dir, 0.5f);
    moby[0x30] = 0xFF;
    particle_slot = (u8 **)(pvars + 0x30);
    for (i = 0; i < 4; i++, particle_slot++) {
        particle = *particle_slot;
        if (particle != 0) {
            life = (S_003DA6A8 *)(particle + 0x20);
            func_0038D890(&off, &side, &dir, i * 0.44854963f);
            vec_add_ab(&pos, &half, &off);
            curve_end = (Vec3_003DA6A8 *)(particle + 0x24);
            curve_end->x = pos.x;
            curve_end->y = pos.y;
            curve_end->z = pos.z;
            curve_start = (Vec3_003DA6A8 *)(particle + 0x30);
            particle_pos = (Vec3_003DA6A8 *)(*particle_slot + 0x10);
            curve_start->x = particle_pos->x;
            curve_start->y = particle_pos->y;
            curve_start->z = particle_pos->z;
            ticks = (func_L39_005B43C8(20, 80) * 5 + 2) / 6;
            life->t0 = ticks;
            life->t1 = ticks;
        }
    }
}
/* localdecomp:end func_L40_003DA6A8 */
