#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003A4900 */
typedef struct Vars_3A4900 {
    s32 cuboid;
    f32 strength;
    s32 charge_frames;
    s32 triggered;
    f32 phase;
    s32 sound_slot;
    s32 charge_time;
    u8 pad1C[3];
    u8 silent;
} Vars_3A4900;
typedef struct Cam_3A4900 {
    u8 pad0[0x140];
    vu0_v4 pos;
    u8 pad150[0x10];
    vu0_v4 fwd;
} Cam_3A4900;
extern Cam_3A4900 D_L03_001E2300;

extern u8 D_001A4C60[];
extern u8 D_001A30B0[];
extern u8 *D_L03_001DFA80;
extern void func_L03_003A4FC8(void *);
extern void func_L03_003A51E0(vu0_v4 *, s32);
extern void func_L03_003A5388(void *);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L01_004561B8(void *);
extern void func_003A4F28(s32);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00456250(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern u8 *func_L01_0046B458(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind,
                             s32 spin, void *velocity, f32 unk, s32 delay);
extern void func_L01_004048D0_003A4900(void *, void *);

/* Updates a force field filling a cuboid: it charges up (state 3), stays on with sparks, sound
   and collision (state 2), and fades out while it is triggered (state 1). */
void func_L03_003A4900(u8 *moby) {
    Vars_3A4900 *pvars;
    vu0_v4 point;
    vu0_v4 target;
    vu0_v4 velocity;
    vu0_v4 t;
    f32 particle_scale;
    f32 hero_dist_sq;
    f32 f;
    f32 r;
    s32 spark_count;
    s32 k;
    s32 i;
    u8 *sound;
    s32 h;

    pvars = *(Vars_3A4900 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        func_L03_003A4FC8(moby);
    }
    if (moby[0x95] == 0) {
        return;
    }
    particle_scale = 0.0f;
    if (moby[0x20] != 1) {
        vec_sub_ab(&point, moby + 0x10, &D_L03_001E2300.pos);
        hero_dist_sq = func_L01_0040E548(moby + 0x10, D_001A4C60);
        /* Sparks thin out between 24 and 48 units from the hero and stop when the field is
           behind the camera. */
        if (hero_dist_sq < 2304.0f) {
            if (0.0f < D_L03_001E2300.fwd.x * point.x + D_L03_001E2300.fwd.y * point.y) {
                particle_scale = 1.0f - (hero_dist_sq - 576.0f) / 1728.0f;
                particle_scale = (particle_scale > 1.0f ? 1.0f : particle_scale) < 0.0f ? 0.0f : (particle_scale > 1.0f ? 1.0f : particle_scale);
            }
        }
    }
    switch (moby[0x20]) {
    case 1:
        if (func_L01_004561B8(moby)) {
            if (pvars->sound_slot >= 0) {
                u8 *r = D_001A30B0 + (pvars->sound_slot << 7);
                if (*(u8 **)(r + 0xDC) == moby) {
                    func_003A4F28(pvars->sound_slot);
                }
            }
            pvars->sound_slot = -1;
            func_L01_00456230(moby, 1);
        }
        pvars->strength = pvars->strength - 0.1f < 0.0f ? 0.0f : pvars->strength - 0.1f;
        pvars->charge_frames = 0;
        if (func_L01_00456250(moby) == 0) {
            pvars->triggered = 0;
        }
        if (pvars->triggered == 0) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            func_L01_00456230(moby, 0);
        }
        if (pvars->silent == 0) {
            u8 *r;
            if (pvars->sound_slot == -1 || (r = D_001A30B0 + (pvars->sound_slot << 7), *(u8 **)(r + 0xDC) != moby)) {
                pvars->sound_slot = func_003A52A0(1, 4, moby);
            }
        }
        pvars->strength = 1.0f < pvars->strength + 0.05f ? 1.0f : pvars->strength + 0.05f;
        pvars->charge_frames = pvars->charge_time;
        if (func_L01_00456250(moby)) {
            pvars->triggered = 1;
        }
        if (pvars->triggered > 0) {
            func_L01_004450F0(moby, 1, -1);
        }
        if (pvars->silent == 0) {
            spark_count = particle_scale * 10.0f;
            for (i = 0; i < spark_count; i++) {
                func_L03_003A51E0(&point, pvars->cuboid);
                *(vu0_q *)&target = *(vu0_q *)(D_L03_001DFA80 + pvars->cuboid * 0x80 + 0x30);
                vec_sub_ab(&t, &target, &point);
                velocity = t;
                r = func_003824E0(0.0f, 0.2f);
                func_0038CE20(&velocity, &velocity, r * func_003824E0(0.0f, 0.1f));
                r = func_003824E0(0.5f, 1.0f);
                k = func_00382498(-10, 10);
                func_L01_0046B458(&point, 0x28, 0.1f, r, 0x80802020, 0, k, &velocity, 0.0f, 0);
            }
        }
        break;
    case 3:
        if (func_L01_004561B8(moby)) {
            if (pvars->sound_slot >= 0) {
                if (pvars->sound_slot != -1) {
                    sound = D_001A30B0 + (pvars->sound_slot << 7);
                    if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                        func_003A4F28(pvars->sound_slot);
                    }
                }
                pvars->sound_slot = -1;
            }
            if (pvars->silent == 0) {
                pvars->sound_slot = func_003A52A0(0, 0, moby);
            }
        }
        pvars->charge_frames++;
        pvars->strength = 0.0f;
        if (pvars->charge_frames >= pvars->charge_time) {
            pvars->sound_slot = -1;
            func_L01_004450F0(moby, 2, -1);
        }
        if (pvars->triggered > 0) {
            if (pvars->sound_slot >= 0) {
                if (pvars->sound_slot != -1) {
                    sound = D_001A30B0 + (pvars->sound_slot << 7);
                    if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                        func_003A4F28(pvars->sound_slot);
                    }
                }
                pvars->sound_slot = -1;
            }
            func_L01_004450F0(moby, 1, -1);
        }
        if (pvars->silent == 0) {
            spark_count = particle_scale * ((f32)(pvars->charge_frames * 10) * 0.5f / (pvars->charge_time != 0 ? (f32)pvars->charge_time : 3.0f));
            for (i = 0; i < spark_count; i++) {
                func_L03_003A51E0(&point, pvars->cuboid);
                qzero(&target);
                k = func_00382498(20, 30);
                r = func_003824E0(0.3f, 0.8f);
                func_L01_0046B458(&point, k, 0.08f, r, 0x60804040, 0, func_00382498(-6, 6), &target, 0.0f, 0);
            }
        }
        break;
    }
    pvars->phase = pvars->phase + 0.05235988f;
    if (3.1415927f <= pvars->phase) {
        pvars->phase = pvars->phase - 6.2831855f;
    }
    if (0.0f < pvars->strength) {
        if (pvars->silent == 0) {
            func_L01_004048D0_003A4900(func_L03_003A5388, moby);
        }
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
    } else {
        *(s32 *)(moby + 0x98) = 0;
    }
}
/* localdecomp:end func_L03_003A4900 */

