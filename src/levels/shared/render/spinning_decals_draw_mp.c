#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_005FE2E0);

/* localdecomp:start func_L39_005FE358 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 v[4][4];
    s32 col[4];
    f32 q[8];
    long z70;
    long r78;
    long c80;
    long c88;
} S_005FE358;

extern s32 D_L39_00241128;
__asm__(".extern D_L39_00241128, 16");
extern s32 D_L39_0024112C;
__asm__(".extern D_L39_0024112C, 16");
extern s32 D_001D9928_sda[2];
__asm__(".extern D_001D9928_sda, 8");
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB48(f32);
extern void func_0038D328(void *, void *);
extern void func_0038D640(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);
extern long func_L39_00589890(s32);

/* Draws two textured quads at pos, laid on the surface with the given normal and spinning in
   opposite directions with a period of 150 frames. scale is the half size, colors (two words)
   overrides the default colors and alt_texture picks the second texture pair. */
void func_L39_005FE358(u8 *pos, u8 *normal, void *colors, s32 alt_texture, f32 scale) {
    S_005FE358 quad;
    u128_t orientation[4];
    u128_t spin[4];
    f32 angles[4];
    f32 spin_angles[4];
    s32 i;
    s32 j;
    u8 b;
    f32 horizontal;
    f32 spin_angle;

    if (D_L39_00241128 == 2) {
        return;
    }
    for (i = 0; i < 2; i++) {
        horizontal = sqrt_asm(((f32 *)normal)[0] * ((f32 *)normal)[0] + ((f32 *)normal)[2] * ((f32 *)normal)[2]);
        angles[0] = func_0038DAB8(-func_0038D160(horizontal, ((f32 *)normal)[1]), 1.5707964f);
        angles[1] = func_0038D160(((f32 *)normal)[2], ((f32 *)normal)[0]);
        angles[2] = 0.0f;
        angles[3] = 0.0f;
        spin_angle = (f32)(D_L39_0024112C % 150) * 6.2831855f / 150.33333f;
        spin_angles[0] = 0.0f;
        spin_angle = func_0038DB48(spin_angle);
        b = i & 1;
        if (b) {
            spin_angle = -spin_angle;
        }
        spin_angles[1] = spin_angle;
        spin_angles[2] = 0.0f;
        spin_angles[3] = 0.0f;
        func_0038D328(spin, spin_angles);
        func_0038D328(orientation, angles);
        func_0038D640(orientation, orientation, spin);
        orientation[3] = *(u128_t *)pos;
        if (colors == 0) {
            for (j = 0; j < 4; j++) {
                quad.col[j] = D_001D9928_sda[i];
            }
        } else {
            for (j = 0; j < 4; j++) {
                quad.col[j] = ((s32 *)colors)[i];
            }
        }
        if (alt_texture) {
            quad.r78 = func_L39_00589890((i & 1) ? 0x57 : 0x58);
        } else {
            quad.r78 = func_L39_00589890((i & 1) ? 0x12 : 0x11);
        }
        quad.c80 = 0xFF9000000260L;
        quad.c88 = 0x8000000044L;
        quad.z70 = 0;
        quad.v[0][0] = -1.0f; quad.v[0][1] = 0.0f; quad.v[0][2] = 1.0f; quad.v[0][3] = 1.0f;
        quad.v[1][0] = 1.0f; quad.v[1][1] = 0.0f; quad.v[1][2] = 1.0f; quad.v[1][3] = 1.0f;
        quad.v[2][0] = -1.0f; quad.v[2][1] = 0.0f; quad.v[2][2] = -1.0f; quad.v[2][3] = 1.0f;
        quad.v[3][0] = 1.0f; quad.v[3][1] = 0.0f; quad.v[3][2] = -1.0f; quad.v[3][3] = 1.0f;
        func_0038CE20(quad.v[0], quad.v[0], scale);
        func_0038CE20(quad.v[1], quad.v[1], scale);
        func_0038CE20(quad.v[2], quad.v[2], scale);
        func_0038CE20(quad.v[3], quad.v[3], scale);
        quad.q[0] = 0.0f; quad.q[1] = 1.0f; quad.q[2] = 1.0f; quad.q[3] = 1.0f;
        quad.q[4] = 0.0f; quad.q[5] = 0.0f; quad.q[6] = 1.0f; quad.q[7] = 0.0f;
        func_003D2DA0(&quad, orientation, 1);
    }
}
/* localdecomp:end func_L39_005FE358 */

