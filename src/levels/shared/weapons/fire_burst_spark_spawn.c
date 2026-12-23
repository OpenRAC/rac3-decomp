#include "common.h"

/* localdecomp:start func_L01_003D8DA0 */
#include "vu0.h"

extern void func_00382580(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_00471BF0(void *, void *, s32);
extern s32 D_L01_001DF4D0_003D8DA0;
__asm__(".extern D_L01_001DF4D0_003D8DA0, 4");
extern s32 D_L01_001DF4D4_003D8DA0;
__asm__(".extern D_L01_001DF4D4_003D8DA0, 4");
extern f32 D_L01_001DF4D8_003D8DA0;
__asm__(".extern D_L01_001DF4D8_003D8DA0, 4");

/* Spawns one particle (through func_L01_00471BF0) near a point, moving outward with an extra
   vertical kick and a random life. */
void func_L01_003D8DA0(void *origin) {
    vu0_v4 position;
    vu0_v4 velocity;
    func_00382580(&position, 0.25f, 0.75f);
    vec_add_ab(&position, &position, origin);
    vec_sub_ba(&velocity, &position, origin);
    func_0038CE20(&velocity, &velocity, func_003824E0(2.0f, 3.0f) * 0.020000001f);
    velocity.z += D_L01_001DF4D8_003D8DA0;
    func_L01_00471BF0(&position, &velocity, func_00382498(D_L01_001DF4D4_003D8DA0, D_L01_001DF4D0_003D8DA0));
}
/* localdecomp:end func_L01_003D8DA0 */

/* localdecomp:start func_L01_003D8E60 */
#include "vu0.h"

extern f32 D_L01_001DF4E0_003D8E60;
__asm__(".extern D_L01_001DF4E0_003D8E60, 4");
extern f32 D_L01_001DF4E4_003D8E60;
__asm__(".extern D_L01_001DF4E4_003D8E60, 4");
extern u8 D_L01_001DF4EC_003D8E60;
__asm__(".extern D_L01_001DF4EC_003D8E60, 1");
extern s32 D_L01_001DF4F0_003D8E60;
__asm__(".extern D_L01_001DF4F0_003D8E60, 4");
extern u8 *D_L01_00221098_003D8E60[];
extern s32 func_L01_00459590_003D8E60(void *, s32, f32);
extern void func_00382580(void *, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern u8 *func_L01_0046FB40_003D8E60(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *func_L01_00475C60_003D8E60(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_003D8DA0_003D8E60(void *);
extern void func_L01_003D8C80_003D8E60(void *);

/* When in view, spawns `count` flames around a point (now and then a spinning sprite instead),
   then, if high enough above the floor, may add a spark and a fire puff at random. */
void func_L01_003D8E60(void *centre, void *velocity, s32 life, s32 spark_odds, s32 puff_odds, s32 count, s32 size, s32 sprite_odds, f32 floor_z, f32 radius, f32 spin) {
    vu0_v4 sphere;
    vu0_v4 position;
    vu0_v4 particle_velocity;
    u8 *particle;
    vu0_q qv;
    s32 tag;
    s32 i;
    f32 s;

    *(vu0_q *)&sphere = *(vu0_q *)centre;
    sphere.w = radius + radius;
    s = 128.0f;
    if (size > 0x40) {
        s = size;
    }
    if (func_L01_00459590_003D8E60(&sphere, 0, s) < 0) {
        return;
    }
    if (count > 0) {
        tag = (size >> 5) * 16 + 2;
        for (i = count; i != 0; i--) {
            vu0_q qa;

            func_00382580(&position, radius * 0.15f, radius * 0.4f);
            vec_add_ab(&position, &position, centre);
            __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(*(vu0_v4 *)velocity));
            qzero(&particle_velocity);
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(particle_velocity));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qv));
            __asm__("sqc2 %1, %0" : "=m"(particle_velocity) : "j"(qa));
            if (sprite_odds == 0 || func_00382468(sprite_odds)) {
                particle = func_L01_0046FB40_003D8E60(&position, &particle_velocity, (life * 5 + 2) / 6, 0x808080, func_00382498(-5, 5), D_L01_001DF4EC_003D8E60, 0, 0,
                                      D_L01_001DF4E0_003D8E60 * radius * 210000.0f, D_L01_001DF4E4_003D8E60 * radius * 210000.0f,
                                      func_003824E0(spin * 0.00040000002f, -0.00080000004f));
                if (particle != 0) {
                    particle[9] = tag;
                    if (sprite_odds == 0 && func_00382468(D_L01_001DF4F0_003D8E60)) {
                        particle[2] = D_L01_00221098_003D8E60[91][0];
                        particle[3] = 0x48;
                    } else {
                        particle[2] = D_L01_00221098_003D8E60[91][4];
                        particle[3] = func_00382468(4) ? 0x44 : 0x48;
                    }
                }
            } else {
                u8 *e2;

                radius *= 0.8f;
                e2 = func_L01_00475C60_003D8E60(&position, &particle_velocity, (life * 5 + 2) / 6, func_00382498(-1, 2), 0x7F407FFF, 0x407FFF,
                                      D_L01_001DF4E4_003D8E60 * radius * 210000.0f, D_L01_001DF4E4_003D8E60 * radius * 210000.0f,
                                      func_003824E0(spin * 1.5f, spin), 0);
                if (e2 != 0) {
                    e2[9] = tag;
                    e2[2] = D_L01_00221098_003D8E60[97][3];
                }
            }
        }
    }
    if (floor_z == -100000.0f || floor_z + 2.0f < ((f32 *)centre)[2]) {
        /* The chance is 1 in (10 - spark_odds); the puff's is 1 in (20 - puff_odds). */
        if (spark_odds != 0 && !func_00382468(10 - spark_odds)) {
            func_L01_003D8DA0_003D8E60(centre);
        }
        if (puff_odds != 0 && !func_00382468(20 - puff_odds)) {
            func_L01_003D8C80_003D8E60(centre);
        }
    }
}
/* localdecomp:end func_L01_003D8E60 */

