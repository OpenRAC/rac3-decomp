#include "common.h"

/* localdecomp:start func_L39_0054D5F8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054D5F8;
typedef struct {
    u8 p0[0x18]; u8 *w18; u8 p1C[0x20 - 0x1C]; V4_0054D5F8 v20; u8 p30[0x34 - 0x30]; s32 w34; s32 w38; f32 f3C;
    u8 p40[0x50 - 0x40]; V4_0054D5F8 v50;
} P_0054D5F8;
typedef struct {
    u8 p0[0x10]; V4_0054D5F8 pos; u8 b20; u8 p21[0x30 - 0x21]; u8 b30; u8 b31; s16 h32; u16 h34;
    u8 p36[0x68 - 0x36]; P_0054D5F8 *p68; u8 p6C[0xB8 - 0x6C]; s32 wB8;
} O_0054D5F8;

extern u8 *func_003C24B0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_0054DD90(void *, u8 *);

/* Spawns a shot tracer (class 0x1093) that runs from the muzzle to hit_pos along dir and fades
   over 17 frames, with impact sparks at hit_pos. */
void *func_L39_0054D5F8(V4_0054D5F8 *muzzle, V4_0054D5F8 *dir, V4_0054D5F8 *hit_pos, s32 kind, s32 owner, u8 *hero) {
    V4_0054D5F8 tmp;
    O_0054D5F8 *tracer;
    P_0054D5F8 *pvars;
    V4_0054D5F8 *pos;

    tracer = (O_0054D5F8 *)func_003C24B0(0x1093, 0x80);
    if (tracer != 0) {
        pvars = tracer->p68;
        tracer->wB8 = owner;
        tracer->b20 = 0;
        tracer->b30 = 0xFF;
        tracer->h32 = 0xFF;
        tracer->b31 = 1;
        tracer->h34 |= 0x41;
        pos = &tracer->pos;
        func_0038CF68(&pvars->v20, dir, 0.16000001f);
        *(vu0_q *)pos = *(vu0_q *)hit_pos;
        func_0038CF68(&tmp, &pvars->v20, -1.5f);
        vec_add_ab(&pvars->v50, muzzle, &tmp);
        pvars->w34 = kind;
        pvars->w18 = hero;
        pvars->f3C = 0.058823530f;
        pvars->w38 = 0x11;
        func_L39_0054DD90(pos, hero);
    }
    return tracer;
}
/* localdecomp:end func_L39_0054D5F8 */

/* localdecomp:start func_L39_0054D728 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054D728;
typedef int Q_0054D728 __attribute__((mode(TI)));
typedef struct {
    u8 p0[0x20]; V4_0054D728 v20; u8 p30[0x38 - 0x30]; u8 t38[0x50 - 0x38]; V4_0054D728 v50;
} P_0054D728;
typedef struct {
    u8 p0[0x10]; V4_0054D728 pos; u8 b20; u8 p21[0x68 - 0x21]; P_0054D728 *p68;
} O_0054D728;

extern f32 D_L39_0024B09C __attribute__((section(".sdata")));
extern f32 D_L39_0024B0A0 __attribute__((section(".sdata")));
extern f32 D_L39_0024B0A4 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B09C, 4");
__asm__(".extern D_L39_0024B0A0, 4");
__asm__(".extern D_L39_0024B0A4, 4");
extern u8 D_L39_00242930[] __attribute__((section(".sdata")));
extern u8 *D_L39_002968EC __attribute__((section(".data")));
extern void func_L39_005BC330(void *, void *, s32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern s32 func_L39_005B4398(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_L01_00404A10(void *, void *);
extern s32 func_L39_005BE900(void *, s32, f32);
extern void func_L39_0054D9D8(void *);

/* Per-frame update of a shot tracer: moves its tail, removes it when its timer ends, spawns
   flashes when close to the camera and queues its draw. */
void func_L39_0054D728(O_0054D728 *tracer) {
    V4_0054D728 old;
    V4_0054D728 up;
    V4_0054D728 cur;
    V4_0054D728 sphere;
    f32 view_distance[4];
    P_0054D728 *pvars;
    u8 *flash;
    s32 spin;

    pvars = tracer->p68;
    *(Q_0054D728 *)&old = *(Q_0054D728 *)&tracer->pos;
    func_L39_005BC330(&tracer->pos, &up, 1);
    *(Q_0054D728 *)&cur = *(Q_0054D728 *)&tracer->pos;
    if (tracer->b20 == 0) {
        vec_add_ab(&pvars->v50, &pvars->v50, &pvars->v20);
        if (func_0038CAD0(pvars->t38) != 0) {
            func_003C2880(tracer);
            return;
        }
        *(Q_0054D728 *)&sphere = *(Q_0054D728 *)&tracer->pos;
        sphere.w = 0.5f;
        if (func_L39_005BE900(&sphere, (s32)view_distance, D_L39_0024B0A4) > 0) {
            if (view_distance[0] < D_L39_0024B09C * D_L39_0024B09C) {
                spin = func_L39_005B4398(0xFF);
                flash = func_L01_0046FB40(&tracer->pos, D_L39_00242930, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash[2] = *D_L39_002968EC;
                }
                spin = (spin + 0x80) % 0xFF;
                flash = func_L01_0046FB40(&tracer->pos, D_L39_00242930, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash[2] = *D_L39_002968EC;
                }
            } else if (view_distance[0] < D_L39_0024B0A0 * D_L39_0024B0A0) {
                spin = func_L39_005B4398(0xFF);
                flash = func_L01_0046FB40(&tracer->pos, D_L39_00242930, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != 0) {
                    flash[2] = *D_L39_002968EC;
                }
            }
            func_L01_00404A10(func_L39_0054D9D8, tracer);
        }
    }
    if (tracer->pos.x < 2.0f || tracer->pos.x > 1021.0f || tracer->pos.y < 2.0f || tracer->pos.y > 1021.0f || tracer->pos.z < 2.0f || tracer->pos.z > 1021.0f) {
        func_003C2880(tracer);
    }
}
/* localdecomp:end func_L39_0054D728 */