/* localdecomp:start func_L03_003A4FC8 */
typedef struct Vars_3A4FC8 {
    s32 w0;
    f32 f4;
    s32 w8;
    s32 wC;
    s32 w10;
    s32 w14;
    s32 w18;
} Vars_3A4FC8;
typedef struct Rec_3A4FC8 {
    u8 pad0[0x10];
    f32 e10[4];
    f32 e20[4];
    vu0_q pos;
    u8 pad40[0x40];
} Rec_3A4FC8;
extern u8 *D_L03_001DFA80;
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern u8 D_001BBC40[];
extern void func_0038CC88(void *, void *, s32);
extern f32 func_0038CEA8(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C7C38(void *);
extern void func_003C2880(void *);
extern void func_L01_003F5E88(void *);
extern void func_L01_004450F0(void *, s32, s32);

/* First-frame set-up of the force field: converts its charge time to frames, fits the moby to
   its cuboid's position, rotation and size, removes it if its progress flag is set, and starts
   it on or off. */
void func_L03_003A4FC8(void *arg0) {
    u8 *moby = (u8 *)arg0;
    Vars_3A4FC8 *pvars = *(Vars_3A4FC8 **)(moby + 0x68);
    f32 length_a;
    f32 length_b;
    u8 *rows;
    Rec_3A4FC8 *cuboids;

    pvars->f4 = 1.0f;
    pvars->w14 = -1;
    pvars->w8 = 0;
    pvars->w10 = 0;
    if (pvars->w18 < 10) {
        pvars->w18 = (s32)((f32)pvars->w18 * 50.0f);
    } else {
        pvars->w18 = (pvars->w18 * 5 + 2) / 6;
    }
    rows = moby + 0xC0;
    cuboids = (Rec_3A4FC8 *)D_L03_001DFA80;
    *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 0x145;
    *(vu0_q *)(moby + 0x10) = cuboids[pvars->w0].pos;
    func_0038CC88(rows, &((Rec_3A4FC8 *)D_L03_001DFA80)[pvars->w0], 0x30);
    length_a = func_0038CEA8(((Rec_3A4FC8 *)D_L03_001DFA80)[pvars->w0].e10);
    length_b = func_0038CEA8(((Rec_3A4FC8 *)D_L03_001DFA80)[pvars->w0].e20);
    if (length_b < length_a) {
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * length_a;
        func_0038CE20(moby + 0xD0, moby + 0xD0, length_b / length_a);
    } else {
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * length_b;
        func_0038CE20(moby + 0xD0, moby + 0xD0, length_a / length_b);
    }
    func_003C7C38(moby);
    if (D_001BBC40[moby[0xB0] + (D_001D545C << 4)] & 0x80) {
        func_003C2880(moby);
        return;
    }
    func_L01_003F5E88(moby);
    if (pvars->wC != 0) {
        pvars->f4 = 0.0f;
        func_L01_004450F0(moby, 1, 1);
    } else {
        pvars->f4 = 1.0f;
        func_L01_004450F0(moby, 2, 1);
    }
}
/* localdecomp:end func_L03_003A4FC8 */

/* localdecomp:start func_L03_003A51E0 */
extern s32 func_00382498(s32, s32);
extern void func_0038D570(void *, void *);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern vu0_v4 D_L03_002BA370[][4];
extern u8 *D_L03_001DFA80;

/* Picks a random point on an edge of a random face of the cuboid and returns it in world space
   through out. */
void func_L03_003A51E0(vu0_v4 *out, s32 cuboid) {
    vu0_v4 corners[2];
    vu0_v4 matrix[4];
    vu0_v4 e;
    vu0_v4 r;
    vu0_v4 t;
    s32 face;
    s32 edge;

    face = func_00382498(0, 5);
    edge = func_00382498(0, 3);
    switch (edge) {
    case 0:
        *(vu0_q *)&corners[0] = *(vu0_q *)&D_L03_002BA370[face][0];
        *(vu0_q *)&corners[1] = *(vu0_q *)&D_L03_002BA370[face][1];
        break;
    case 1:
        *(vu0_q *)&corners[0] = *(vu0_q *)&D_L03_002BA370[face][0];
        *(vu0_q *)&corners[1] = *(vu0_q *)&D_L03_002BA370[face][2];
        break;
    case 2:
        *(vu0_q *)&corners[0] = *(vu0_q *)&D_L03_002BA370[face][2];
        *(vu0_q *)&corners[1] = *(vu0_q *)&D_L03_002BA370[face][3];
        break;
    case 3:
        *(vu0_q *)&corners[0] = *(vu0_q *)&D_L03_002BA370[face][1];
        *(vu0_q *)&corners[1] = *(vu0_q *)&D_L03_002BA370[face][3];
        break;
    }
    func_0038D570(matrix, D_L03_001DFA80 + cuboid * 0x80);
    *(vu0_q *)&matrix[3] = *(vu0_q *)(D_L03_001DFA80 + cuboid * 0x80 + 0x30);
    matrix[3].w = 1.0f;
    vec_sub_ba(&r, &corners[1], &corners[0]);
    e = r;
    func_0038CE20(&e, &e, func_003824E0(0.0f, 1.0f));
    vec_add_ab(&t, &corners[0], &e);
    r = t;
    *out = r;
    func_0038D028(out, out, matrix);
}
/* localdecomp:end func_L03_003A51E0 */

/* localdecomp:start func_L03_003A5388 */
typedef struct {
    vu0_v4 v[4];
} V4x4_003A5388;

typedef struct {
    V4x4_003A5388 v;
    u32 color[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} Q_003A5388;

typedef struct {
    s32 i0;
    f32 f4;
    u8 pad8[0x8];
    f32 f10;
    u8 pad14[0x8];
    u8 b1C;
    u8 b1D;
    u8 b1E;
} S_003A5388;

typedef struct {
    u8 pad0[0x68];
    S_003A5388 *p68;
} A_003A5388;

extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback for the force field: draws the six faces of its cuboid with a texture that sways
   with the phase, its opacity following the strength. */
void func_L03_003A5388(void *arg) {
    A_003A5388 *moby = arg;
    S_003A5388 *pvars = moby->p68;
    u8 *cuboid = D_L03_001DFA80 + (pvars->i0 << 7);
    Q_003A5388 quad;
    vu0_v4 matrix[4];
    f32 strength;
    f32 spread;
    f32 sn;
    f32 cs;
    f32 lo;
    f32 hi;
    u32 color;
    s32 i;

    func_0038D570(matrix, cuboid);
    *(vu0_q *)&matrix[3] = *(vu0_q *)(cuboid + 0x30);
    matrix[3].w = 1.0f;
    strength = pvars->f4;
    color = ((s32)(strength * 20.0f) << 24) | (pvars->b1E << 16) | (pvars->b1D << 8) | pvars->b1C;
    spread = strength * strength * 0.2f;
    sn = func_0038D098(pvars->f10) * 0.08f;
    cs = func_0038D0B0(pvars->f10) * 0.08f;
    quad.x78 = func_00389598(0x1E);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 4;
    quad.x88 = 0x8000000048L;
    lo = 0.5f - spread;
    hi = spread + 0.5f;
    quad.uv[0][0] = lo + sn;
    quad.uv[0][1] = hi + cs;
    quad.uv[1][0] = hi - cs;
    quad.uv[1][1] = hi + sn;
    quad.uv[2][0] = lo - sn;
    quad.uv[2][1] = lo - cs;
    quad.uv[3][0] = hi + cs;
    quad.uv[3][1] = lo - sn;
    quad.color[3] = color;
    quad.color[2] = color;
    quad.color[1] = color;
    quad.color[0] = color;
    for (i = 0; i < 6; i++) {
        quad.v = *(V4x4_003A5388 *)D_L03_002BA370[i];
        func_003D2DA0(&quad, matrix, 0);
    }
}
/* localdecomp:end func_L03_003A5388 */
