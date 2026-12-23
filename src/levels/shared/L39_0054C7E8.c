#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L39_0054C7E8 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0054C7E8;
typedef struct { u8 p0[0x2524]; void *f2524; } P_0054C7E8;
typedef struct {
    u8 p0[0x18]; f32 f18;
    u8 p1C[0x30 - 0x1C]; V4_0054C7E8 f30;
    V4_0054C7E8 f40;
    u8 p50[0x58 - 0x50]; P_0054C7E8 *p58;
    u8 p5C[0x64 - 0x5C]; u8 b64;
    u8 p65[3]; u8 b68;
    u8 p69[3]; u8 b6C; u8 b6D;
} V_0054C7E8;
typedef struct {
    u8 p0[0x10]; V4_0054C7E8 pos;
    u8 p20[0x68 - 0x20]; V_0054C7E8 *vars;
} M_0054C7E8;
typedef struct { u8 b0, b1, b2; } Msg_0054C7E8;
typedef struct {
    u8 p0[4]; s32 f4;
    u8 p8[0x170 - 0x8]; s32 f170;
    u8 p174[0x7D4 - 0x174]; u8 b7D4;
} S_1A5CD0_0054C7E8;
extern S_1A5CD0_0054C7E8 D_001A5CD0;
extern s32 D_L39_002405B0;
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* For a rocket aimed at a local hero: when the rocket is about to reach him, with a clear line,
   sends status 2 to the other players so that the owner's copy homes hard. */
void func_L39_0054C7E8(M_0054C7E8 *rocket, V4_0054C7E8 *target_pos, V4_0054C7E8 *target_velocity, f32 range) {
    V_0054C7E8 *pvars = rocket->vars;
    V4_0054C7E8 tmp;
    V4_0054C7E8 predicted_rocket;
    V4_0054C7E8 predicted_target;
    Msg_0054C7E8 msg;
    f32 distance;
    s32 will_hit;

    if (pvars->b6D == 0 || pvars->b6C != 0) {
        return;
    }
    if (!(range <= pvars->f18 * 2.9f)) {
        return;
    }
    func_0038CE20(&tmp, &pvars->f30, pvars->f18 * 2.0f);
    vec_add_ba(&predicted_rocket, &rocket->pos, &tmp);
    func_0038CE20(&tmp, target_velocity, 2.0f);
    vec_add_ba(&predicted_target, target_pos, &tmp);
    vec_add_ab(&predicted_target, &predicted_target, &pvars->f40);
    if (!(func_0038CF00(&predicted_target, &predicted_rocket) <= pvars->f18)) {
        return;
    }
    if (func_003D3CB0(&predicted_rocket, &predicted_target, 0x12, pvars->p58->f2524, 0) != 0) {
        return;
    }
    distance = func_0038CF00(target_pos, &predicted_rocket);
    if (func_003D3CB0(&predicted_rocket, target_pos, 0x12, pvars->p58->f2524, 0) != 0) {
        return;
    }
    will_hit = 0;
    if (distance <= pvars->f18) {
        will_hit = 1;
    } else {
        func_0038CE20(&tmp, &pvars->f30, pvars->f18);
        vec_add_ab(&predicted_rocket, &rocket->pos, &tmp);
        if (func_0038CF00(target_pos, &predicted_rocket) <= pvars->f18) {
            will_hit = 1;
        }
    }
    if (will_hit) {
        msg.b0 = pvars->b64;
        msg.b2 = pvars->b68;
        msg.b1 = 2;
        if (D_001A5CD0.f170 == 0) {
            func_0014AD08(D_001A5CD0.b7D4 | 0xC0, D_001A5CD0.f4, -1, D_L39_002405B0, 3, &msg);
        }
    }
}
/* localdecomp:end func_L39_0054C7E8 */

