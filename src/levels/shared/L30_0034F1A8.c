#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[3];
    u8 b3;
    s32 w4;
    u8 pad8[2];
    s16 hA;
    s32 wC;
    vu0_v4 v10;
    vu0_v4 v20;
} P_0034FC30;
typedef struct {
    u8 *moby;
    s32 w4;
    u8 b8;
    u8 b9;
    u8 bA;
    u8 padB;
    f32 fC;
} Q_0034FC30;

/* localdecomp:start func_L30_0034F1A8 */
#include "vu0.h"
typedef int u128_34F1A8 __attribute__((mode(TI)));
typedef struct { f32 vel_x; u8 pad4[4]; f32 vel_z; u8 padC[4]; s32 bounces; f32 aim_angle; s32 fuse; f32 x1C; } V_34F1A8;
typedef struct { u8 pad[0x10]; u128_34F1A8 pos; u8 pad20[0x10]; u8 x30; u8 pad31[0x34 - 0x31]; u16 x34; u8 pad36[0x68 - 0x36]; V_34F1A8 *x68; u8 pad6C[0x98 - 0x6C]; s32 x98; } O_34F1A8;
__asm__(".extern D_L30_001DD5FC, 4");
__asm__(".extern D_L30_001DD608, 4");
__asm__(".extern D_L30_001DD614, 4");
__asm__(".extern D_L30_001DD618, 4");
extern f32 D_L30_001DD5FC;
extern s32 D_L30_001DD608;
extern f32 D_L30_001DD614;
extern f32 D_L30_001DD618;
extern u128_34F1A8 D_L30_001E9020_0034F1A8;
extern void *func_003C24B0_0034F1A8(s32, s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L30_0034DB30(O_34F1A8 *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_004AA7E8(void *, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Spawns a vid-comic bomb (class 0x1678) lobbed at the given angle. If a wall lies between it
   and the hero's side it starts at the hit point with one bounce already used and its x speed
   reversed. */
O_34F1A8 *func_L30_0034F1A8(u128_34F1A8 *pos, f32 angle) {
    O_34F1A8 *moby = func_003C24B0_0034F1A8(0x1678, 0x80);
    V_34F1A8 *pvars;

    if (moby == 0) {
        return 0;
    }
    moby->pos = *pos;
    moby->x30 = 255;
    pvars = moby->x68;
    qzero(pvars);
    pvars->vel_x = func_0038D098(angle) * D_L30_001DD614;
    pvars->vel_z = (func_0038D0B0(angle) + D_L30_001DD618) * D_L30_001DD614;
    pvars->bounces = 0;
    pvars->aim_angle = angle;
    pvars->fuse = D_L30_001DD608;
    pvars->x1C = angle;
    if (func_L30_0034DB30(moby) != 0) {
        moby->pos = D_L30_001E9020_0034F1A8;
        pvars->bounces++;
        func_003A52A0(0, 0, moby);
        pvars->vel_x *= -D_L30_001DD5FC;
    }
    moby->x98 = 0;
    moby->x34 = (moby->x34 | 0x41) & ~0x1000;
    func_L01_004AA7E8(moby, 1);
    func_L01_004450F0(moby, 0, -1);
    return moby;
}
/* localdecomp:end func_L30_0034F1A8 */

/* localdecomp:start func_L30_0034F2D8 */
__asm__(".extern D_L30_001DD5F8, 4");
__asm__(".extern D_L30_001DD720, 4");
__asm__(".extern D_L30_001DD724, 4");
__asm__(".extern D_L30_001DD728, 4");
extern f32 D_L30_001DD5F8;
extern f32 D_L30_001DD720;
extern f32 D_L30_001DD724;
extern f32 D_L30_001DD728;
extern void func_L02_003BA9F8(void *, void *, void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern s32 func_L01_004461B8(f32 *, f32 *, f32, f32, f32);
extern void func_0038CE20(void *, void *, f32);
static __inline__ f32 shalf_0034F2D8(void *a, void *b) {
    f32 h = func_0038CEA8(a) * 0.5f;
    if (func_0038CE68(a, b) < 0.0f) {
        return -h;
    }
    return h;
}
static __inline__ f32 slen_0034F2D8(void *a, void *b) {
    f32 l = func_0038CEA8(a);
    return func_0038CE68(a, b) < 0.0f ? -l : l;
}

static __inline__ s16 oclass_0034F2D8(u8 *b) {
    return *(s16 *)(b + 0xAA);
}

/* Steers the bomb toward a target: solves for the time it would take to get there, then adds the
   sideways acceleration needed along its aim direction, limited by a value that depends on the
   target's class. */
void func_L30_0034F2D8(u8 *bomb, u8 *target) {
    u8 *pvars = *(u8 **)(bomb + 0x68);
    vu0_v4 aim;
    vu0_v4 to_target;
    vu0_v4 gravity;
    vu0_v4 p30;
    vu0_v4 p40;
    vu0_v4 p50;
    vu0_v4 p60;
    vu0_v4 p70;
    vu0_v4 p80;
    f32 r[2];
    f32 max_accel = oclass_0034F2D8(target) == 0x1C83 ? D_L30_001DD720 : oclass_0034F2D8(target) == 0x1974 ? D_L30_001DD724 : D_L30_001DD728;
    f32 tmin = 0.0f;
    f32 c;
    f32 y;
    f32 z;
    f32 time;
    f32 x2;
    f32 y2;
    f32 z2;
    f32 accel;
    f32 lx;
    f32 ly;
    s32 n;

    aim.x = func_0038D098(*(f32 *)(pvars + 0x14));
    aim.z = func_0038D0B0(*(f32 *)(pvars + 0x14));
    aim.y = 0.0f;
    vec_sub_ab(&to_target, target + 0x10, bomb + 0x10);
    qzero(&gravity);
    gravity.z = -D_L30_001DD5F8;
    func_L02_003BA9F8(&to_target, &aim, &p30, &p40);
    func_L02_003BA9F8(pvars, &aim, &p50, &p60);
    func_L02_003BA9F8(&gravity, &aim, &p70, &p80);
    c = shalf_0034F2D8(&p80, &p40);
    y = slen_0034F2D8(&p60, &p40);
    z = func_0038CEA8(&p40);
    n = func_L01_004461B8(&r[0], &r[1], c, y, -z);
    if (n == 0) {
        return;
    }
    if (n == 1) {
        if (!(tmin < r[0])) {
            return;
        }
        time = r[0];
    }
    if (n == 2) {
        if (tmin < r[1]) {
            time = r[1];
        } else if (tmin < r[0]) {
            time = r[0];
        } else {
            return;
        }
    }
    lx = func_0038CEA8(&p30);
    x2 = func_0038CE68(&p30, &aim) < 0.0f ? -lx : lx;
    ly = func_0038CEA8(&p50);
    y2 = func_0038CE68(&p50, &aim) < 0.0f ? -ly : ly;
    z2 = func_0038CEA8(&p70);
    if (func_0038CE68(&p70, &aim) < 0.0f) {
        z2 = -z2;
    }
    accel = (x2 / (time * time) - y2 / time) * 2.0f - z2;
    if (max_accel < accel) {
        accel = max_accel;
    } else if (accel < -max_accel) {
        accel = -max_accel;
    }
    func_0038CE20(&aim, &aim, accel);
    vec_add_ab(pvars, pvars, &aim);
}
/* localdecomp:end func_L30_0034F2D8 */

/* localdecomp:start func_L30_0034F5D8 */
typedef struct { u8 pad0[0x10]; u8 pos[0x10]; u8 pad20[0x68 - 0x20]; void *x68; } M_34F5D8;
typedef struct { M_34F5D8 *x0; s32 x4; s16 x8; u16 xA; u8 padC[4]; f32 x10; f32 x14; u8 pad18[4]; f32 x1C; } Q_34F5D8;
typedef struct { u8 pad0[4]; u32 x4; u8 x8; u8 pad9; s16 xA; f32 xC; f32 x10; f32 x14; f32 x18; } P_34F5D8;
__asm__(".extern D_L30_001DD628, 4");
extern f32 D_L30_001DD628;
__asm__(".extern D_L30_001DD62C, 4");
extern f32 D_L30_001DD62C;
__asm__(".extern D_L30_001DD630, 4");
extern f32 D_L30_001DD630;
__asm__(".extern D_L30_001DD620_0034F5D8, 4");
extern s32 D_L30_001DD620_0034F5D8;
__asm__(".extern D_L30_001DD624, 4");
extern s32 D_L30_001DD624;
__asm__(".extern D_L30_001DD63C, 4");
extern s32 D_L30_001DD63C;
__asm__(".extern D_L30_001DD640, 4");
extern f32 D_L30_001DD640;
__asm__(".extern D_L30_001DD644, 4");
extern f32 D_L30_001DD644;
__asm__(".extern D_L30_001DD648, 4");
extern f32 D_L30_001DD648;
__asm__(".extern D_L30_001DD654, 4");
extern s32 D_L30_001DD654;
__asm__(".extern D_L30_001DD658, 4");
extern s32 D_L30_001DD658;
__asm__(".extern D_L30_001DD65C, 4");
extern f32 D_L30_001DD65C;
__asm__(".extern D_L30_001DD660, 4");
extern f32 D_L30_001DD660;
__asm__(".extern D_L30_001DF2C0, 16");
extern s32 D_L30_001DF2C0;
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern s32 func_00382498(s32, s32);
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern s32 func_L30_0034DBA0(s32, s32);

/* Update for the bomb's ember particles: thrown from the bomb with a random velocity, they fall
   under gravity, lose speed when they hit the world and then flicker out. */
void func_L30_0034F5D8(P_34F5D8 *particle, Q_34F5D8 *params) {
    M_34F5D8 *owner;
    f32 a;
    f32 r;
    f32 t;
    s32 system;
    void *pvars;

    if (params == 0) {
        return;
    }
    owner = params->x0;
    pvars = owner->x68;
    system = params->x4;
    if (owner == 0 || pvars == 0 || system == 0) {
        return;
    }
    if (params->xA & 1) {
        {
            f32 a0 = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
            f32 r0 = func_003824E0(0.0f, D_L30_001DD630);
            particle->x10 = func_0038D098(a0) * r0;
            particle->x18 = func_0038D0B0(a0) * r0;
            particle->x14 = 0.0f;
        }
        vec_add_ba(&particle->x10, &particle->x10, owner->pos);
        r = func_003824E0(D_L30_001DD660, D_L30_001DD65C);
        a = func_003824E0(0.0f, 6.2831855f);
        params->x10 = r * func_0038D098(a);
        r *= func_0038D0B0(a);
        params->x1C = 0.0f;
        params->x14 = r;
        particle->x4 = func_L30_0034DBA0(D_L30_001DD620_0034F5D8, D_L30_001DD624);
        particle->xC = func_003824E0(D_L30_001DD648, D_L30_001DD644);
    }
    func_L03_0034B440(1, 0, 0, particle->xA, params->x8, 1.0f);
    particle->x10 += params->x10;
    params->x14 += D_L30_001DD628;
    particle->x18 += params->x14;
    if (params->x1C <= 0.0f && (D_L30_001DF2C0 & D_L30_001DD63C) == (((s32)particle >> 8) & D_L30_001DD63C)) {
        if (func_L01_003FB640(&particle->x10, 0, (u8 *)owner, D_L30_001DD640) != 0) {
            params->x10 *= D_L30_001DD62C;
            params->x1C = 1.0f;
            params->x14 *= D_L30_001DD62C;
        }
    }
    if (0.0f < params->x1C) {
        r = (particle->x4 & 0xFF000000) >> 24;
        r *= (f32)particle->xA / (f32)(particle->xA + 1);
        t = r - cvtsw_asm(cvtws_asm(r));
        if (t < func_003824E0(0.0f, 1.0f)) {
            particle->x4 = (particle->x4 & 0xFFFFFF) + ((s32)r << 24);
        } else {
            particle->x4 = (particle->x4 & 0xFFFFFF) + (((s32)r + 1) << 24);
        }
    } else {
        particle->x4 = (particle->x4 & 0xFFFFFF) + (func_00382498(D_L30_001DD658, D_L30_001DD654) << 24);
    }
    if (params->x1C <= 0.0f) {
        particle->x8 = func_00382498(0, 0xFF);
    }
    if (params->x1C <= 0.0f) {
        particle->xC *= (f32)particle->xA / (f32)(particle->xA + 1);
    }
}
/* localdecomp:end func_L30_0034F5D8 */

/* localdecomp:start func_L30_0034F998 */
extern s32 D_L30_001DD608;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
typedef struct {
    u8 *moby;
    s32 w4;
    u8 b8;
    u8 b9;
    u16 hA;
} Q_0034F998; /* the object Q_0034FC30 describes, read here with bytes 0xA-0xB as one u16 */
typedef struct {
    u8 pad0[0x18];
    s32 x18;
    f32 f1C;
} V_0034F998;
__asm__(".extern D_L30_001DD664, 4");
__asm__(".extern D_L30_001DD668, 4");
__asm__(".extern D_L30_001DD66C, 4");
__asm__(".extern D_L30_001DD678, 4");
__asm__(".extern D_L30_001DD67C, 4");
__asm__(".extern D_L30_001DD688, 4");
extern s32 D_L30_001DD664;
extern s32 D_L30_001DD668;
extern s32 D_L30_001DD66C;
extern f32 D_L30_001DD678;
extern f32 D_L30_001DD67C;
extern f32 D_L30_001DD688;
extern u8 D_L30_001E12C0[] __attribute__((section(".sdata")));
__asm__(".extern D_L30_001DD608, 4");
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);

/* Update for the bomb's arc particles: each is a segment of a circle beside the bomb that sweeps
   round as it ages, colored by how much of the fuse has burned. */
void func_L30_0034F998(P_0034FC30 *particle, Q_0034F998 *params) {
    u8 *owner;
    u8 *system;
    V_0034F998 *pvars;
    vu0_v4 center;
    f32 progress;
    f32 head;
    f32 tail;
    f32 a2;
    f32 b2;
    f32 fuse_fraction;
    s32 flag;

    if (params == 0) {
        return;
    }
    owner = params->moby;
    pvars = *(V_0034F998 **)(owner + 0x68);
    system = D_L30_001E12C0;
    if (owner == 0 || pvars == 0 || system == 0) {
        return;
    }
    progress = 1.0f - particle->hA * 0.25f / params->b8;
    head = (D_L30_001DD678 + 1.0f) * progress;
    if (1.0f < head) {
        head = 1.0f;
    }
    tail = (D_L30_001DD678 + 1.0f) * progress - D_L30_001DD678;
    if (tail < 0.0f) {
        tail = 0.0f;
    }
    flag = params->hA & 1;
    center.x = func_0038D098(pvars->f1C) * D_L30_001DD67C;
    center.z = func_0038D0B0(pvars->f1C) * D_L30_001DD67C;
    center.y = 0.0f;
    if (flag) {
        vec_add_ab(&center, owner + 0x10, &center);
    } else {
        vec_sub_ab(&center, owner + 0x10, &center);
    }
    a2 = func_0038DAB8(func_0038DAB8(pvars->f1C, 3.1415927f), head * 6.2831855f);
    b2 = func_0038DAB8(func_0038DAB8(pvars->f1C, 3.1415927f), tail * 6.2831855f);
    particle->v10.x = func_0038D098(a2) * D_L30_001DD67C;
    particle->v10.z = func_0038D0B0(a2) * D_L30_001DD67C;
    particle->v10.y = 0.0f;
    vec_add_ba(&particle->v10, &particle->v10, &center);
    particle->v20.x = func_0038D098(b2) * D_L30_001DD67C;
    particle->v20.z = func_0038D0B0(b2) * D_L30_001DD67C;
    particle->v20.y = 0.0f;
    vec_add_ba(&particle->v20, &particle->v20, &center);
    particle->v20.w = 1.0f;
    particle->v10.w = D_L30_001DD688;
    fuse_fraction = 1.0f - (f32)pvars->x18 / (f32)D_L30_001DD608;
    if (0.5f < fuse_fraction) {
        particle->w4 = particle->wC = func_0038DBD8(D_L30_001DD668, D_L30_001DD664, (fuse_fraction - 0.5f) * 2.0f);
    } else {
        particle->w4 = particle->wC = func_0038DBD8(D_L30_001DD66C, D_L30_001DD668, fuse_fraction * 2.0f);
    }
}
/* localdecomp:end func_L30_0034F998 */

/* localdecomp:start func_L30_0034FC30 */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
__asm__(".extern D_L30_001DD68C, 4");
__asm__(".extern D_L30_001DD690, 4");
__asm__(".extern D_L30_001DD69C, 4");
__asm__(".extern D_L30_001DD6A0, 4");
__asm__(".extern D_L30_001DD6AC, 4");
__asm__(".extern D_L30_001DD6B0, 4");
__asm__(".extern D_L30_001DD6B4, 4");
__asm__(".extern D_L30_001DD6B8, 1");
extern s32 D_L30_001DD68C;
extern s32 D_L30_001DD690;
extern f32 D_L30_001DD69C;
extern f32 D_L30_001DD6A0;
extern f32 D_L30_001DD6AC;
extern f32 D_L30_001DD6B0;
extern f32 D_L30_001DD6B4;
extern u8 D_L30_001DD6B8;
extern u8 D_L30_001E12E0[] __attribute__((section(".sdata")));
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
extern s32 func_L30_0034DBA0(s32, s32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);

/* Update for the bomb's glow spoke particles: a segment through the bomb at a random angle that
   grows with age and fades out. */
void func_L30_0034FC30(P_0034FC30 *particle, Q_0034FC30 *params) {
    u8 *owner;
    u8 *system;
    void *pvars;
    f32 fade;
    f32 radius;
    s32 alpha;

    if (params == 0) {
        return;
    }
    owner = params->moby;
    pvars = *(void **)(owner + 0x68);
    system = D_L30_001E12E0;
    if (owner == 0 || pvars == 0 || system == 0) {
        return;
    }
    if (params->b9 & 1) {
        params->fC = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
        particle->w4 = func_L30_0034DBA0(D_L30_001DD68C, D_L30_001DD690);
        particle->wC = func_L30_0034DBA0(D_L30_001DD68C, D_L30_001DD690);
        particle->b3 = D_L30_001DD6B8;
    }
    fade = func_L03_0034B148(particle->hA, params->b8 << 2, D_L30_001DD6B4);
    radius = func_003C4088(D_L30_001DD6A0, D_L30_001DD69C, params->bA * 0.00390625f);
    particle->v10.x = func_0038D098(params->fC) * (radius * fade);
    particle->v10.z = func_0038D0B0(params->fC) * (radius * fade);
    particle->v10.y = 0.0f;
    vec_add_ba(&particle->v10, &particle->v10, owner + 0x10);
    particle->v20.x = func_0038D098(params->fC) * (-radius * fade);
    particle->v20.z = func_0038D0B0(params->fC) * (-radius * fade);
    particle->v20.y = 0.0f;
    vec_add_ba(&particle->v20, &particle->v20, owner + 0x10);
    particle->v10.w = D_L30_001DD6AC;
    particle->v20.w = 1.0f;
    alpha = (s32)((1.0f - func_L03_0034B148(particle->hA, params->b8 << 2, D_L30_001DD6B0)) * 128.0f) << 24;
    particle->w4 = (particle->w4 & 0xFFFFFF) + alpha;
    particle->wC = (particle->wC & 0xFFFFFF) + alpha;
}
/* localdecomp:end func_L30_0034FC30 */

/* localdecomp:start func_L30_0034FE30 */
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038DB48(f32);
__asm__(".extern D_L30_001DD6BC, 4");
__asm__(".extern D_L30_001DD6C0, 4");
__asm__(".extern D_L30_001DD6C4, 4");
__asm__(".extern D_L30_001DD6C8, 4");
__asm__(".extern D_L30_001DD6D4, 4");
__asm__(".extern D_L30_001DD6D8, 4");
__asm__(".extern D_L30_001DD6E4, 4");
extern s32 D_L30_001DD6BC;
extern s32 D_L30_001DD6C0;
extern f32 D_L30_001DD6C4;
extern f32 D_L30_001DD6C8;
extern f32 D_L30_001DD6D4;
extern f32 D_L30_001DD6D8;
extern f32 D_L30_001DD6E4;
extern u8 D_L30_001E1300[] __attribute__((section(".sdata")));
extern s32 func_0038DBD8(s32, s32, f32);

/* Update for the bomb's outward streak particles: a segment on a ray from the bomb whose head
   and tail move out with age, colored by how far each has travelled. */
void func_L30_0034FE30(P_0034FC30 *particle, Q_0034FC30 *params) {
    u8 *owner;
    u8 *system;
    void *pvars;
    f32 progress;
    f32 head;
    f32 tail;
    f32 start_radius;

    if (params == 0) {
        return;
    }
    owner = params->moby;
    pvars = *(void **)(owner + 0x68);
    system = D_L30_001E1300;
    if (owner == 0 || pvars == 0 || system == 0) {
        return;
    }
    if (params->b9 & 1) {
        params->fC = func_0038DB48(func_003824E0(0.0f, 6.2831855f));
    }
    progress = 1.0f - particle->hA * 0.25f / params->b8;
    head = (D_L30_001DD6D4 + 1.0f) * progress;
    if (1.0f < head) {
        head = 1.0f;
    }
    tail = (D_L30_001DD6D4 + 1.0f) * progress - D_L30_001DD6D4;
    if (tail < 0.0f) {
        tail = 0.0f;
    }
    start_radius = D_L30_001DD6C8 * params->bA * 0.00390625f;
    particle->v10.x = func_0038D098(params->fC) * (D_L30_001DD6D8 * head + start_radius);
    particle->v10.z = func_0038D0B0(params->fC) * (D_L30_001DD6D8 * head + start_radius);
    particle->v10.y = 0.0f;
    vec_add_ba(&particle->v10, &particle->v10, owner + 0x10);
    particle->v20.x = func_0038D098(params->fC) * (D_L30_001DD6D8 * tail + start_radius);
    particle->v20.z = func_0038D0B0(params->fC) * (D_L30_001DD6D8 * tail + start_radius);
    particle->v20.y = 0.0f;
    vec_add_ba(&particle->v20, &particle->v20, owner + 0x10);
    particle->v10.w = D_L30_001DD6E4;
    particle->v20.w = D_L30_001DD6C4;
    particle->w4 = func_0038DBD8(D_L30_001DD6C0, D_L30_001DD6BC, head);
    particle->wC = func_0038DBD8(D_L30_001DD6C0, D_L30_001DD6BC, tail);
}
/* localdecomp:end func_L30_0034FE30 */