/* localdecomp:start func_L39_005FE6A0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005FE6A0;
typedef struct { V_005FE6A0 pos; V_005FE6A0 r[3]; } M_005FE6A0;

typedef struct {
    u8 pad0[0x10];
    V_005FE6A0 pos;
    u8 pad20[0xE0 - 0x20];
    V_005FE6A0 vE0;
} Moby_005FE6A0;

typedef struct {
    u8 pad0[0x1A0];
    s32 x1A0;
} P2534_005FE6A0;

typedef struct {
    u8 pad0[0x14];
    u8 *vt;
    u8 pad18[0x20 - 0x18];
    V_005FE6A0 m20[4];
    u8 pad60[0x2D8 - 0x60];
    s16 h2D8;
    u8 pad2DA[0x380 - 0x2DA];
    V_005FE6A0 r[3];
    u8 pad3B0[0x19E4 - 0x3B0];
    u8 b19E4;
    u8 pad19E5[0x1A0C - 0x19E5];
    u8 b1A0C;
    u8 pad1A0D[0x23A0 - 0x1A0D];
    V_005FE6A0 v23A0;
    u8 pad23B0[0x23C0 - 0x23B0];
    V_005FE6A0 v23C0;
    u8 pad23D0[0x2524 - 0x23D0];
    Moby_005FE6A0 *moby;
    u8 pad2528[0x2534 - 0x2528];
    P2534_005FE6A0 *x2534;
} G_005FE6A0;

typedef struct {
    u8 pad0[0x10];
    V_005FE6A0 pos;
    u8 pad20[0xC0 - 0x20];
    V_005FE6A0 r[3];
} Mat_005FE6A0;

extern u8 D_L39_004997E0[];
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038D810(void *quat, void *matrix);
extern void func_0038D5F0(void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_L01_004451A8(f32 f12);
extern void func_L39_005BC330(void *, void *, s32);
extern s32 func_L39_005C42E8(s32, s32);

/* Computes the launch velocity of a thrown object. The aim point is the target moby, or a point
   between lo and hi away along the hero's aim; out gets a horizontal velocity of the given speed
   plus the vertical part that makes a ballistic arc under gravity reach that point. */