/* localdecomp:start func_L39_0054D9D8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054D9D8;
typedef struct {
    V4_0054D9D8 v[4];
    u32 col[4];
    f32 uv[8];
    u8 p70[0x20];
} __attribute__((aligned(16))) Prim_0054D9D8;
typedef struct {
    u8 p0[0x18]; u8 *w18; u8 p1C[0x30 - 0x1C]; f32 f30; u8 p34[0x38 - 0x34]; s32 i38; f32 f3C;
    u8 p40[0x50 - 0x40]; V4_0054D9D8 v50;
} P_0054D9D8;
typedef struct {
    u8 p0[0x10]; V4_0054D9D8 pos; u8 b20; u8 p21[0x68 - 0x21]; P_0054D9D8 *p68;
} O_0054D9D8;

extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, s32, s32);

/* Draw callback of a shot tracer: draws the scrolling, fading streak as two strips from the moby
   to its tail and a narrower glow over them. */
void func_L39_0054D9D8(void *moby) {
    O_0054D9D8 *tracer = moby;
    Prim_0054D9D8 quad;
    V4_0054D9D8 view_dir;
    V4_0054D9D8 half_length;
    V4_0054D9D8 end;
    V4_0054D9D8 side;
    P_0054D9D8 *pvars;
    f32 alpha;
    s32 i;

    if (tracer == 0 || tracer->b20 == 0xFE || tracer->b20 == 0xFD) {
        return;
    }
    pvars = tracer->p68;
    if (pvars == 0) {
        return;
    }
    alpha = (f32)pvars->i38 * pvars->f3C;
    func_003D93B0(&quad, 0x17, 0, 0x80);
    quad.col[1] = ((s32)(alpha * 64.0f) << 24) | 0x108080;
    quad.col[0] = ((s32)(alpha * 64.0f) << 24) | 0x108080;
    quad.col[3] = ((s32)(alpha * 64.0f) << 24) | 0x101080;
    quad.col[2] = ((s32)(alpha * 64.0f) << 24) | 0x101080;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i * 2] = quad.uv[i * 2] - pvars->f30;
        if (quad.uv[i * 2] <= 7.0f) {
            quad.uv[i * 2] = quad.uv[i * 2] + 7.0f;
        }
    }
    pvars->f30 = pvars->f30 + 0.1f;
    if (4.0f <= pvars->f30) {
        pvars->f30 = pvars->f30 - 4.0f;
    }
    vec_sub_ab(&view_dir, &tracer->pos, pvars->w18 + 0x23A0);
    vec_sub_ba(&half_length, &pvars->v50, &tracer->pos);
    func_0038CE20(&half_length, &half_length, 0.5f);
    vec_add_ba(&end, &tracer->pos, &half_length);
    func_0038CE90(&side, &view_dir, &half_length);
    func_0038CF68(&side, &side, 0.1f);
    vec_add_ba(&quad.v[0], &tracer->pos, &side);
    vec_sub_ab(&quad.v[1], &tracer->pos, &side);
    vec_add_ba(&quad.v[2], &end, &side);
    vec_sub_ab(&quad.v[3], &end, &side);
    func_003D2DA0(&quad, 0, 0);
    quad.col[0] = quad.col[2];
    quad.col[1] = quad.col[3];
    quad.col[3] = 0x108080;
    quad.col[2] = 0x108080;
    *(vu0_q *)&quad.v[0] = *(vu0_q *)&quad.v[2];
    *(vu0_q *)&quad.v[1] = *(vu0_q *)&quad.v[3];
    vec_add_ba(&quad.v[2], &quad.v[2], &half_length);
    vec_add_ab(&quad.v[3], &quad.v[3], &half_length);
    func_003D2DA0(&quad, 0, 0);
    func_003D93B0(&quad, 0xE, 1, 0x80);
    quad.col[1] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.col[0] = ((s32)(alpha * 64.0f) << 24) | 0x40FF;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    quad.col[3] = 0x40FF;
    quad.col[2] = 0x40FF;
    func_0038CF68(&side, &side, 0.6f);
    vec_add_ba(&quad.v[0], &tracer->pos, &side);
    vec_sub_ab(&quad.v[1], &tracer->pos, &side);
    vec_add_ab(&end, &tracer->pos, &half_length);
    vec_add_ba(&end, &end, &half_length);
    vec_add_ab(&quad.v[2], &end, &side);
    vec_sub_ab(&quad.v[3], &end, &side);
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L39_0054D9D8 */

/* localdecomp:start func_L39_0054DD90 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054DD90;
typedef int Q_0054DD90 __attribute__((mode(TI)));

extern f32 D_L39_0024B090 __attribute__((section(".sdata")));
extern f32 D_L39_0024B094 __attribute__((section(".sdata")));
extern f32 D_L39_0024B098 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B090, 4");
__asm__(".extern D_L39_0024B094, 4");
__asm__(".extern D_L39_0024B098, 4");
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern s32 func_L39_005BE900(void *, s32, f32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);

/* Throws sparks from the hit point, spread around the direction towards the hero: 15, 10 or 5
   depending on the camera distance, none when out of view. */
