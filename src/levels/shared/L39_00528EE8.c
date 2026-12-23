#include "common.h"

/* declared by functions of L39_00528D28.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern f32 func_L39_005B4410(f32, f32);

/* localdecomp:start func_L39_00528EE8 */
#include "vu0.h"
extern f32 func_L39_005B4468(f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0019D510(void);
extern u8 *func_L01_0046A610(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern u8 *D_L39_00296874[];
typedef struct { u8 pad0[0x38]; f32 x38; } M_00528EE8;
typedef struct { u8 pad0[0x10]; f32 pos[4]; u8 pad20[0x68 - 0x20]; M_00528EE8 *x68; } O_00528EE8;

/* Spawns one drifting ember behind a projectile, at a random point along its last movement; half
   the time dark and fast, otherwise colored. */
void func_L39_00528EE8(void *arg, void *arg2) {
    O_00528EE8 *projectile = arg;
    f32 *move = arg2;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 point[4] __attribute__((aligned(16)));
    M_00528EE8 *pvars = projectile->x68;
    f32 speed;
    s32 n;
    s32 a;
    s32 color;
    s32 cnt;
    u8 *particle;

    speed = func_L39_005B4410(200.0f, 1000.0f);
    n = (s32)func_L39_005B4468(1.0f, 3.0f);
    *(u128_t *)point = 0;
    point[0] = func_L39_005B4410(-1.0f, 1.0f);
    point[1] = func_L39_005B4410(-1.0f, 1.0f);
    point[2] = func_L39_005B4410(-1.0f, 1.0f);
    *(u128_t *)velocity = *(u128_t *)point;
    func_0038CF68(velocity, velocity, func_L39_005B4410(0.1f, 0.2f) * 0.020000001f);
    func_0038CF68(point, move, -func_L39_005B4410(0.002f, 0.020000001f));
    vec_add_ab(velocity, velocity, point);
    func_0038CF68(point, move, func_L39_005B4410(0.0f, 1.0f) * pvars->x38);
    vec_add_ab(point, point, projectile->pos);
    if (func_0019D510() & 1) {
        a = 0x40;
        color = 0;
        speed += speed;
    } else {
        a = 0x7F;
        color = 0x406080;
    }
    cnt = func_L39_005B43C8(0x1C, 0x28);
    particle = func_L01_0046A610(point, velocity, (cnt * 5 + 2) / 6, a, color, n, 273000.0f, speed, 1.0f, 0.0f, 0.0f);
    if (particle != 0) {
        particle[2] = *D_L39_00296874[0];
        particle[3] = (a == 0x7F) ? 0x48 : 0x44;
    }
}
/* localdecomp:end func_L39_00528EE8 */

/* localdecomp:start func_L39_00529130 */
typedef struct { u8 pad0[0xAA]; s16 xAA; } T_00529130;
typedef struct { u8 pad0[0x24]; f32 x24; } U_00529130;
typedef struct {
    u8 pad0[0x10]; u128_t x10; u128_t x20; T_00529130 *x30; u8 x34[4]; f32 x38; f32 x3C; f32 x40; f32 x44;
    u8 pad48[0x5C - 0x48]; f32 x5C; s32 x60;
} M_00529130;
typedef struct {
    u8 pad0[0x10]; u128_t x10; u8 pad20[4]; U_00529130 *x24; u8 pad28[4]; f32 x2C; u8 pad30; u8 x31; u8 pad32[0x68 - 0x32];
    M_00529130 *x68; u8 pad6C[0xAA - 0x6C]; u16 xAA; u8 padAC[0xF4 - 0xAC]; f32 xF4; f32 xF8;
} O_00529130;
typedef struct {
    u128_t x0; void *x10; s32 x14; u8 x18; u8 x19; u16 x1A; f32 x1C; s32 x20; u8 pad24[4]; s32 x28; u8 pad2C[4];
} S_00529130;
typedef struct { u8 pad0[0x18]; T_00529130 *x18; s32 x1C; u128_t x20; u8 pad30[0x10]; u128_t x40; } G_00529130;
__asm__(".extern D_L39_0024CE1C, 16");
__asm__(".extern D_L39_0024112C, 16");
extern u8 *D_L39_0024CE1C;
extern s32 D_L39_0024112C;
extern G_00529130 D_L39_0025F740;
__asm__(".extern D_001D5A10_sda, 4");
__asm__(".extern D_L39_0024AA78, 4");
__asm__(".extern D_L39_0024AA7C, 4");
__asm__(".extern D_L39_0024AA80, 4");
extern s32 *D_001D5A10_sda;
extern f32 D_L39_0024AA78;
extern f32 D_L39_0024AA7C;
extern f32 D_L39_0024AA80;
extern void func_L18_00323B20(u8 *);
extern void func_L01_00404A10(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_L18_00457C10(f32, f32, f32, f32, f32, f32 *);
extern f32 func_0038CED8(void *);
extern f32 func_0038CEA8(void *);
extern void func_00382760(void *, f32, f32, f32);
extern void func_L39_00528EE8(void *, void *);
extern void func_0038CFB8(void *, void *, f32);
extern void func_L39_005FFDF8(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L39_005FFE78(void);
extern void func_L01_0040E790(f32 *, f32 *, f32 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_00528BF0(T_00529130 *, void *, void *, f32, f32);
extern void func_003C2880(void *);
extern s32 func_0038CAD0(void *);

/* Update of the homing projectile: grows it, eases its speed and turns it toward its target
   point, moves it and tests the path for a hit, exploding on a moby or a flagged surface. It is
   removed on impact, when a coordinate goes negative or when its timer runs out. */
void func_L39_00529130(O_00529130 *moby) {
    M_00529130 *pvars;
    u128_t path[2];
    vu0_v4 v;
    S_00529130 hit_record;
    vu0_v4 w;
    s32 hit;
    s32 a;
    T_00529130 *t;
    T_00529130 *tgt;
    T_00529130 *t2;
    u128_t *src;
    vu0_v4 *pw;
    u128_t *pos;
    f32 k;

    if (moby == 0 || (pvars = moby->x68) == 0) {
        return;
    }
    moby->x2C += (moby->x24->x24 - moby->x2C) * 0.0600000024f;
    pvars->x38 += (1.2f - pvars->x38) * 0.120000005f * 1.44f;
    func_L01_00404A10(func_L18_00323B20, moby);
    vec_sub_ba(&v, &pvars->x10, &moby->x10);
    moby->xF8 = func_L18_00457C10(moby->xF8, func_0038D160(v.x, v.y),
                               D_L39_0024AA7C, D_L39_0024AA78, D_L39_0024AA80, &pvars->x3C);
    moby->xF4 = func_L18_00457C10(moby->xF4, -func_0038D160(func_0038CED8(&v), v.z),
                               D_L39_0024AA7C, D_L39_0024AA78, D_L39_0024AA80, &pvars->x40);
    vec_sub_ab(&v, &pvars->x10, &pvars->x20);
    if (func_0038CEA8(&v) < 6.0f) {
        pvars->x44 *= func_0038CEA8(&v) / 6.0f;
    } else {
        pvars->x44 += 0.120000005f;
    }
    func_00382760(&path[1], pvars->x38, moby->xF8, -moby->xF4);
    if (moby->x31 != 0 && (*D_001D5A10_sda < 3 || (D_L39_0024112C & 1))) {
        func_L39_00528EE8(moby, &path[1]);
    }
    pos = &moby->x10;
    path[0] = moby->x10;
    vec_add_ab(&pvars->x20, &pvars->x20, &path[1]);
    moby->x10 = pvars->x20;
    if (((f32 *)&moby->x10)[0] < 0.0f || ((f32 *)&moby->x10)[1] < 0.0f || ((f32 *)&moby->x10)[2] < 0.0f) {
        func_003C2880(moby);
        return;
    }
    hit_record.x10 = moby;
    hit_record.x14 = 0x1030001;
    hit_record.x1C = pvars->x5C;
    hit_record.x20 = 1;
    hit_record.x0 = path[1];
    func_0038CFB8(&hit_record, &hit_record, 1.0f);
    ((f32 *)&hit_record.x0)[2] = 1.0f;
    ((f32 *)&hit_record.x0)[3] = 5627.9248f;
    hit_record.x18 = 3;
    hit_record.x19 = 3;
    hit_record.x1A = moby->xAA;
    hit_record.x28 = pvars->x60;
    a = -1;
    tgt = pvars->x30;
    if (D_L39_0024CE1C != 0) {
        a = *(s32 *)(D_L39_0024CE1C + 0x2548);
    }
    func_L39_005FFDF8(a);
    hit = func_003D3CB0(path, pos, 0, tgt, (s32)&hit_record);
    func_L39_005FFE78();
    if (hit != 0) {
        t = D_L39_0025F740.x18;
        if ((t != 0 && t != pvars->x30 && t->xAA != 0x15A5) || D_L39_0025F740.x1C > 0) {
            src = &D_L39_0025F740.x20;
            moby->x10 = *src;
            func_00382760(&path[1], pvars->x38, moby->xF8, -moby->xF4);
            pw = &w;
            func_L01_0040E790((f32 *)pw, (f32 *)&path[1], (f32 *)&D_L39_0025F740.x40);
            func_0038CF68(pw, pw, 0.0400000028f);
            k = 1.5f;
            t2 = D_L39_0025F740.x18;
            if (t2 != 0 && t2 != pvars->x30 && t2->xAA != 0x15A5) {
                k = 2.5f;
            }
            func_L39_00528BF0(pvars->x30, pw, pos, k, pvars->x5C);
            func_003C2880(moby);
            return;
        }
    }
    if (func_0038CAD0(pvars->x34) != 0) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L39_00529130 */