void func_L39_005FE6A0(G_005FE6A0 *hero, V_005FE6A0 *velocity, V_005FE6A0 *origin, Moby_005FE6A0 *target_moby,
                       Mat_005FE6A0 *basis, f32 min_range, f32 max_range, f32 speed, f32 gravity) {
    V_005FE6A0 flat;
    V_005FE6A0 v10;
    V_005FE6A0 up_dir;
    V_005FE6A0 aim_point;
    V_005FE6A0 to_aim;
    V_005FE6A0 v50;
    V_005FE6A0 v60;
    V_005FE6A0 v70;
    V_005FE6A0 v80;
    V_005FE6A0 vertical;
    M_005FE6A0 mat;
    V_005FE6A0 quat;
    f32 range;
    f32 inv_time;
    f32 flight_time;
    f32 aim_height;

    if (basis != 0) {
        mat.pos = basis->pos;
        mat.r[0] = basis->r[0];
        mat.r[1] = basis->r[1];
        mat.r[2] = basis->r[2];
    } else {
        mat.pos = hero->moby->pos;
        mat.r[0] = hero->r[0];
        mat.r[1] = hero->r[1];
        mat.r[2] = hero->r[2];
    }
    velocity->x = 1.0f;
    velocity->y = 0.0f;
    velocity->z = 0.0f;
    velocity->w = 0.0f;
    if (hero != 0 && hero->h2D8 != 0) {
        func_0038CE20(&up_dir, &hero->moby->vE0, -1.0f);
    } else {
        func_L39_005BC330(&mat, &up_dir, 0);
    }
    range = max_range;
    if (target_moby == 0) {
        {
        u8 *q;
        u32 x;
        long t;

        /* The byte at +0x19E4 is stored scrambled through a table; when it decodes to 1 the
           hero's virtual at +0x34 is called with 0x1D. */
        q = &hero->b19E4;
        t = *q;
        if (t == 0) {
            x = 0;
        } else {
            u8 *b;
            s32 n, kk, mm, i;

            n = *q;
            kk = ((u32)q - n) & 7;
            mm = n + 1;
            b = (u8 *)&quat;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[mm + ((kk + i) & 7) * 255];
            }
            ((u32 *)&quat)[0] ^= (u32)q;
            ((u32 *)&quat)[1] ^= ((u32 *)&quat)[0];
            x = ((u32 *)&quat)[1];
        }
        if ((x ^ 1) == 0) {
            (*(void (**)(void *, s32, s32, s32, s32))(hero->vt + 0x34))(hero, 0x1D, 0, 0, 1);
        }
        }
        if ((hero->x2534->x1A0 & func_L39_005C42E8(4, 0)) && hero->b1A0C == 0) {
            V_005FE6A0 axis;
            V_005FE6A0 up;
            V_005FE6A0 xf[3];
            V_005FE6A0 rot[3];
            V_005FE6A0 p;
            f32 h;
            f32 c;
            f32 nd;
            f32 t;

            func_0038CF68(&up, &hero->v23C0, 1.0f);
            c = func_0038CE68(&up, &up_dir);
            if (c < -0.933f) {
                goto clamp;
            }
            func_0038CE20(&v10, &up_dir, c);
            vec_sub_ab(&flat, &up, &v10);
            func_0038CF68(&flat, &flat, 1.0f);
            func_0038CE90(&axis, &up, &flat);
            h = func_0038CE68(&up, &flat) * 0.5f;
            func_0038CE20(&quat, &axis, func_0038D0B0(h));
            quat.w = func_0038D098(h);
            func_0038D810(&quat, rot);
            func_0038D5F0(xf, rot, &hero->v23C0);
            nd = -func_0038CE68(&mat.pos, &up_dir);
            func_0038CF68(&p, &hero->v23C0, 1.0f);
            t = func_0038CE68(&up_dir, &p);
            if (0.0f < t) {
                func_0038CE20(&p, &p, (func_0038CE68(&up_dir, &hero->v23A0) + nd) / t);
                vec_sub_ba(&p, &hero->v23A0, &p);
                vec_sub_ba(&p, &p, &hero->v23A0);
                func_0038CE20(&v10, &up_dir, func_0038CE68(&p, &up_dir));
                vec_sub_ab(&flat, &p, &v10);
                range = func_0038CEA8(&flat);
                if (max_range < range) {
                    range = max_range;
                } else if (range < min_range) {
                    range = min_range;
                }
            } else {
                range = max_range;
            }
            range = max_range * func_L01_004451A8(range / max_range);
            func_0038D000(velocity, velocity, xf);
        } else {
            if (func_0038CE68(&mat.r[0], &up_dir) < -0.933f) {
            clamp:
                velocity->z = 0.90203f;
                velocity->x = sqrt_asm(1.0f - 0.90203f * 0.90203f);
                func_0038D000(velocity, velocity, hero->m20);
            } else {
                func_0038D000(velocity, velocity, &mat.r[0]);
            }
        }
        func_0038CF68(velocity, velocity, range);
        vec_add_ba(&aim_point, velocity, &mat.pos);
    } else {
        aim_point = target_moby->pos;
    }
    vec_sub_ab(&to_aim, &aim_point, origin);
    func_0038CE20(&v10, &up_dir, func_0038CE68(&to_aim, &up_dir));
    vec_sub_ba(&flat, &to_aim, &v10);
    func_0038CF68(velocity, &flat, speed);
    flight_time = func_0038CEA8(&flat) / speed;
    inv_time = 1.0f / flight_time;
    func_0038CE20(&v60, &up_dir, func_0038CE68(origin, &up_dir));
    aim_height = func_0038CE68(&aim_point, &up_dir);
    func_0038CE20(&v70, &up_dir, aim_height);
    func_0038CE20(&v80, &up_dir, gravity * (flight_time * flight_time) * 0.5f);
    vec_sub_ba(&vertical, &v60, &v70);
    vec_add_ba(&vertical, &vertical, &v80);
    func_0038CE20(&vertical, &vertical, -1.0f);
    func_0038CE20(&v50, &vertical, inv_time);
    vec_add_ab(velocity, velocity, &v50);
}
/* localdecomp:end func_L39_005FE6A0 */