void func_L39_0054DD90(void *hit_pos_arg, u8 *hero) {
    V4_0054DD90 *hit_pos = hit_pos_arg;
    V4_0054DD90 to_hero;
    V4_0054DD90 sphere;
    V4_0054DD90 velocity;
    V4_0054DD90 pos;
    f32 view_distance[4];
    f32 heading;
    f32 scale;
    f32 pitch;
    s32 count;
    f32 size;
    s32 life;
    s32 i;
    f32 yaw;

    count = 15;
    vec_sub_ab(&to_hero, hero + 0x23A0, hit_pos);
    heading = func_0038D160(to_hero.x, to_hero.y);
    *(Q_0054DD90 *)&sphere = *(Q_0054DD90 *)hit_pos;
    sphere.w = 0.5f;
    if (func_L39_005BE900(&sphere, (s32)view_distance, D_L39_0024B098) > 0) {
        if (!(view_distance[0] < D_L39_0024B090 * D_L39_0024B090)) {
            if (view_distance[0] < D_L39_0024B094 * D_L39_0024B094) {
                count = 10;
            } else {
                count = 5;
            }
        }
    } else {
        count = 0;
    }
    for (i = 0; i < count; i++) {
        scale = func_L39_005B4410(0.5f, 1.0f);
        life = func_L39_005B4468(1.0f, 2.0f);
        size = func_L39_005B4410(0.05f, 0.2f) * 210000.0f;
        pitch = func_L39_005B4410(0.0f, 1.3962634f);
        yaw = func_0038DAB8(heading, func_L39_005B4468(0.0f, 1.3962634f));
        func_00382760(&velocity, scale * 0.020000001f, yaw, pitch);
        pos.x = hit_pos->x + func_L39_005B4468(0.0f, 0.1f);
        pos.y = hit_pos->y + func_L39_005B4468(0.0f, 0.1f);
        pos.z = hit_pos->z + func_L39_005B4468(0.0f, 0.1f);
        size = func_L39_005B4410(0.05f, 0.2f) * 210000.0f;
        func_L01_0046A610(&pos, &velocity, 0x19, 0x7F, 0x7F7F7F, life, size, 500.0f, 1.0f, 0.0f, 0.0f);
    }
}
/* localdecomp:end func_L39_0054DD90 */

/* localdecomp:start func_L39_0054E010 */
#include "vu0.h"
typedef int Q_0054E010 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_0054E010;

typedef union {
    u8 b[8];
    u32 w[2];
} Buf_0054E010;

typedef struct {
    u8 p0[0x10C]; f32 f10C; u8 p110[0x134 - 0x110]; f32 f134; u8 p138[0x13C - 0x138]; f32 f13C;
} Pad_0054E010;

typedef struct O_0054E010 {
    u8 p0[0x14];
    void **vt;
    u8 p18[0x170 - 0x18];
    Q_0054E010 q170;
    u8 p180[0x3B0 - 0x180];
    V_0054E010 v3B0;
    u8 p3C0[0x3E0 - 0x3C0];
    s32 w3E0;
    u8 p3E4[0x474 - 0x3E4];
    s32 w474;
    u8 p478[0x1078 - 0x478];
    s32 w1078;
    u8 p107C[0x122C - 0x107C];
    s32 w122C;
    u8 p1230[0x1250 - 0x1230];
    f32 f1250;
    u8 p1254[0x1280 - 0x1254];
    u16 h1280;
    u8 p1282[0x12C0 - 0x1282];
    f32 f12C0;
    u8 p12C4[0x1338 - 0x12C4];
    s32 w1338;
    s32 w133C;
    u8 p1340[0x19E4 - 0x1340];
    u8 b19E4;
    u8 p19E5;
    u8 b19E6;
    u8 p19E7[0x1A07 - 0x19E7];
    u8 b1A07;
    u8 b1A08;
    u8 p1A09[0x1A0D - 0x1A09];
    u8 b1A0D;
    u8 p1A0E[0x1A14 - 0x1A0E];
    u8 b1A14;
    u8 p1A15[0x1A40 - 0x1A15];
    u8 b1A40[0x2470 - 0x1A40];
    s32 w2470;
    u8 p2474[0x24C9 - 0x2474];
    u8 b24C9;
    u8 p24CA[0x24FE - 0x24CA];
    u8 b24FE;
    u8 p24FF;
    u8 b2500;
    u8 p2501[0x2534 - 0x2501];
    Pad_0054E010 *pad;
    u8 p2538[0x2544 - 0x2538];
    s32 w2544;
} O_0054E010;

typedef struct {
    s16 h0;
    u8 p2[2];
    f32 f4;
    f32 f8;
    f32 fC;
    s32 w10;
    s32 w14;
    u8 p18[0x20 - 0x18];
    s32 w20;
    s32 w24;
    u8 p28[0x2C - 0x28];
    s16 h2C;
    s16 h2E;
    s32 w30;
    u8 p34[0x3C - 0x34];
    O_0054E010 *o;
    V_0054E010 v40;
} M_0054E010;

typedef struct {
    u8 p0[0x10];
    V_0054E010 pos;
    u8 b20;
    u8 p21[0x31 - 0x21];
    u8 b31;
    u8 p32[2];
    u16 h34;
    u8 p36[0x42 - 0x36];
    u8 b42;
    u8 b43;
    u8 p44[0x60 - 0x44];
    u8 b60;
    u8 p61[0x68 - 0x61];
    M_0054E010 *m;
    u8 p6C[0xD0 - 0x6C];
    V_0054E010 vD0;
} Self_0054E010;