/* localdecomp:start func_L39_0054CA00 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Q_0054CA00;

typedef struct { u8 pad0[0x10]; s32 f10; u8 pad14[0x46 - 0x14]; u8 f46; } K_0054CA00;
typedef struct {
    u8 pad0[0x10];
    Q_0054CA00 pos;
    u8 pad20[0x24 - 0x20];
    K_0054CA00 *f24;
    u8 pad28[0x34 - 0x28];
    u16 f34;
    u8 pad36[0x98 - 0x36];
    s32 f98;
} M_0054CA00;
typedef struct { u8 pad0[0x2544]; s32 f2544; s32 f2548; } W_0054CA00;
typedef struct {
    Q_0054CA00 vel;
    f32 f10;
    f32 f14;
    u8 pad18[0x20 - 0x18];
    Q_0054CA00 f20;
    Q_0054CA00 f30;
    u8 pad40[0x44 - 0x40];
    s32 f44;
    s32 f48;
    M_0054CA00 *f4C;
    W_0054CA00 *f50;
} V_0054CA00;
typedef struct {
    u8 pad0[0x10];
    Q_0054CA00 pos;
    u8 state;
    u8 pad21[0x68 - 0x21];
    V_0054CA00 *vars;
    u8 pad6C[0xF0 - 0x6C];
    f32 fF0;
    f32 fF4;
} O_0054CA00;
typedef struct { s32 a; s32 b; } F_0054CA00;
typedef struct {
    Q_0054CA00 start;
    Q_0054CA00 end;
    Q_0054CA00 vel;
    M_0054CA00 *hit;
    F_0054CA00 *filter;
    s32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    s32 f4C;
    u8 pad50[0x58 - 0x50];
    s32 f58;
    u8 pad5C[0x60 - 0x5C];
} C_0054CA00;
typedef struct { Q_0054CA00 v0; Q_0054CA00 v1; Q_0054CA00 v2; } D_0054CA00;

extern f32 D_L39_0024B080 __attribute__((section(".sdata")));
extern f32 D_L39_0024B084 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B080, 4");
__asm__(".extern D_L39_0024B084, 4");
extern f32 D_L39_0024B018;
extern D_0054CA00 D_L39_0025F760;
extern W_0054CA00 *D_L39_0024CE20[] __attribute__((section(".sdata")));

extern void func_L39_005BC330(void *a0, void *a1, s32 a2);
extern void func_L19_003B1A70(s32, void *, s32);
extern void func_L39_005FF198(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L39_005FF270(void *, s32);
extern u8 *func_00382348(void *);
extern s32 func_L39_0061D7B0(void *a0);
extern void func_L39_005FFDF8(s32 a0);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L39_005FFE78(void);
extern s32 func_L39_005F33E0(s32 index, s32 a1, u8 *a2);
extern s32 func_L39_0051E9A8(void *, void *, s32, void *, void *);
extern s32 func_L39_00577818(void);
extern u8 *func_L39_0066E338(s32);
extern void func_L01_004C8668(s32);
extern void func_003C2880(void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_004471A8(f32, void *);

/* Per-frame update of a thrown bomb: moves it under gravity, tests for collisions, and in state
   2 explodes it and removes it. It is also removed when it leaves the level bounds (2 to 1021). */