/* localdecomp:start func_L01_003D9240 */
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x34 - 0x21];
    u16 flags;
    u8 pad36[0x68 - 0x36];
    void *pvars;
} M_3D9240;

typedef struct {
    M_3D9240 *mobys[15];
    s16 count;
    s16 timer;
    f32 radius;
    f32 floor_z;
    u8 pad48[2];
    u8 b4A;
    u8 b4B;
} V_3D9240;

extern u16 D_L01_001DF4F4;
__asm__(".extern D_L01_001DF4F4, 2");
extern u8 D_L01_001D66B0;
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_00450F00(void *, void *);
extern void func_L01_003D8E60(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_0038CB00(s16 *);
extern void func_003C2880(void *);

/* Updates the burning controller: emits a fire burst on each listed moby that still exists, and
   removes itself when they are all gone or the timer runs out, unless +0x4A asks it to wait for
   +0x4B. */
void func_L01_003D9240(M_3D9240 *moby) {
    V_3D9240 *vars = moby->pvars;
    M_3D9240 *target;
    s32 i;
    s32 gone;
    u8 point[0x10];

    switch (moby->state) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        vars->timer = D_L01_001DF4F4;
        if (vars->floor_z == -100000.0f) {
            vars->floor_z = func_003C3D30((u8 *)moby + 0x10, 0, 0, 0.5f) + 0.1f;
        }
        break;
    case 1:
        gone = 0;

        for (i = 0; vars != 0 && i < vars->count; i++) {
            target = vars->mobys[i];
            if (target == 0 || target->state == 0xFE || target->state == 0xFD || (target->flags & 2) || target->pvars == 0) {
                gone++;
            } else {
                func_L01_00450F00(target, point);
                func_L01_003D8E60(point, &D_L01_001D66B0, 30, 7, 6, 2, 0x40, 2, vars->floor_z, vars->radius, -11.0f);
            }
        }
        if ((!vars->b4A && (gone == vars->count || func_0038CB00(&vars->timer))) || (vars->b4A && vars->b4B)) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L01_003D9240 */