typedef struct {
    u8 p0[0x26];
    u8 b26;
    u8 p27[0x2C - 0x27];
    u32 w2C;
    f32 x30, y30, z30;
    f32 x3C, y3C, z3C;
    u8 p48[0x50 - 0x48];
} S_0054E010;

typedef struct {
    u8 p0[0xD0];
    u8 bD0;
    u8 pD1[0xDC - 0xD1];
    void *owner;
} Slot_0054E010;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    V_0054E010 v10;
} Info_0054E010;

extern u8 D_L39_004997E0[];
extern f32 D_L39_0024B0A8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B0B8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B0C8[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B0D8[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B0A8, 4");
__asm__(".extern D_L39_0024B0B8, 4");
__asm__(".extern D_L39_0024B0C8, 4");
__asm__(".extern D_L39_0024B0D8, 4");
extern f32 D_L39_0024B700[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B710[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B720[] __attribute__((section(".sdata")));
extern f32 D_L39_0024B730[] __attribute__((section(".sdata")));
extern s32 D_001D7AE8_sda;
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern s32 D_L39_0024BD14[2];
extern f32 D_L39_0025D770[];
typedef struct { u8 pA4[0xA4]; u8 flags[0x100]; } Tab_0054E010;
extern Tab_0054E010 D_001A5810;
extern u8 D_001FE020[];
extern u8 D_L39_00470600[];
extern Info_0054E010 D_L39_002667C0[];

extern void func_L01_00444F38(u8 *, s32, s32, s32, s32);
extern void func_00382810(s32, s32, s32, f32, f32, f32, f32);
extern void func_L01_004B14C8(s32);
extern void func_L01_00404AD8(void *, void *);
extern void func_L39_0054FAB8(u8 *);
extern s32 func_L39_00620CF8(u8 *, s32);
extern void func_L01_003F6F20(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern s32 func_L39_00639D90(void *);
extern u32 func_L39_005FFD20(void *, void *, s32, f32);
extern f32 func_0038D160(f32, f32);
extern void func_L39_0061C4D0(u8 *, u8 **);
extern s32 func_L39_005F33E0(s32, s32, void *);
extern void func_L39_005F3088(s32);
extern s32 func_L39_006732D0(void *p, s32 a1, s32 a2, s32 a3);
extern void func_L39_00621D60(void *, s32);
extern s32 func_L01_003F2058(void *, void *);
extern u8 *func_L39_0061D1D8(s32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_0038CF00(void *, void *);
extern s32 func_L39_00550638(u8 *, f32 *);
extern u8 *func_00382348(void *);
extern void func_L01_00511158(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_L39_00632678(u8 *, f32 *);
extern f32 func_0038CE68(void *, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L39_0054F4E0(u8 *, u8 *, s32, s32, s32);
extern void func_L01_003F2278(s32, void *);
extern s32 func_L01_0040E050(void *);
extern void func_L01_00424D88(s32);
extern s32 func_L39_0059EA90(void *, s32, f32, f32);

/* the obfuscated byte at p, decoded (key table D_L39_004997E0) */
static __inline__ u32 decode_0054E010(u8 *p) {
    Buf_0054E010 buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* player state (o->b19E4, decoded) == 0x1D */
static __inline__ s32 respawning_0054E010(O_0054E010 *o) {
    Buf_0054E010 buf;
    u8 *p = &o->b19E4;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;
    u32 r;

    if (*p == 0) {
        r = 0;
    } else {
        n = *p;
        k = ((u32)p - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)p;
        r = buf.w[1] ^ buf.w[0];
        buf.w[1] = r;
    }
    return (r ^ 0x1D) == 0;
}

/* the player is on this console */
static __inline__ s32 isLocal_0054E010(O_0054E010 *o) {
    return o->b1A14;
}

/* set the local player's camera field of view */
static __inline__ void camera_0054E010(O_0054E010 *o, f32 fov, f32 speed, f32 b) {
    if (o->b1A14 != 0) {
        func_00382810(o->b24C9, 0, 3, fov, speed, b, 0.0f);
    }
}

/* Builds a vector from 3 floats with w = 0. */
static __inline__ void vset_0054E010(V_0054E010 *out, f32 *in) {
    out->x = in[0];
    out->y = in[1];
    out->z = in[2];
    out->w = 0.0f;
}

/* Per-frame update of the held Flux Rifle: handles the scope (zoom, turn sensitivity, hiding the
   gun), works out the aim of a shot event and fires it, and runs the reload timer and muzzle
   light. */
void func_L39_0054E010(u8 *weapon) {
    Self_0054E010 *rifle = (Self_0054E010 *)weapon;
    V_0054E010 rifle_pos;
    M_0054E010 *pvars;
    O_0054E010 *holder;
    u8 *target_guber;
    u8 *target;
    O_0054E010 *target_hero;
    u8 *damage_record;
    f32 dist;
    f32 aim_height;
    f32 zoom_fraction;
    s32 snd;
    s32 busy;
    s32 idx;
    s32 flag;
    s32 shot_event;
    O_0054E010 *target_vehicle;
    s32 fl;
    s32 flag2;

    pvars = rifle->m;
    holder = pvars->o;
    if (rifle->b42 == rifle->b43 && (rifle->b60 & 2)) {
        func_L01_00444F38(weapon, 1, 0, 2, 0);
    }
    if (holder != 0 && holder->w474 == 3) {
        if (rifle->b20 == 0) {
            return;
        }
        idx = holder->b24C9;
        if (isLocal_0054E010(holder)) {
            D_L39_0024B710[idx] = D_L39_0024B0A8[idx];
            D_L39_0024B720[idx] = D_L39_0024B0B8[idx];
            D_L39_0024B730[idx] = D_L39_0024B0C8[idx];
            D_L39_0024B700[idx] = D_L39_0024B0D8[idx];
            func_00382810(idx, 0, 3, 1.1100293f, 0.005f, 0.2f, 0.0f);
            D_001D7AE8_sda = 0xE0;
            func_L01_004B14C8(1);
        }
        if (pvars->w10 >= 0) {
            func_L01_00424D88(pvars->w10);
        }
        pvars->w10 = -1;
        return;
    }
    rifle_pos = rifle->pos;
    /* State 0x1D is probably scoped aiming: the local player sees the scope overlay instead of
       the gun. */
    if (holder != 0 && respawning_0054E010(holder) && rifle->b20 != 0) {
        if (isLocal_0054E010(holder)) {
            rifle->b31 = 0;
            rifle->h34 |= 1;
            func_L01_00404AD8(func_L39_0054FAB8, weapon);
            if (*D_L39_00241120 == 1) {
                D_L39_0024BD14[1] = 1;
            }
        }
        if (holder->b1A08 == 0 && holder->f1250 >= 1.0f) {
            pvars->h2C = 1;
            pvars->w30 = holder->w122C;
        } else {
            pvars->h2C = 0;
            pvars->w30 = 0;
        }
        if (holder->w2470 == 0 && pvars->h2C != 0) {
            pvars->h2E++;
            if (pvars->h2E >= 0x1A) {
                pvars->h2E = 0;
            }
            if (pvars->f4 <= 0.0f && func_L39_00620CF8((u8 *)holder, -1) != 0 && pvars->h2E >= 5 && isLocal_0054E010(holder)) {
                func_L01_003F6F20(holder->b24C9, rifle, 0x200000FF, 0, 0x20, -1, 4, 0.8f, 0.0f, 90.0f, 0.5f, 0.5f,
                                  40.0f, 40.0f);
            }
        }
    } else if (holder != 0) {
        if (func_L39_00639D90(holder) != 0) {
            u32 c = func_L39_005FFD20(&holder->w1338, &holder->w133C, 0, 150.0f);

            if (isLocal_0054E010(holder)) {
                func_L01_003F6F20(holder->b24C9, rifle, c, 0, 0x20, -1, 4, 0.5f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f,
                                  40.0f);
            }
        }
        if (holder != 0 && isLocal_0054E010(holder)) {
            D_L39_0024BD14[1] = 0;
        }
    }
    switch (rifle->b20) {
    case 0:
        pvars->h0 = 0;
        pvars->f4 = 0.36666667f;
        rifle->b20 = 2;
        {
            f32 t = func_0038D160(1.0f, D_L39_0025D770[0]) * 2.0f;

            pvars->f8 = t;
            pvars->fC = t + (0.17453292f - t) * 0.25f;
        }
        func_L39_0061C4D0(weapon, (u8 **)&pvars->o);
        holder = pvars->o;
        if (isLocal_0054E010(holder)) {
            s32 n = holder->b24C9;

            D_L39_0024B0A8[n] = D_L39_0024B710[n];
            D_L39_0024B0B8[n] = D_L39_0024B720[n];
            D_L39_0024B0C8[n] = D_L39_0024B730[n];
            D_L39_0024B0D8[n] = D_L39_0024B700[n];
        }
        pvars->w14 = 0;
        pvars->w10 = -1;
        pvars->w20 = -1;
        pvars->w24 = -1;
        pvars->h2C = 0;
        pvars->h2E = 0;
        pvars->w30 = 0;
        break;
    case 1: {
        V_0054E010 a;
        V_0054E010 b;

        flag = 0;
        if ((decode_0054E010(&holder->b19E4) ^ 1) == 0) {
            ((void (*)(void *, s32, s32, s32, s32))holder->vt[0x34 / 4])(holder, 0x1D, 1, 0, 1);
        }
        busy = 0;
        if ((decode_0054E010(&holder->b19E4) ^ 1) == 0 || respawning_0054E010(holder) || holder->b24FE != 0 ||
            holder->b2500 != 0) {
            busy = 1;
        }
        if ((u8)busy) {
            if (pvars->h0 == 0 && isLocal_0054E010(holder)) {
                D_001D7AE8_sda = 0;
            }
            pvars->h0 = 1;
        }
        if (holder->w3E0 != 0) {
            holder->w1078 = holder->w3E0;
        }
        busy = 0;
        if ((decode_0054E010(&holder->b19E4) ^ 1) == 0 || respawning_0054E010(holder) || holder->b24FE != 0 ||
            holder->b2500 != 0) {
            busy = 1;
        }
        if ((u8)busy) {
            f32 x;

            if (D_001A5810.flags[holder->w2544] != 0) {
                x = -holder->pad->f10C;
            } else {
                x = holder->pad->f134;
                if (x < holder->pad->f13C) {
                    x = -holder->pad->f13C;
                }
            }
            if (fabs_asm(x) >= 1.0f) {
                x += x;
            }
            if (x > 0.0f && pvars->fC > 0.17453292f) {
                s32 snd = pvars->w20;

                if (snd == -1 || ((Slot_0054E010 *)(D_001FE020 + (snd << 7)))->owner != rifle ||
                    ((Slot_0054E010 *)(D_001FE020 + (snd << 7)))->bD0 == 0) {
                    pvars->w20 = func_L39_005F33E0(2, 4, rifle);
                }
                pvars->fC -= x * 0.02f;
            } else if (x < 0.0f && pvars->fC < pvars->f8) {
                s32 snd = pvars->w20;

                if (snd == -1 || ((Slot_0054E010 *)(D_001FE020 + (snd << 7)))->owner != rifle ||
                    ((Slot_0054E010 *)(D_001FE020 + (snd << 7)))->bD0 == 0) {
                    pvars->w20 = func_L39_005F33E0(3, 4, rifle);
                }
                pvars->fC -= x * 0.02f;
            } else {
                snd = pvars->w20;
                if (snd != -1) {
                    u8 *slot = D_001FE020 + (snd << 7);
                    if (*(Self_0054E010 **)(slot + 0xDC) == rifle && slot[0xD0] != 0) {
                        func_L39_005F3088(snd);
                    }
                }
                pvars->w20 = -1;
            }
            if (pvars->fC > pvars->f8) {
                pvars->fC = pvars->f8;
            } else if (pvars->fC < 0.17453292f) {
                pvars->fC = 0.17453292f;
            }
            camera_0054E010(holder, pvars->fC, 0.02f, 0.2f);
            if (isLocal_0054E010(holder)) {
                func_L01_004B14C8(0);
            }
            pvars->o->f12C0 = 200.0f;
            pvars->o->h1280 |= 0x20;
        } else {
            snd = pvars->w20;
            if (snd != -1) {
                u8 *slot = D_001FE020 + (snd << 7);
                if (*(Self_0054E010 **)(slot + 0xDC) == rifle && slot[0xD0] != 0) {
                    func_L39_005F3088(snd);
                }
            }
            pvars->w20 = -1;
            if (pvars->h0 != 0) {
                pvars->fC = pvars->f8 + (0.17453292f - pvars->f8) * 0.25f;
                camera_0054E010(holder, pvars->f8, 0.005f, 0.2f);
                pvars->h0 = 0;
                if (isLocal_0054E010(holder)) {
                    D_001D7AE8_sda = 0xE0;
                    func_L01_004B14C8(1);
                }
            }
            pvars->o->f12C0 = 75.0f;
            pvars->o->h1280 &= ~0x20;
        }
        zoom_fraction = (pvars->fC - 0.17453292f) / (pvars->f8 - 0.17453292f);
        if (isLocal_0054E010(holder)) {
            D_L39_0024B710[holder->b24C9] = (D_L39_0024B0A8[holder->b24C9] - 0.03f) * zoom_fraction + 0.03f;
            D_L39_0024B720[holder->b24C9] = (D_L39_0024B0B8[holder->b24C9] - 0.4f) * zoom_fraction + 0.4f;
            D_L39_0024B700[holder->b24C9] = (D_L39_0024B0D8[holder->b24C9] - 0.010471975f) * zoom_fraction + 0.010471975f;
        }
        {
        V_0054E010 pos;
        S_0054E010 s;
        V_0054E010 v;

        shot_event = func_L39_006732D0(holder->b1A40, 0, 1, (s32)&s);
        if (shot_event == 8) {
            func_L39_00621D60(holder, -1);
            pvars->w24 = func_L01_003F2058(D_L39_00470600, holder->pad);
            target_guber = func_L39_0061D1D8(s.w2C);
            if (target_guber != 0) {
                target = ((u8 * (*)(u8 *))(*(void ***)(target_guber + 0x14))[0x10 / 4])(target_guber);
            } else {
                target = 0;
            }
            target_hero = 0;
            if (target_guber != 0 && (target_guber[3] & 0xF) == 0) {
                target_hero = (O_0054E010 *)target_guber;
            }
            target_vehicle = 0;
            if (target_guber != 0 && (target_guber[3] & 0xF) == 3) {
                target_vehicle = (O_0054E010 *)target_guber;
            }
            if (!isLocal_0054E010(holder)) {
                func_003C2F58(rifle, 0, &pos);
                dist = 0.0f;
                flag2 = 0;
                if (target != 0) {
                    dist = func_0038CF00(&pos, target + 0x10);
                }
                if (s.b26 & 0x40) {
                    if (target != 0) {
                        fl = 1;
                    } else {
                        fl = 0;
                    }
                } else {
                    fl = 1;
                }
                if (s.b26 & 0x80) {
                    if (func_L39_00550638(weapon, (f32 *)&pos) == 0) {
                        flag2 = 1;
                        vset_0054E010(&pos, &s.x30);
                    }
                }
                if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || dist > 190.0f) {
                    if (holder->b1A08 == 1) {
                        func_0038CF68(&pvars->v40, &rifle->vD0, -1.0f);
                    } else if (s.b26 & 0x40) {
                        if (target != 0 && s.w2C != 0xFFFFFFFF) {
                            vset_0054E010(&v, &s.x3C);
                            vec_add_ab(&pvars->v40, target + 0x10, &v);
                        } else {
                            vset_0054E010(&pvars->v40, &s.x3C);
                        }
                        vec_sub_ab(&pvars->v40, &pvars->v40, &pos);
                        func_0038CF68(&pvars->v40, &pvars->v40, 1.0f);
                    } else {
                        vset_0054E010(&pvars->v40, &s.x3C);
                    }
                } else {
                    if (s.b26 & 0x40) {
                        vset_0054E010(&v, &s.x3C);
                        vec_add_ab(&v, &v, target + 0x10);
                    } else {
                        damage_record = func_00382348(target);
                        if (damage_record != 0) {
                            if (target_hero != 0) {
                                aim_height = *(f32 *)(damage_record + 0x10);
                                if ((decode_0054E010(&target_hero->b19E6) ^ 0xC) == 0) {
                                    aim_height -= 0.1f;
                                } else {
                                    aim_height += 0.5f;
                                }
                                func_L01_00511158(target_hero, &v, target + 0x10, aim_height);
                            } else {
                                *(Q_0054E010 *)&v = *(Q_0054E010 *)(target + 0x10);
                                v.z += *(f32 *)(damage_record + 0x10);
                            }
                        }
                    }
                    {
                    V_0054E010 d;
                    V_0054E010 e;

                    if (flag2 == 0 && func_003D3CB0(&pos, &v, 2, 0, 0) != 0) {
                        vset_0054E010(&e, &s.x30);
                        vec_sub_ab(&d, &e, &pos);
                        func_L01_00511158(holder, &pos, &pos, func_L39_00632678((u8 *)holder, (f32 *)&d));
                    }
                    if (target_hero != 0) {
                        *(Q_0054E010 *)&a = target_hero->q170;
                    } else if (target_vehicle != 0) {
                        *(Q_0054E010 *)&a = *(Q_0054E010 *)((u8 *)target_vehicle + 0x270);
                    } else {
                        qzero(&a);
                    }
                    flag = 1;
                    func_0038CE20(&a, &a, (f32)(s32)(dist / 32.000004f + 0.9f));
                    vec_add_ba(&b, &v, &a);
                    vec_sub_ab(&d, &b, &pos);
                    func_0038CF68(&pvars->v40, &d, 1.0f);
                    if (func_0038CE68(&pvars->v40, &rifle->vD0) > 0.4f) {
                        func_0038CF68(&pvars->v40, &rifle->vD0, -1.0f);
                        flag = 0;
                        func_003C2F58(rifle, 0, &pos);
                    }
                    }
                }
            } else {
                vset_0054E010(&pvars->v40, &s.x3C);
                vset_0054E010(&pos, &s.x30);
                if (s.b26 & 0x40) {
                    fl = 1;
                } else {
                    fl = 0;
                }
            }
            func_003C3A10(rifle, 2, 0, 0);
            snd = pvars->w20;
            if (snd != -1) {
                u8 *slot = D_001FE020 + (snd << 7);
                if (*(Self_0054E010 **)(slot + 0xDC) == rifle && slot[0xD0] != 0) {
                    func_L39_005F3088(snd);
                }
            }
            pvars->w20 = -1;
            func_L39_005F33E0(0, 0, rifle);
            func_L39_0054F4E0(weapon, (u8 *)&pos, (s32)target, fl, flag ? (s32)&b : 0);
        } else if (shot_event == 4) {
            func_L39_005F33E0(1, 0, rifle);
        }
        if ((shot_event != 8 || holder->b1A07 == 0) && pvars->w24 >= 0) {
            func_L01_003F2278(pvars->w24, holder->pad);
            pvars->w24 = -1;
        }
        }
        break;
    }
    case 2:
        holder->b1A0D = 1;
        if (func_L01_0040E050(&pvars->f4) != 0) {
            holder->b1A0D = 0;
            rifle->b20 = 1;
        }
        break;
    }
    if (pvars->w14 == 0) {
        return;
    }
    if (func_0038CAD0(&pvars->w14) != 0) {
        if (pvars->w10 >= 0) {
            func_L01_00424D88(pvars->w10);
        }
        pvars->w10 = -1;
    } else {
        if (pvars->w10 == -1) {
            pvars->w10 = ((s32 (*)(void *, f32, f32, s32))func_L39_0059EA90)(&rifle->pos, 10.0f, 0.0f, 0xFF0000FF);
        }
        if (pvars->w10 >= 0) {
            V_0054E010 a;
            V_0054E010 b;

            if (holder->b1A08 == 1) {
                func_003C2F58(rifle, 0, &a);
                func_0038CF68(&b, &rifle->vD0, -1.5f);
            } else {
                func_003C2F58(rifle, 0, &a);
                func_0038CF68(&b, &holder->v3B0, 1.5f);
            }
            vec_add_ab(&D_L39_002667C0[pvars->w10].v10, &a, &b);
            D_L39_002667C0[pvars->w10].v10.w = 10.0f;
            {
                f32 t = (f32)pvars->w14 / 25.0f;

                D_L39_002667C0[pvars->w10].f4 = t;
                D_L39_002667C0[pvars->w10].f0 = t * 0.75f;
            }
            D_L39_002667C0[pvars->w10].f8 = 0.0f;
        }
    }
}
/* localdecomp:end func_L39_0054E010 */

/* localdecomp:start func_L39_0054F4E0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad1[0x24 - 0x22];
    f32 f24;
    u8 pad2[0x30 - 0x28];
    f32 f30;
    u8 pad3[0x80 - 0x34];
} Ent_0054F4E0;

extern Ent_0054F4E0 D_L39_0049C890[];
extern u8 D_L39_004997E0[];
extern u8 D_L39_0025F760[];
__asm__(".extern D_L39_00242930, 16");
extern u8 D_L39_00242930[] __attribute__((section(".sdata")));
extern s32 func_L39_0059EA90(void *, s32, f32, f32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L01_00446780(void *, void *, s32, f32, f32, f32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_0038CEA8(void *);
extern u8 *func_L39_00550700(void *, void *, void *, s32, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern void func_00382580(void *, f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L01_00474078(void *, void *, s32, f32, f32, f32, f32, s32, s32, s32, s32);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, s32, s32, s32, void *, f32, s32);
extern u8 *func_L01_00470C78(u8 *position, s32 life, f32 size, f32 start_size, s32 colour, s32 a3, s32 spin,
                             void *velocity, s32 t2, s32 t3, s16 arg8, s32 arg9);

/* Fires a Flux Rifle shot from pos: muzzle light, damage around the muzzle, the shot itself
   (ending at a wall that is between gun and muzzle) and, unless the local player is scoped,
   muzzle particles. */
void func_L39_0054F4E0(u8 *rifle, u8 *muzzle_pos, s32 target, s32 a3, s32 predicted_point) {
    vu0_v4 velocity;
    vu0_v4 tmp;
    u8 *pvars;
    u8 *hero;
    u8 *state_byte;
    u8 *shot;
    s32 hero_state;
    s32 i;
    s32 j;

    pvars = *(u8 **)(rifle + 0x68);
    hero = *(u8 **)(pvars + 0x3C);
    *(s32 *)(pvars + 0x10) = func_L39_0059EA90(muzzle_pos, 0xFF0000FF, 10.0f, 0.0f);
    *(s32 *)(pvars + 0x14) = 0x19;
    {
        s32 id = 3;
        Ent_0054F4E0 *e;

        if (func_L39_00648AE0(hero, id)) {
            e = &D_L39_0049C890[D_L39_0049C890[id].b21];
        } else {
            e = &D_L39_0049C890[id];
        }
        func_L01_00446780(rifle, muzzle_pos, 0x110001, 0.3f, e->f30, 1.0f, 0, 1, 0);
    }
    {
        s32 id = 3;
        Ent_0054F4E0 *e;

        if (func_L39_00648AE0(hero, id)) {
            e = &D_L39_0049C890[D_L39_0049C890[id].b21];
        } else {
            e = &D_L39_0049C890[id];
        }
        func_0038CF68(&velocity, pvars + 0x40, e->f24 * 0.020000001f);
    }
    state_byte = hero + 0x19E4;
    if (hero[0x1A14] != 0 && (({
            u8 *b;
            s32 n;
            s32 m;
            s32 k;
            s32 v;

            if (hero[0x19E4] == 0) {
                v = 0;
            } else {
                n = hero[0x19E4];
                m = n + 1;
                k = ((s32)state_byte - n) & 7;
                b = (u8 *)&tmp;
                for (i = 0; i < 40; i += 5) {
                    *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                ((u32 *)&tmp)[0] ^= (u32)(hero + 0x19E4);
                ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
                v = ((u32 *)&tmp)[1];
            }
            v;
        }) ^ 0x1D) == 0) {
        shot = func_L39_00550700(muzzle_pos, &velocity, *(void **)(pvars + 0x3C), target, 1, a3, 0);
        if (shot) {
            *(u8 **)(shot + 0xB8) = rifle;
        }
    } else {
        if (func_003D3CB0(rifle + 0x10, muzzle_pos, 0, *(void **)(*(u8 **)(pvars + 0x3C) + 0x424), 0)) {
            predicted_point = 0;
            vec_sub_ba(&tmp, D_L39_0025F760, rifle + 0x10);
            func_0038CF68(&tmp, &tmp, func_0038CEA8(&tmp) - 0.05f);
            vec_add_ba(muzzle_pos, &tmp, rifle + 0x10);
        }
        shot = func_L39_00550700(muzzle_pos, &velocity, *(void **)(pvars + 0x3C), target, 0, a3, predicted_point);
        if (shot) {
            *(u8 **)(shot + 0xB8) = rifle;
        }
    }
    {
        u8 *b;
        s32 n;
        s32 m;
        s32 k;

        if (hero[0x19E4] == 0) {
            hero_state = 0;
        } else {
            n = hero[0x19E4];
            m = n + 1;
            k = ((s32)state_byte - n) & 7;
            b = (u8 *)&tmp;
            for (i = 0; i < 40; i += 5) {
                *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
            }
            ((u32 *)&tmp)[0] ^= (u32)state_byte;
            ((u32 *)&tmp)[1] ^= ((u32 *)&tmp)[0];
            hero_state = ((u32 *)&tmp)[1];
        }
    }
    if ((hero_state ^ 0x1D) != 0 || hero[0x1A14] == 0) {
        vu0_v4 spark_velocity;

        func_003C2F58(rifle, 0, &tmp);
        for (j = 0; j < 10; j++) {
            func_00382580(&spark_velocity, 0.100000009f, 0.200000018f);
            func_L01_00474078(&tmp, &spark_velocity, (func_L39_005B43C8(10, 25) * 5 + 2) / 6, 0.075f, 0.25f, 0.5f, 0.5f,
                              0x80408020, 0xFF00, 0, 0);
        }
        func_L01_0046B458(&tmp, 0xE, 3.5f, 0.1f, 0xBF408020, 2, 1, D_L39_00242930, 0.0f, 1);
        func_L01_0046B458(&tmp, 0xE, 2.5f, 0.1f, 0xBF406020, 2, -1, D_L39_00242930, 0.0f, 1);
        func_L01_0046B458(&tmp, 0xE, 1.75f, 0.1f, 0xC0FFFFFF, 2, 1, D_L39_00242930, 0.0f, 1);
        func_L01_0046B458(&tmp, 0xE, 1.25f, 0.1f, 0xB0FFFFFF, 2, -1, D_L39_00242930, 0.0f, 1);
        func_L01_00470C78((u8 *)&tmp, 0x11, 0.71999997f, 0.56f, 0x46787878, 2, 2, D_L39_00242930, 0, 2, 6, 1);
        func_L01_00470C78((u8 *)&tmp, 0x11, 1.36f, 0.56f, 0x46787878, 2, -1, D_L39_00242930, 1, 2, 6, 1);
        func_L01_00470C78((u8 *)&tmp, 0x11, 1.6f, 1.2f, 0x2D787878, 2, 1, D_L39_00242930, 1, 2, 6, 1);
    }
}
/* localdecomp:end func_L39_0054F4E0 */