void func_L39_0054CA00(O_0054CA00 *bomb) {
    V_0054CA00 *pvars = bomb->vars;
    Q_0054CA00 old_pos[1];
    F_0054CA00 filter;
    u8 tmp[16] __attribute__((aligned(16)));
    C_0054CA00 sweep __attribute__((aligned(16)));
    Q_0054CA00 splash_from[1];
    Q_0054CA00 normal[1];
    Q_0054CA00 height_offset[1];
    vu0_q qa, qb;
    s32 restore;
    s32 r;
    M_0054CA00 *hit_moby;
    u8 *damage_record;
    u8 *guber;
    u8 *hit_hero;
    Q_0054CA00 *d;
    W_0054CA00 *w;
    s32 result;
    s32 id;
    Q_0054CA00 *opos;

    switch (bomb->state) {
    case 0:
        bomb->state = 1;
    case 1:
        old_pos[0] = bomb->pos;
        func_L39_005BC330(old_pos, tmp, 1);
        opos = &bomb->pos;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(pvars->vel));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(bomb->pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(bomb->pos) : "j"(qa));
        func_L19_003B1A70(pvars->f44, pvars, 0);
        restore = 0;
        func_L39_005FF198(pvars->f50, opos, &pvars->f30);
        func_0038CE20(&pvars->f30, &pvars->f30, -(D_L39_0024B018 * 0.00040000002f));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pvars->vel));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(pvars->f30));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pvars->vel) : "j"(qa));
        filter.a = 0;
        filter.b = 0x108A;
        sweep.start = old_pos[0];
        sweep.end = bomb->pos;
        sweep.vel = pvars->vel;
        sweep.hit = (M_0054CA00 *)bomb;
        sweep.filter = &filter;
        sweep.f38 = 2;
        sweep.f3C = 0.25f;
        sweep.f40 = D_L39_0024B080;
        sweep.f44 = D_L39_0024B084;
        sweep.f48 = 0;
        sweep.f4C = 0;
        sweep.f58 = 0;
        if (pvars->f4C->f98 != 0) {
            pvars->f4C->f98 = 0;
            restore = 1;
        }
        r = func_L39_005FF270(&sweep, pvars->f50->f2544);
        if (restore) {
            pvars->f4C->f98 = pvars->f4C->f24->f10;
        }
        if (sweep.hit != 0 && sweep.hit == pvars->f4C) {
            sweep.start = old_pos[0];
            sweep.end = bomb->pos;
            sweep.vel = pvars->vel;
            sweep.filter = &filter;
            sweep.f38 = 2;
            sweep.f3C = 0.25f;
            sweep.f40 = D_L39_0024B080;
            sweep.f44 = D_L39_0024B084;
            sweep.hit = 0;
            sweep.f48 = 0;
            sweep.f4C = 0;
            sweep.f58 = 0;
        } else if (r == 2) {
            bomb->state = r;
        }
        bomb->pos = sweep.end;
        pvars->vel = sweep.vel;
        pvars->f20 = sweep.start;
        if (sweep.hit == 0 || sweep.hit == pvars->f4C) {
            break;
        }
        if (sweep.hit->f24->f46 != 5 && sweep.hit->f24->f46 != 9 && !(sweep.hit->f34 & 0x4000)) {
            break;
        }
        damage_record = func_00382348(sweep.hit);
        guber = (u8 *)func_L39_0061D7B0(sweep.hit);
        hit_hero = 0;
        if (guber != 0 && (guber[3] & 0xF) == 0) {
            hit_hero = guber;
        }
        if (hit_hero != 0) {
            func_L39_005FF198(hit_hero, &sweep.hit->pos, normal);
            d = normal;
        } else {
            func_0038CF68(normal, &pvars->f30, -1.0f);
            d = normal;
        }
        splash_from[0] = bomb->pos;
        if (damage_record != 0) {
            func_0038CE20(height_offset, d, *(f32 *)(damage_record + 0x10));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(splash_from[0]));
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(height_offset[0]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(splash_from[0]) : "j"(qa));
        }
        func_0038CE20(d, d, -3.0f);
        bomb->state = 2;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(normal[0]));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(splash_from[0]));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(normal[0]) : "j"(qa));
        bomb->pos = D_L39_0025F760.v0;
        pvars->f20 = D_L39_0025F760.v2;
        func_0038CF68(&pvars->f20, &pvars->f20, 1.0f);
        id = pvars->f50->f2544;
        w = D_L39_0024CE20[id];
        hit_moby = sweep.hit;
        id = w != 0 ? w->f2548 : -1;
        func_L39_005FFDF8(id);
        result = func_003D3CB0(splash_from, d, 6, hit_moby, 0);
        func_L39_005FFE78();
        if (result != 0) {
            bomb->pos = D_L39_0025F760.v0;
            pvars->f20 = D_L39_0025F760.v2;
            func_0038CF68(&pvars->f20, &pvars->f20, 1.0f);
        }
        break;
    case 2:
        func_L39_005F33E0(0, 0, (u8 *)bomb);
        result = func_L39_0051E9A8(&bomb->pos, &pvars->f20, pvars->f48, pvars->f50, &pvars->f30);
        if (result != 0 && func_L39_00577818() != 0) {
            u8 *t = func_L39_0066E338(pvars->f48);
            if (t != 0) {
                *(s32 *)(t + 0x28) = result;
            }
        }
        func_L01_004C8668(pvars->f44);
        func_003C2880(bomb);
        return;
    }
    bomb->fF0 = func_0038DAB8(bomb->fF0, pvars->f10);
    bomb->fF4 = func_0038DAB8(bomb->fF4, pvars->f14);
    func_L01_004471A8(0.2f, bomb);
    if (bomb->pos.x < 2.0f || 1021.0f < bomb->pos.x ||
        bomb->pos.y < 2.0f || 1021.0f < bomb->pos.y ||
        bomb->pos.z < 2.0f || 1021.0f < bomb->pos.z) {
        func_L01_004C8668(pvars->f44);
        func_003C2880(bomb);
    }
}
/* localdecomp:end func_L39_0054CA00 */
