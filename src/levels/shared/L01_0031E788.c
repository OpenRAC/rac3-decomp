#include "common.h"

typedef struct {
    u8 pad[104];
    s32 f68;
} Moby_0031BEF0;
typedef struct {
    u8 pad0[0x24];
    u8 *x24;
    u8 pad28[0xC];
    u16 h34;
} T_31DB28;
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    s16 h1A;
    u8 pad1C[0x14];
} H_31DB28;
typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} G_31DB28;
typedef struct {
    u8 pad0[0x18];
    T_31DB28 *x18;
} D_31DB28;
typedef struct { u8 b[320]; } E320_321CB8;
typedef struct { u8 b[160]; } E160_321CB8;
typedef struct { u8 x0; u8 x1; u8 pad[238]; } E240_321CB8;
typedef struct { u8 pad[80]; s32 idx; } Sub_00322E00;
typedef struct { u8 pad[104]; Sub_00322E00 *sub; } Moby_00322E00;

/* declarations from L01_0031C1D0.c, which this file followed until the cut at 0x0031E3B8 */
extern s32 func_0038CAD0(s32);
extern void func_003C2880(Moby_0031BEF0 *);
#include "vu0.h"
extern vu0_v4 D_L01_001E29C0;
#define CHK(m) ((m) != 0 && *(u8 **)((m) + 36) != 0 && (*(u8 **)((m) + 36))[70] == 18)
#include "vu0.h"
extern void func_003C2880(Moby_0031BEF0 *);
typedef struct {
 u8 pad0[0xBD8]; u8 *lockTarget;
 u8 padBDC[0x1210-0xBDC]; s32 fireButton;
 u8 pad1214[0x1220-0x1214]; s32 handTicks;
 u8 pad1224[0x1430-0x1224]; u8 *target;
 u8 pad1434[0x16B0-0x1434]; s32 f16B0;
 u8 pad16B4[0x16D4-0x16B4]; s32 f16D4; s32 f16D8;
 u8 pad16DC[0x25C0-0x16DC]; u8 *moby; s32 state;
 u8 pad25C8[0x25E9-0x25C8]; u8 firing;
 u8 pad25EA[3]; u8 noFiring;
 u8 pad25EE[0x28BC-0x25EE]; s32 aimingWait;
} Game_0031CCE8;
extern Game_0031CCE8 D_001A4BE0;
extern u8 D_001425C0[],D_00142A60[];
extern G_31DB28 D_L01_002C5600[];
#include "vu0.h"
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
#include "vu0.h"
extern u8 D_001425C0[];
extern G_31DB28 D_L01_002C5600[];
extern void func_L01_003303B8(float, u8 *,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32, s32, s32, s32, s32, s32, s32,
                              s32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                              float, float, float);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(float *, float *, float *);
extern float func_00382538(void);
extern float func_003824E0(float, float);
extern void func_00382760(float *, float, float, float);
extern u8 *func_L01_0031E788(u8 *, float *, s32, s32, s32);
extern D_31DB28 D_L01_001EAA00[];
extern G_31DB28 D_L01_002C5600[];
extern s32 func_003D3CB0(void *, void *, s32, u8 *, s32);
extern void func_0038CF68(void *, void *, f32);
extern G_31DB28 D_L01_002C5600[];

/* localdecomp:start func_L01_0031E788 */
typedef int s128_0031E788 __attribute__((mode(TI)));
typedef struct {
    f32 velocity[4];
    f32 spin[4];      /* 0x10 */
    s16 life;         /* 0x20: frames */
    s16 arm;          /* 0x22: frames until armed */
    s32 heavy;        /* 0x24 */
    s32 x28;
    s32 annihilator;  /* 0x2C: one of the Annihilator's mines */
} Bomblet_0031E788;

__asm__(".extern D_L01_001DC8A4, 4");
__asm__(".extern D_L01_001DC8A8, 4");
__asm__(".extern D_L01_001DC8B4, 4");
__asm__(".extern D_L01_001DC8B8, 4");
__asm__(".extern D_L01_001DC8C4, 4");
extern s32 D_L01_001DC8A4;
extern s32 D_L01_001DC8A8;
extern f32 D_L01_001DC8B4;
extern f32 D_L01_001DC8B8;
extern s32 D_L01_001DC8C4;
extern u8 *func_003C24B0(s32, s32);
extern s32 func_00382498(s32, s32);
extern f32 func_00382538(void);
extern void func_0038D308(u8 *matrix, u8 *rotation);
extern f32 func_003824E0(f32, f32);
extern void func_003C4840(f32 *out, u8 *axis, f32 angle);
extern s32 func_L01_004C85C8(u8 *moby, s32 a1, f32 x, f32 y, f32 z);
extern void func_L01_00445F40(u8 *moby, s32 class_id);
extern void func_003C7C38(u8 *moby);

/* bouncer_bomblet_spawn: (position, velocity, index, heavy, annihilator): one of the
   Bouncer's bomblets (class 0xECE), or of the Annihilator's V2-V4 mines (model class 0x1897
   at 0.275 of its scale, 0.55 heavy): a life of 240-360 frames and armed after 70 plus its
   index (both x 5/6 for PAL's 50 Hz, rounded), at a random roll, spinning 3.6-7.2 degrees
   a frame. */
u8 *func_L01_0031E788(u8 *pos, f32 *velocity, s32 index, s32 heavy, s32 annihilator)
{
    u8 *bomblet = func_003C24B0(0xECE, 0x80);
    Bomblet_0031E788 *vars;
    f32 spin;

    if (bomblet != 0) {
        s32 opaque = 0xFF;

        bomblet[0x20] = 0;
        *(u16 *)(bomblet + 0x32) = opaque;
        bomblet[0x30] = opaque;
        vars = *(Bomblet_0031E788 **)(bomblet + 0x68);
        *(s128_0031E788 *)(bomblet + 0x10) = *(s128_0031E788 *)pos;
        *(s128_0031E788 *)vars->velocity = *(s128_0031E788 *)velocity;
        vars->life = (func_00382498(D_L01_001DC8A4, D_L01_001DC8A8) * 5 + 2) / 6;
        *(u16 *)(bomblet + 0x34) |= 0x100; /* its matrix (+0xC0) drawn as set */
        *(f32 *)(bomblet + 0xF0) = func_00382538();
        *(f32 *)(bomblet + 0xF4) = func_00382538();
        *(f32 *)(bomblet + 0xF8) = func_00382538();
        vars->annihilator = annihilator;
        func_0038D308(bomblet + 0xC0, bomblet + 0xF0);
        spin = func_003824E0(0.06283186f, 0.12566371f);
        func_003C4840(vars->spin, bomblet + 0xD0, spin);
        vars->heavy = heavy;
        vars->arm = index + (D_L01_001DC8C4 * 5 + 2) / 6;
        /* the moby's scale (+0x2C): x 1.5 heavy, else x 0.75 */
        if (heavy != 0) {
            *(f32 *)(bomblet + 0x2C) = *(f32 *)(bomblet + 0x2C) * D_L01_001DC8B8;
        } else {
            *(f32 *)(bomblet + 0x2C) = *(f32 *)(bomblet + 0x2C) * D_L01_001DC8B4;
        }
        vars->x28 = func_L01_004C85C8(bomblet, 0, 1.0f, 1.0f, 1.0f);
        if (annihilator != 0) {
            /* the mine's model, scaled from its class's scale (class + 0x24) */
            func_L01_00445F40(bomblet, 0x1897);
            if (heavy != 0) {
                *(f32 *)(bomblet + 0x2C) = *(f32 *)(*(u8 **)(bomblet + 0x24) + 0x24) * 0.55f;
            } else {
                *(f32 *)(bomblet + 0x2C) = *(f32 *)(*(u8 **)(bomblet + 0x24) + 0x24) * 0.275f;
            }
        }
        func_003C7C38(bomblet);
    }
    return bomblet;
}
/* localdecomp:end func_L01_0031E788 */

/* localdecomp:start func_L01_0031E968 */
#include "vu0.h"
extern s32 D_L01_001D673C[] __attribute__((section(".sdata")));
extern s32 D_L01_001D6740[] __attribute__((section(".sdata")));
extern s32 D_L01_001DAFEC;
extern T_31DB28 *D_001A71A0[];
extern void func_L01_00446978(T_31DB28 *, H_31DB28 *);
typedef int Q_0031E968 __attribute__((mode(TI)));
typedef struct { s32 w[3]; } Opt_0031E968;
typedef struct {
    Q_0031E968 start, end, velocity;
    u8 *hit;
    Opt_0031E968 *options;
    s32 mode;
    f32 radius, factor0, factor1;
    s32 flags, unknown;
    s32 out90, out94;
    s32 field98;
    s32 pad9C;
} Move_0031E968;
typedef struct {
    union {
        f32 lane[4];
        Q_0031E968 q;
    } dir __attribute__((aligned(16)));
    u8 *owner;
    u32 kind;
    u8 type, flag;
    u16 klass;
    f32 power;
    s32 enabled;
} Dmg_0031E968;
extern Opt_0031E968 D_L01_001DC8C8[];
typedef struct {
    Q_0031E968 velocity;
    f32 spin[4];
    s16 timer;
    s16 delay;
    s32 big;
    s32 effect;
    s32 alt;
} Vars_0031E968;
extern u8 *D_L01_001EEA80[];
extern f32 D_L01_001DC8A0, D_L01_001DC8AC, D_L01_001DC8B0, D_L01_001DC8BC, D_L01_001DC8C0;
__asm__(".extern D_L01_001DC8A0, 4");
__asm__(".extern D_L01_001DC8AC, 4");
__asm__(".extern D_L01_001DC8B0, 4");
__asm__(".extern D_L01_001DC8BC, 4");
__asm__(".extern D_L01_001DC8C0, 4");
extern u8 *func_L01_003303B8_0031E968(float, u8 *,
                                      s32, s32, s32, s32, s32, s32, s32,
                                      s32, s32, s32, s32, s32, s32, s32,
                                      s32,
                                      s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                      float, float, float);
void func_L01_0031E968(u8 *obj) {
    extern void func_003C5180(u8 *, f32 *, s32);
    extern s32 func_L01_004CB2D8(void);
    extern void func_L01_004CAB30(u8 *, u8 *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004C7D40(u8 *, void *, f32);
    extern s32 func_L01_004C7E70(Move_0031E968 *, s32);
    extern s32 func_L01_004CB018(s32);
    extern void func_0038D850(void *, void *, void *);
    extern s32 func_003D4D00(void *, s32, void *, void *, f32);
    extern s32 func_003C4B50(void *);
    extern f32 *func_00382348(void *);
    extern f32 func_0038CF00(void *, void *);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038CEA8(void *);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(float *, float *, float *);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern void func_003C4840(f32 *, u8 *, f32);
    extern s32 func_003A52A0(s32, s32, u8 *);
    extern s32 func_0038CB00(void *);
    extern void func_L01_0031B090(void *, s32, s32);
    extern void func_L01_004C8668(s32);
    extern void func_003C2880(Moby_0031BEF0 *);
    extern void func_L01_004471A8(u8 *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 old[4] __attribute__((aligned(16)));
    Vars_0031E968 *vars = *(Vars_0031E968 **)(obj + 0x68);
    f32 scale;

    func_003C5180(obj + 0x10, normal, 1);
    if (func_L01_004CB2D8()) {
        func_L01_004CAB30(obj + 0x10, obj + 0x10);
    }
    switch (obj[0x20]) {
    case 0: {
        Opt_0031E968 opt;
        Move_0031E968 move;
        s32 res, r, hit, n, i;
        f32 radius;
        f32 range;
        f32 factor;
        *(Q_0031E968 *)old = *(Q_0031E968 *)(obj + 0x10);
        vec_add_ab(obj + 0x10, obj + 0x10, &vars->velocity);
        func_L01_004C8688(vars->effect, &vars->velocity, 0);
        func_L01_004C7D40(obj + 0x10, &vars->velocity, 0.0058400002f);
        opt = D_L01_001DC8C8[0];
        factor = 1.5f;
        radius = D_L01_001DC8AC;
        if (vars->big != 0) {
            radius = D_L01_001DC8BC;
        }
        move.start = *(Q_0031E968 *)old;
        move.end = *(Q_0031E968 *)(obj + 0x10);
        move.velocity = vars->velocity;
        move.hit = obj;
        move.options = &opt;
        move.mode = 3;
        move.radius = radius;
        move.factor0 = (D_L01_001DC8A0 - 1.0f) * 1.2f + 1.0f;
        move.factor1 = factor;
        move.flags = 0;
        move.unknown = 0;
        move.field98 = 0;
        res = func_L01_004C7E70(&move, -1);
        r = func_L01_004CB018(move.out94);
        *(Q_0031E968 *)(obj + 0x10) = move.end;
        vars->velocity = move.velocity;
        func_0038D850(obj + 0xC0, obj + 0xC0, vars->spin);
        func_0038D850(obj + 0xD0, obj + 0xD0, vars->spin);
        func_0038D850(obj + 0xE0, obj + 0xE0, vars->spin);
        if (res > 0) {
            s32 count, k, idx;
            f32 ang;
            {
                f32 v[4] __attribute__((aligned(16)));
                f32 q[4] __attribute__((aligned(16)));
                f32 a[4] __attribute__((aligned(16)));
                f32 b[4] __attribute__((aligned(16)));
                f32 c[4] __attribute__((aligned(16)));
                f32 e[4] __attribute__((aligned(16)));
                count = func_003D4D00(obj + 0x10, 1, D_001A71A0[0], 0, 7.0f);
                idx = -1;
                if (count != 0) {
                    f32 best = 10000.0f;
                    for (k = 0; k < count; k++) {
                        u8 *o = D_L01_001EEA80[k];
                        f32 *hp;
                        f32 d;
                        if (o[0x31] == 0) continue;
                        if (func_003C4B50(o) != 0) continue;
                        hp = func_00382348(o);
                        if (hp == 0) continue;
                        if (*hp <= 0.0f) continue;
                        if (o == 0) continue;
                        if (*(u8 **)(o + 0x24) == 0) continue;
                        if ((*(u8 **)(o + 0x24))[0x46] != 5) continue;
                        d = func_0038CF00(o + 0x10, obj + 0x10);
                        if (d < best) {
                            best = d;
                            idx = k;
                        }
                    }
                    if (idx >= 0) {
                        u8 *o = D_L01_001EEA80[idx];
                        f32 *hp = func_00382348(o);
                        f32 speed;
                        *(Q_0031E968 *)v = *(Q_0031E968 *)(o + 0x10);
                        if (D_L01_001D673C[0] != 0) {
                            func_0038CE20(q, o + 0xE0, hp[4]);
                            vec_add_ab(v, v, q);
                        } else {
                            v[2] += hp[4];
                        }
                        func_0038CE20(q, normal, func_0038CE68(normal, &vars->velocity));
                        vec_sub_ab(a, &vars->velocity, q);
                        speed = func_0038CEA8(a);
                        if (speed != 0.0f) {
                            f32 dot;
                            vec_sub_ab(b, v, obj + 0x10);
                            dot = func_0038CE68(b, normal);
                            func_0038CE20(c, normal, dot);
                            vec_sub_ab(e, b, c);
                            if (speed < 0.080000006f) speed = 0.080000006f;
                            func_0038CF68(e, e, speed);
                            vec_add_ab(&vars->velocity, e, q);
                        }
                    }
                }
                *(Q_0031E968 *)v = vars->velocity;
                v[2] = 0.0f;
                func_0038CE90(v, v, normal);
                func_0038CF68(v, v, 1.0f);
                ang = func_L01_00443A18(0.0f, 0.5235988f);
                if (fabs_asm(ang) < 0.00001f) {
                    func_003C4840(q, (u8 *)normal, ang);
                    func_0038D850(v, v, q);
                }
                func_003C4840(vars->spin, (u8 *)v, func_003824E0(0.06283185631036758f, 0.12566371262073517f));
                func_003A52A0(0, 0, obj);
            }
        }
        {
            Dmg_0031E968 dmg;
            dmg.owner = obj;
            dmg.kind = 0x01030000;
            dmg.power = (D_L01_002C5600 + D_001425C0[0x13])->f6C;
            if (vars->alt != 0) {
                dmg.power = (D_L01_002C5600 + D_001425C0[0x3F])->f6C * 0.1f;
            }
            hit = 0;
            dmg.enabled = 1;
            dmg.dir.q = vars->velocity;
            range = 2.0f;
            func_0038CF68(dmg.dir.lane, dmg.dir.lane, 1.0f);
            dmg.type = 3;
            dmg.dir.lane[3] = 5627.9248046875f;
            dmg.flag = 1;
            dmg.klass = *(u16 *)(obj + 0xAA);
            if (vars->big != 0) {
                range = 7.0f;
            }
            if (func_0038CB00(&vars->timer) || (res > 0 && (r == 1 || r == 2))) {
                hit = 1;
            } else if (vars->delay == 0) {
                n = func_003D4D00(obj + 0x10, 1, D_001A71A0[0], 0, range);
                for (i = 0; i < n; i++) {
                    u8 *o = D_L01_001EEA80[i];
                    f32 *hp = func_00382348(o);
                    s32 immune = func_003C4B50(o);
                    if (immune == 0) {
                        if (hp == 0) continue;
                        if (!(0.0f < *hp)) continue;
                        if (*(s16 *)((u8 *)hp + 6) != 0) continue;
                    }
                    if (vars->alt == 0 && o != 0) {
                        s32 k = *(s16 *)(o + 0xAA);
                        if (k == 0x19DF || k == 0x19F1 || k == 0x1BC5 || k == 0x1A18 || k == 0x1A1C ||
                            k == 0x1A1F || k == 0x1A13 || k == 0x1666 || k == 0x1AFD || k == 0x1A0A ||
                            k == 0x16CB || k == 0x1BD9) {
                            dmg.power *= 0.5f;
                        }
                    }
                    func_L01_00446978((T_31DB28 *)o, (H_31DB28 *)&dmg);
                    hit = 1;
                    if (immune == 0) {
                        if (vars->big != 0) {
                            func_L01_0031B090(o, 0xA6, *(s32 *)(obj + 0xB8));
                        } else {
                            func_L01_0031B090(o, 0x13, *(s32 *)(obj + 0xB8));
                        }
                    }
                    break;
                }
            } else {
                if (--vars->delay < 0) {
                    vars->delay = 0;
                }
            }
        }
        if (hit) {
            func_003A52A0(1, 0, obj);
            scale = 0.6f;
            if (vars->big != 0) scale = 1.2f;
            if (vars->alt != 0 && vars->big != 0) scale = 1.0f;
            func_L01_003303B8_0031E968(scale, obj + 0x10, 0, 6, 5, 6, 8, 10, 0,
                0, 0, 0, 0, 0, 0, 0,
                D_L01_001DAFEC,
                0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0,
                0.0f, 0.0f, 0.0f);
            func_L01_004C8668(vars->effect);
            func_003C2880((Moby_0031BEF0 *)obj);
            return;
        }
        break;
    }
    case 2:
        func_L01_004C8668(vars->effect);
        func_003C2880((Moby_0031BEF0 *)obj);
        return;
    }
    scale = D_L01_001DC8B0;
    if (vars->big != 0) {
        scale = D_L01_001DC8C0;
    }
    if (D_L01_001D673C[0] == 0 && D_L01_001D6740[0] == 0) {
        func_L01_004471A8(obj, scale);
    }
}
/* localdecomp:end func_L01_0031E968 */

/* localdecomp:start func_L01_0031F258 */
void func_L01_0031F258(u8 *a) {
    a[32] = 2;
}
/* localdecomp:end func_L01_0031F258 */

/* localdecomp:start func_L01_0031F268 */
void func_L01_0031F268(Moby_0031BEF0 *m) {
    extern void func_L01_0044C638(Moby_0031BEF0 *, s32, void *, void *, void *, void *);
    extern s32 func_0038CB00(void *);
    extern void func_L01_00404A10_0031F268(void *, Moby_0031BEF0 *);
    extern void func_L01_0031F2E8(void);
    extern void func_003C2880(Moby_0031BEF0 *);
    u8 *s = (u8 *)m->f68;
    if (*(s32 *)(s + 0x3C)) {
        func_L01_0044C638(m, *(s32 *)(s + 0x3C), (u8 *)m + 0x10, (u8 *)m + 0xF0, (u8 *)m + 0x10, (u8 *)m + 0xF0);
    }
    if (!func_0038CB00(s)) {
        func_0038CB00(s + 4);
        func_L01_00404A10_0031F268(func_L01_0031F2E8, m);
    } else {
        func_003C2880(m);
    }
}
/* localdecomp:end func_L01_0031F268 */

/* localdecomp:start func_L01_0031F2E8 */
#include "vu0.h"
typedef struct { s16 age, life, active; s16 pad6; f32 start, end, fade; s32 pad14; s32 glow, background; u8 pad20[0x18]; s32 beam; } State_0031F2E8;
typedef struct { u8 pad[0x150]; s16 width, height; } Screen_0031F2E8;
typedef struct { f32 position[4][4]; u32 color[4]; f32 uv[8]; u8 pad[0x20]; } __attribute__((aligned(16))) Packet_0031F2E8;
extern Screen_0031F2E8 D_001CFEC0;
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D52F0;
typedef struct { vu0_v4 position; u8 pad[0x450]; } Camera_0031F2E8;
extern Camera_0031F2E8 D_L01_001E2A40[];
void func_L01_0031F2E8(u8 *object) {
    extern void func_003A9440(s32, s32);
    extern void func_0038AF30(s32, s32, s32, s32, unsigned long);
    extern void func_L01_0031F688(u8 *, s32, f32, f32, f32, f32, f32, s32);
    extern void func_003C5180(u8 *, f32 *, s32);
    extern s32 func_003D93B0_0031F2E8(void *, s32, s32, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90_0031F2E8(f32 *, f32 *, f32 *);
    extern void func_003D2DA0_0031F2E8(void *, s32, s32);
    Packet_0031F2E8 packet;
    f32 normal[4], direction[4], scaled[4], center[4], side[4], up[4], corner[4];
    State_0031F2E8 *s = *(State_0031F2E8 **)(object + 0x68);
    f32 alpha;
    u32 color;
    if (s->life - s->age < 2 && s->active != 0 && s->background != 0) {
        func_003A9440(0x42, 0x48);
        func_0038AF30(0, D_001CFEC0.height, 0, D_001CFEC0.width, (s32)0x80808080);
    }
    if (s->glow != 0) {
        if (s->life - s->age < 10) {
            f32 blend = (s->life - s->age) / 10.0f;
            func_L01_0031F688(object + 0x10, 0x3B, s->start + (s->end - s->start) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        } else if ((u16)(s->age - 46) < 4) {
            f32 blend = (s->age - 45) / 10.0f;
            func_L01_0031F688(object + 0x10, 0x3B, s->start + (s->end - s->start) * blend, 0.5f, 0.0f, 0.0f, 0.0f, 0);
        }
    }
    if (s->active != 0 && D_001D545C_sda != 13 && D_001D545C_sda != 16 && s->beam != 0) {
        func_003C5180(object + 0x10, normal, 1);
        alpha = s->active * s->fade;
        func_003D93B0_0031F2E8(&packet, 11, 4, 128);
        alpha *= 255.0f;
        color = ((s32)alpha << 24) | 0xFFFFFF;
        packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = color;
        packet.uv[0] = 0.0f;
        packet.uv[1] = 0.0f;
        packet.uv[2] = 0.0f;
        packet.uv[3] = 1.0f;
        packet.uv[4] = 1.0f;
        packet.uv[5] = 0.0f;
        packet.uv[6] = 1.0f;
        packet.uv[7] = 1.0f;
        vec_sub_ba(direction, object + 0x10, &D_L01_001E2A40[D_001D52F0]);
        func_0038CF68(scaled, direction, 0.1f);
        vec_add_ba(center, &D_L01_001E2A40[D_001D52F0], scaled);
        func_0038CE90_0031F2E8(side, direction, normal);
        func_0038CF68(side, side, 0.075f);
        func_0038CE90_0031F2E8(up, side, direction);
        func_0038CF68(up, up, 0.075f);
        vec_add_ab(corner, center, up);
        vec_add_ab(packet.position[0], corner, side);
        vec_sub_ab(packet.position[1], corner, side);
        vec_sub_ab(corner, center, up);
        vec_add_ab(packet.position[2], corner, side);
        vec_sub_ab(packet.position[3], corner, side);
        func_003D2DA0_0031F2E8(&packet, 0, 0);
    }
}
/* localdecomp:end func_L01_0031F2E8 */

/* localdecomp:start func_L01_0031F688 */
#include "vu0.h"
typedef struct { f32 u, v; } UV_31F688;
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    UV_31F688 uv[4];
    long x70, x78, x80, x88;
} Q_31F688;
typedef struct { vu0_v4 pos; u8 p10[0x1C0]; vu0_v4 up; u8 p1E0[0x460 - 0x1E0]; } Cam_31F688;

extern s32 D_001D52F0;
extern Cam_31F688 D_L01_001E2A40_0031F688[];
extern vu0_v4 D_L01_001D7C50[4];
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0_0031F688(void *, s32, s32);
extern void func_00389478(void *, f32 *, f32 *);
extern s32 func_00382468(s32);
extern f32 func_003824E0(f32, f32);
extern void func_003A9440(s32, unsigned long);

void func_L01_0031F688(void *pos, s32 tex, f32 size, f32 lift, f32 roll, f32 unused, f32 jitter, s32 shrink) {
    Q_31F688 q;
    vu0_v4 d;
    vu0_v4 e;
    vu0_v4 f;
    vu0_v4 p;
    vu0_v4 z;
    vu0_v4 c;
    vu0_v4 t;
    vu0_v4 w;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    Cam_31F688 *cam;

    func_003D93B0(&q, tex, 1, 0x80);
    q.x88 = 0x800000004A;
    q.col[3] = 0x80808080;
    q.col[2] = 0x80808080;
    q.col[1] = 0x80808080;
    q.col[0] = 0x80808080;
    q.uv[0].u = 0.0f;
    q.uv[0].v = 0.0f;
    q.uv[1].u = 0.0f;
    q.uv[1].v = 1.0f;
    q.uv[2].u = 1.0f;
    q.uv[2].v = 0.0f;
    q.uv[3].u = 1.0f;
    q.uv[3].v = 1.0f;
    p = *(vu0_v4 *)pos;
    vec_sub_ba(&d, &D_L01_001E2A40_0031F688[D_001D52F0], &p);
    func_0038CF68(&d, &d, 1.0f);
    cam = &D_L01_001E2A40_0031F688[D_001D52F0];
    func_0038CE90(&e, &d, &cam->up);
    func_0038CF68(&e, &e, 1.0f);
    func_0038CE90(&f, &e, &d);
    if (roll != 0.0f) {
        *(vu0_q *)&z = 0;
        z.x = roll;
        func_0038D308(&c, &z);
        func_0038D5F0(&d, &d, &c);
    }
    func_0038CE20(&z, &d, lift);
    vec_add_ab(&p, &p, &z);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&q.v[i], &D_L01_001D7C50[i], size);
        func_0038D028(&q.v[i], &q.v[i], &d);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0_0031F688(&q, 0, 0);
    if (shrink != 0) {
        c = q.v[0];
        for (k = 1; k < 4; k++) {
            vec_add_ba(&c, &c, &q.v[k]);
        }
        func_0038CE20(&c, &c, 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ba(&t, &q.v[j], &c);
            func_0038CE20(&t, &t, 0.8f);
            vec_add_ab(&t, &c, &t);
            func_00389478(&t, &q.uv[j].u, &q.uv[j].v);
            if (func_00382468(1) == 0) {
                q.uv[j].u += func_003824E0(-jitter, jitter);
                q.uv[j].v += func_003824E0(-jitter, jitter);
            }
            if (1.0f < q.uv[j].u) {
                q.uv[j].u = 1.0f;
            } else if (q.uv[j].u < 0.0f) {
                q.uv[j].u = 0.0f;
            }
            if (1.0f < q.uv[j].v) {
                q.uv[j].v = 1.0f;
            } else if (q.uv[j].v < 0.0f) {
                q.uv[j].v = 0.0f;
            }
        }
    } else {
        for (n = 0; n < 4; n++) {
            func_00389478(&q.v[n], &q.uv[n].u, &q.uv[n].v);
            if (func_00382468(1) == 0) {
                q.uv[n].u += func_003824E0(-jitter, jitter);
                q.uv[n].v += func_003824E0(-jitter, jitter);
            }
            if (1.0f < q.uv[n].u) {
                q.uv[n].u = 1.0f;
            } else if (q.uv[n].u < 0.0f) {
                q.uv[n].u = 0.0f;
            }
            if (1.0f < q.uv[n].v) {
                q.uv[n].v = 1.0f;
            } else if (q.uv[n].v < 0.0f) {
                q.uv[n].v = 0.0f;
            }
        }
    }
    func_003D93B0(&q, -1, 1, 0x80);
    q.x88 = 0x8000000054;
    func_003A9440(0x47, 0x33001);
    func_003D2DA0_0031F688(&q, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_0031F688 */

/* localdecomp:start func_L01_0031FBC0 */
extern void func_L01_0031FD50(u8 *a0);
extern u8 *func_L01_0046CA28(u8 *a0, s32 a1, s32 a2, s32 a3);
extern void func_L01_0031FC60(u8 *a0);
extern f32 func_0038DAB8(f32, f32);

void func_L01_0031FBC0(u8 *a0) {
    u8 *p;

    if (a0[32] == 0) {
        func_L01_0031FD50(a0);
        p = func_L01_0046CA28(a0 + 16, 12, 0, 0);
        if (p != 0) {
            *(f32 *)(p + 12) = 157500.0f;
        }
        *(f32 *)(a0 + 240) = func_0038DAB8(*(f32 *)(a0 + 240), 0.041887905f);
        *(f32 *)(a0 + 244) = func_0038DAB8(*(f32 *)(a0 + 244), 0.15707964f);
        func_L01_0031FC60(a0);
    }
}
/* localdecomp:end func_L01_0031FBC0 */

/* localdecomp:start func_L01_0031FC60 */
typedef int Q_0031FC60 __attribute__((mode(TI)));
typedef union { Q_0031FC60 q; f32 f[4]; } V_0031FC60;
void func_L01_0031FC60(u8 *m) {
    extern s32 func_0038CAD0(s32);
    V_0031FC60 color;
    u8 *p = *(u8 **)(m + 0x68);
    f32 t;
    f32 r, g, b;
    u32 c, d;
    if (p != 0) {
        color.q = 0;
        color.f[0] = 128.0f;
        color.f[1] = 128.0f;
        color.f[2] = 128.0f;
        color.f[3] = 255.0f;
        func_0038CAD0((s32)(p + 0x10));
        t = (f32)*(s32 *)(p + 0x10) / 25.0f;
        r = (color.f[0] - 255.0f) * t + 255.0f;
        g = (color.f[1] - 64.0f) * t + 64.0f;
        b = (color.f[2] - 64.0f) * t + 64.0f;
        c = ((s32)g << 8) | 0xFF000000;
        d = ((s32)b << 16) | c;
        *(u32 *)(m + 0x78) = d | (s32)r;
    }
}
/* localdecomp:end func_L01_0031FC60 */

/* localdecomp:start func_L01_0031FD50 */
/* The position and the unit z vector live in VU0 registers (p, z); with only vf1/vf2 in the "j"
 * class, reload spills them to 0xC0/0xD0(sp) as retail does. */
typedef int Q_0031FD50 __attribute__((mode(TI)));
typedef union { Q_0031FD50 q; f32 f[4]; } V_0031FD50 __attribute__((aligned(16)));
void func_L01_0031FD50(u8 *obj) {
    extern s32 func_L01_003FB640(void *, f32, s32, void *);
    extern s32 func_L01_004AAC98(s32, s32, void *, s32);
    extern void func_L01_0040E790(void *, void *, void *);
    extern f32 func_0038CEA8(void *);
    V_0031FD50 old, drag, correction;
    vu0_q p, z, a, r;
    u8 *vars = *(u8 **)(obj + 0x68);
    u8 *collision;
    u8 *hit;
    V_0031FD50 *prev;

    if (vars == 0) {
        return;
    }
    prev = &old;
    old.q = *(Q_0031FD50 *)(obj + 0x10);
    __asm__("lqc2 %0, %1" : "=j"(p) : "m"(*(vu0_v4 *)(obj + 0x10)));
    __asm__("vmr32.xyzw %0, vf0" : "=j"(z));
    __asm__("lqc2 %0, %1" : "=j"(a) : "m"(*(vu0_v4 *)vars));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(a), "j"(p));
    __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(obj + 0x10)) : "j"(r));
    __asm__("sqc2 %1, %0" : "=m"(drag) : "j"(z));
    func_0038CE20(&drag, &drag, 0.0044f);
    vec_sub_ab(vars, vars, &drag);
    if (func_L01_003FB640(obj + 0x10, 0.1f, 0, obj)) {
        func_L01_004AAC98(2, 0, obj, *(s16 *)(obj + 0xAA));
        collision = (u8 *)D_L01_001EAA00;
        hit = *(u8 **)(collision + 0x18);
        if (hit != 0) {
            goto hit_test;
        }
        goto reflect;
    } else if (func_003D3CB0(prev, obj + 0x10, 0x10, obj, 0)) {
        func_L01_004AAC98(2, 0, obj, *(s16 *)(obj + 0xAA));
        collision = (u8 *)D_L01_001EAA00;
        hit = *(u8 **)(collision + 0x18);
        if (hit != 0) {
        hit_test:
            if ((u32)(*(u16 *)(hit + 0xAA) - 0x109E) < 2) {
                goto finish;
            }
            if (hit == *(u8 **)(obj + 0xB8)) {
                goto finish;
            }
        reflect:
            *(Q_0031FD50 *)(obj + 0x10) = *(Q_0031FD50 *)(collision + 0x30);
            func_L01_0040E790(vars, vars, collision + 0x40);
            *(f32 *)(vars + 8) += *(f32 *)(vars + 8);
            func_0038CE20(vars, vars, 0.25000003f);
        } else {
            *(Q_0031FD50 *)(obj + 0x10) = *(Q_0031FD50 *)(collision + 0x20);
            func_0038CF68(correction.f, (collision + 0x40), 0.1f);
            vec_add_ab(obj + 0x10, obj + 0x10, &correction);
            func_L01_0040E790(vars, vars, collision + 0x40);
            *(f32 *)(vars + 8) += *(f32 *)(vars + 8);
            func_0038CE20(vars, vars, 0.25000003f);
        }
    }
finish:
    if (func_0038CAD0((s32)(vars + 0x18)) || func_0038CEA8(vars) < 0.010000001f) {
        func_L01_004AAC98(1, 0, obj, *(s16 *)(obj + 0xAA));
        func_L01_003303B8(1.5f, obj + 0x10, 1, 10, 10, 10, 10, 30, 0,
                          0, 1, 0, 0, 0, 0, 0x10001, 0, 0x804020, 0x806040, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F804020, 0x28802020, 0xFF6020, 0,
                          0.0f, *(f32 *)(vars + 0x20), 2.0f);
        func_003C2880((Moby_0031BEF0 *)obj);
    }
}
/* localdecomp:end func_L01_0031FD50 */

/* localdecomp:start func_L01_00320088 */
#include "vu0.h"
typedef int q128_00320088 __attribute__((mode(TI)));
typedef struct {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    vu0_v4 v30;
    u8 pad40[4];
    s32 w44;
    u8 pad48[8];
    s32 w50;
    s32 w54;
} Vars_00320088;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0xF];
    u8 b30;
    u8 pad31[0x11];
    u8 b42;
    u8 b43;
    u8 pad44[0x1C];
    u8 b60;
    u8 pad61[7];
    Vars_00320088 *vars;
    u8 pad6C[0x10];
    s16 h7C;
    u8 pad7E[0x2C];
    u16 oclass;
} Moby_00320088;
typedef struct {
    vu0_q dir;
    void *owner;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 oclass;
    f32 damage;
    s32 w20;
} Query_00320088;
typedef struct {
    s32 a;
    s32 b;
} Filter_00320088;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0x6A];
    f32 f6C;
} Row_00320088;

__asm__(".extern D_L01_001DC974, 4");
__asm__(".extern D_L01_001DC94C, 4");
__asm__(".extern D_L01_001DC940, 4");
__asm__(".extern D_L01_001DC984, 4");
__asm__(".extern D_L01_001DC98C, 4");
__asm__(".extern D_L01_001DC93C, 4");
__asm__(".extern D_L01_001DC970, 4");
__asm__(".extern D_L01_001DC988, 4");
__asm__(".extern D_L01_001DC944, 4");
extern s32 D_L01_001DC974;
extern s32 D_L01_001DC94C;
extern s32 D_L01_001DC940;
extern s32 D_L01_001DC984;
extern s32 D_L01_001DC98C;
extern s32 D_L01_001DC93C;
extern s32 D_L01_001DC970;
extern s32 D_L01_001DC988;
extern f32 D_L01_001DC944;
extern s32 D_L01_001E17B0_00320088;
extern s32 D_L01_001E17A8_00320088;
extern f32 D_L01_001E17AC_00320088;
extern f32 D_L01_001E1820_00320088;
extern s32 D_L01_001E1824_00320088;
extern s32 D_L01_001DFB40_00320088;
extern u16 D_001A82EC[];
extern u8 D_001A30B0[];
extern vu0_v4 D_L01_001E29E0_00320088[];
extern Filter_00320088 D_L01_001DC990[];
extern u8 D_L01_002AE910[];
typedef struct { u8 b[320]; } E320_00320088;
typedef struct { u8 b[160]; } E160_00320088;
extern vu0_v4 D_L01_00276AA0_00320088[][20];
extern vu0_v4 D_L01_00276D20_00320088[][10];
extern vu0_v4 D_L01_002769C0_00320088[];
extern vu0_v4 D_L01_00276A30_00320088[];
extern u8 *D_L01_001E17B8_00320088[] __attribute__((section(".sdata")));
extern s32 D_L01_001E17D8_00320088[] __attribute__((section(".sdata")));
extern s32 D_L01_001E17F8_00320088[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E1800_00320088[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001EAA20_00320088;
extern u8 D_001A4C60[];
extern s32 D_L01_001D6694;
extern u8 *D_001D52FC;

void func_L01_00320088(Moby_00320088 *m) {
    extern void func_L01_003220D0();
    extern s32 func_L01_0041A5B0(s32, s32);
    extern s32 func_L01_005003D0(s32, s32);
    extern void func_L01_00444F38(void *, s32, s32, s32, s32);
    extern void func_003C2F58(void *, s32, void *);
    extern s32 func_L01_00424D88(s32);
    extern u8 *func_L01_00450BB0(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void func_L01_003F2278(s32, s32);
    extern void func_003A4F28(s32);
    extern s32 func_L01_004BA800(void);
    extern s32 func_L01_005119E0(s32);
    extern void func_L01_00322F80(void *, void *, f32);
    extern void func_003C3A10(void *, s32, s32, s32);
    extern s32 func_L01_004AA710(void *, s32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern void func_L01_00445208(f32 *, void *, void *, void *, void *, f32);
    extern void func_00382580(void *, f32, f32);
    extern void func_L01_00404A10(void *, void *);
    extern void func_L01_003221B8(u8 *);
    extern void func_L01_00322398(u8 *);
    extern s32 func_0038CBA0(void *, s32);
    extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32,
                                 s32, s32);
    extern s32 func_L01_003220A0();
    extern s32 func_L01_00321F88(u8 *);
    extern s32 func_L01_00322180(void);
    extern void func_L01_003218A8();
    extern void func_L01_004EA7D8(s32);
    extern s32 func_L01_003F2058(void *, s32);
    extern s32 func_L01_005118D0(s32, s32);
    extern f32 func_0038CEA8(void *);
    extern void func_L01_00321608(u8 *);
    extern void func_L01_00321A80(u8 *);
    extern void func_L01_00321710(u8 *);
    extern u8 *func_L01_0034E558(s32, s32, void *, void *, s32);
    extern s32 func_003D4D00(void *, f32, s32, void *, s32);
    Vars_00320088 *vars = m->vars;
    vu0_v4 at;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    s32 count;
    s32 level;
    u8 *beam;
    u8 *slot;
    f32 grow;
    s32 i, j, k2, k4, k5;

    level = ((Row_00320088 *)((s32)D_L01_002C5600 + D_001425C0[0x47] * 0xF0))->level;
    if (level == 0) {
        D_L01_001DC94C = 30;
        D_L01_001DC940 = 3;
    } else if (level == 1) {
        D_L01_001DC94C = 30;
        D_L01_001DC940 = 4;
    } else if (level == 2) {
        D_L01_001DC94C = 35;
        D_L01_001DC940 = 5;
    } else if (level == 3) {
        D_L01_001DC94C = 35;
        D_L01_001DC940 = 6;
    } else if (level >= 4) {
        D_L01_001DC94C = 40;
        D_L01_001DC940 = 7;
    }
    if (D_L01_001DC974 != 0) {
        D_L01_001DC940 = 1;
    }
    if (m->state == 0) {
        m->b30 = 0xFF;
        D_L01_001E17B0_00320088 = 0;
        m->state = 1;
        D_L01_001DC984 = 0x7F40FF40;
        func_L01_003220D0(m);
    }
    if (D_001A82EC[0] == 0 && ((Row_00320088 *)((s32)D_L01_002C5600 + D_001425C0[0x47] * 0xF0))->level == 0) {
        func_L01_0041A5B0(0xCA4, 0x67);
    }
    if (D_L01_001DC98C >= 8) {
        func_L01_0041A5B0(0x1519, 0x124);
        D_L01_001DC98C = 0;
    }
    if (D_001A4BE0.state == 1) {
        func_L01_005003D0(0x1D, 1);
    }
    if (m->b42 == m->b43 && (m->b60 & 2)) {
        func_L01_00444F38(m, 1, 0, 2, 0);
    }
    {
        s32 lv = ((Row_00320088 *)((s32)D_L01_002C5600 + D_001425C0[0x47] * 0xF0))->level;
        if (lv == 2) {
            m->h7C = 3;
        } else if (lv == 1) {
            m->h7C = 1;
        } else if ((u32)lv > 2) {
            m->h7C = 7;
        }
    }
    func_003C2F58(m, 0, &at);
    *(vu0_q *)&vars->v10 = *(vu0_q *)&at;
    if (D_L01_001DC93C != -1) {
        func_L01_00424D88(D_L01_001DC93C);
        D_L01_001DC93C = -1;
    }
    if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
        *(vu0_q *)&vars->v30 = *(vu0_q *)D_L01_001E29E0_00320088;
    } else {
        *(vu0_q *)&vars->v30 = *(vu0_q *)(D_001A4BE0.moby + 0xC0);
    }
    beam = func_L01_00450BB0(&vars->v10, &vars->v30, 0.34906584f, 0.95993108f, 10.0f, 0.78539819f, 0.61086524f, 1);
    if (D_L01_001E17B0_00320088 == 0) {
        if (vars->w54 >= 0) {
            func_L01_003F2278(vars->w54, 0);
            vars->w54 = -1;
        }
        if (vars->w50 != -1) {
            slot = D_001A30B0 + vars->w50 * 0x80;
            if (*(Moby_00320088 **)(slot + 0xDC) == m && slot[0xD0] != 0) {
                func_003A4F28(vars->w50);
            }
        }
        vars->w50 = -1;
    }
    if (D_L01_001D6694 == 6 || func_L01_004BA800() || D_001A4BE0.state == 0x65 || D_001A4BE0.state == 0x74) {
        if (vars->w50 != -1) {
            slot = D_001A30B0 + vars->w50 * 0x80;
            if (*(Moby_00320088 **)(slot + 0xDC) == m && slot[0xD0] != 0) {
                func_003A4F28(vars->w50);
            }
        }
        vars->w50 = -1;
    }
    if (!func_L01_005119E0(-1) && D_L01_001DC970 == 0 && D_L01_001E17B0_00320088 == 0 &&
        (*(s32 *)(D_001D52FC + 0x1A4) & D_001A4BE0.fireButton)) {
        func_003A52A0(3, 0, (u8 *)m);
        D_L01_001E1824_00320088 = 0;
    }
    if ((*(s32 *)(D_001D52FC + 0x1A0) & D_001A4BE0.fireButton) && func_L01_005119E0(-1) && D_L01_001DC970 == 0 &&
        D_001A4BE0.noFiring == 0 && D_L01_001D6694 == 0 && D_001A4BE0.state != 0x74) {
        s32 n;
        s32 have;

        D_L01_001E17B0_00320088++;
        if (D_L01_001E17B0_00320088 > 150) {
            D_L01_001E17B0_00320088 = 150;
        }
        vars->w44 = D_L01_001DC94C;
        if (D_001A4BE0.noFiring == 0) {
            f32 k;

            grow = (f32)D_L01_001E17B0_00320088 * 0.007f;
            if (0.7f < grow) {
                grow = 0.7f;
            }
            func_L01_00322F80(m, &at, grow);
            if (m->b43 != 2) {
                func_003C3A10(m, 2, 0, 0);
            }
            if (!func_L01_004AA710(m, vars->w50)) {
                if (D_L01_001D6694 == 0 && D_001A4BE0.state != 0x74) {
                    vars->w50 = func_003A52A0(2, 4, (u8 *)m);
                }
            }
            if (D_L01_001E17B0_00320088 >= 5) {
                if (D_L01_001DFB40_00320088 & 1) {
                    s32 i;
                    for (i = 0; i < 2; i++) {
                        *(vu0_q *)&a = *(vu0_q *)(D_001A4BE0.moby + 0xE0);
                        func_0038D890(&a, &a, &vars->v30, func_003824E0(-180.0f, 180.0f) * 0.017453292f);
                        func_0038CF68((f32 *)&a, (s32)&a, func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&a, &vars->v10, &a);
                        if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                            *(vu0_q *)&b = *(vu0_q *)D_L01_001E29E0_00320088;
                        } else {
                            *(vu0_q *)&b = *(vu0_q *)(D_001A4BE0.moby + 0xC0);
                        }
                        func_0038CF68((f32 *)&b, (s32)&b, -func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&b, &vars->v10, &b);
                        func_003C2F58(m, 1, &c);
                                                for (j = 0; j < 20; j++) {
                            k = j * 0.05f;
                            if (j == 19) {
                                k = 1.0f;
                            }
                            func_L01_00445208(&D_L01_00276AA0_00320088[i][j].x, &vars->v10, &c, &a, &b, k);
                            D_L01_00276AA0_00320088[i][j].x += func_003824E0(-0.05f, 0.05f);
                            D_L01_00276AA0_00320088[i][j].y += func_003824E0(-0.05f, 0.05f);
                            D_L01_00276AA0_00320088[i][j].z += func_003824E0(-0.05f, 0.05f);
                                                    }
                    }
                }
                if (D_L01_001E17B0_00320088 >= 20 && level >= 2) {
                    for (i = 0; i < 2; i++) {
                        *(vu0_q *)&a = *(vu0_q *)(D_001A4BE0.moby + 0xE0);
                        func_0038D890(&a, &a, &vars->v30, func_003824E0(-180.0f, 180.0f) * 0.017453292f);
                        func_0038CF68((f32 *)&a, (s32)&a, func_003824E0(1.0f, 4.0f) + grow);
                        vec_add_ab(&a, &vars->v10, &a);
                        if (func_0038CAD0((s32)&D_L01_001E17F8_00320088[i]) && D_001A4BE0.state != 7 &&
                            D_001A4BE0.state != 0xB && D_001A4BE0.state != 0xE && D_001A4BE0.state != 0x14) {
                            func_00382580(&b, 3.0f, 3.0f);
                            vec_add_ab(&b, &b, &vars->v10);
                            if (func_003D3CB0(&vars->v10, &b, 0x10, D_001A4BE0.moby, 0)) {
                                *(vu0_q *)&D_L01_001E1800_00320088[i] = *(vu0_q *)&D_L01_001EAA20_00320088;
                            } else {
                                vu0_v4 *cp = &c;
                                f32 r = func_003824E0(-70.0f, 70.0f);
                                if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                                    func_0038D890(cp, D_L01_001E29E0_00320088, D_L01_001E29E0_00320088 + 2,
                                                  r * 0.017453292f);
                                } else {
                                    func_0038D890(cp, D_001A4BE0.moby + 0xC0, D_001A4BE0.moby + 0xE0, r * 0.017453292f);
                                }
                                func_0038CF68((f32 *)&c, (s32)&c, 3.0f);
                                vec_add_ab(&D_L01_001E1800_00320088[i], &D_001A4C60, &c);
                            }
                            D_L01_001E17F8_00320088[i] = (func_00382498(15, 25) * 5 + 2) / 6;
                        } else {
                            vec_sub_ba(&b, &D_L01_001E1800_00320088[i], &vars->v10);
                            func_0038CF68((f32 *)&b, (s32)&b, func_003824E0(1.0f, 4.0f) + grow);
                            vec_add_ab(&b, &vars->v10, &b);
                                                        for (j = 0; j < 10; j++) {
                                k = j * 0.1f;
                                if (j == 9) {
                                    k = 1.0f;
                                }
                                func_L01_00445208(&D_L01_00276D20_00320088[i][j].x, &vars->v10, &D_L01_001E1800_00320088[i], &a, &b, k);
                                D_L01_00276D20_00320088[i][j].x += func_003824E0(-0.04f, 0.04f);
                                D_L01_00276D20_00320088[i][j].y += func_003824E0(-0.04f, 0.04f);
                                D_L01_00276D20_00320088[i][j].z += func_003824E0(-0.04f, 0.04f);
                                                            }
                        }
                    }
                }
                func_L01_00404A10(func_L01_003221B8, m);
            }
        }
        {
            u8 **list = (u8 **)&a;
            func_0038CBA0(list, 0x20);
            *(Filter_00320088 *)&c = D_L01_001DC990[0];
            if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                func_0038CF68((f32 *)&vars->v30, (s32)D_L01_001E29E0_00320088, 32.0f);
            } else {
                func_0038CF68((f32 *)&vars->v30, (s32)(D_001A4BE0.moby + 0xC0), 32.0f);
            }
            func_0038CF68((f32 *)&vars->v30, (s32)&vars->v30, 1.0f);
            func_L01_004501E8(&vars->v10, &vars->v30, 0.34906584f, 0.34906584f, 32.0f, &count, (s32)list, 8, 0,
                              0.34906584f, 0.34906584f, 0, &c, 1, -1, 0);
            n = 15;
            if ((u32)(level - 2) < 2) {
                n = 12;
            } else if (level >= 4) {
                n = 10;
            }
            if (count > 0 && (D_L01_001E17B0_00320088 % n == 0 || D_L01_001E17B0_00320088 == 150)) {
                if (count > 8) {
                    count = 8;
                }
                for (k2 = 0; k2 < count; k2++) {
                    have = func_L01_003220A0(m);
                    if ((level == 0 && have >= 3) || (level == 1 && have >= 4) || (level == 2 && have >= 5) ||
                        (level == 3 && have >= 6) || (level == 4 && have >= 7)) {
                        break;
                    }
                    if (func_L01_00321F88(list[k2])) {
                        func_003A52A0(0, 0, (u8 *)m);
                        break;
                    }
                }
            }
        }
        if (func_L01_00322180()) {
            func_L01_003218A8(m, 0x7F40FF40);
        }
        return;
    }
    if (D_L01_001E17B0_00320088 >= 20 && D_L01_001DC988 == 0) {
        if (vars->w44 == D_L01_001DC94C) {
            f32 ang;
            f32 len;
            s32 small;
            s32 mid;

            func_L01_004EA7D8(-1);
            vars->w54 = func_L01_003F2058(D_L01_002AE910, 0);
            func_L01_005118D0(-1, 1);
            D_L01_001DC98C = -1;
            D_L01_001E1824_00320088 = 1;
            func_003A52A0(1, 0, (u8 *)m);
            if (vars->w50 != -1) {
                slot = D_001A30B0 + vars->w50 * 0x80;
                if (*(Moby_00320088 **)(slot + 0xDC) == m && slot[0xD0] != 0) {
                    func_003A4F28(vars->w50);
                }
            }
            vars->w50 = -1;
            D_L01_001DC970 = 1;
            if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                func_0038CF68((f32 *)&vars->v30, (s32)D_L01_001E29E0_00320088, 32.0f);
            } else {
                func_0038CF68((f32 *)&vars->v30, (s32)(D_001A4BE0.moby + 0xC0), 32.0f);
            }
            vec_add_ba(&vars->v0, &vars->v30, &at);
            small = (u32)level < 2;
            *(vu0_q *)&vars->v20 = *(vu0_q *)&vars->v10;
            vars->v20.z += D_L01_001DC944;
            vec_sub_ab(&vars->v20, &vars->v20, &vars->v10);
            if (small) {
                ang = -107.0f;
            } else if ((u32)(level - 2) < 2) {
                ang = -80.0f;
            } else {
                ang = -60.0f;
            }
            func_0038D890(&vars->v20, &vars->v20, &vars->v30, ang * 0.017453292f);
            len = func_0038CEA8(&vars->v20);
            D_L01_001E1820_00320088 = 0.2f;
            if (func_L01_00322180()) {
                D_L01_001E1820_00320088 = func_003824E0(0.05f, 0.1f);
            }
            for (i = 0; i < D_L01_001DC940; i++) {
                f32 s;

                if (small) {
                    ang += 107.0f;
                    s = len * D_L01_001E1820_00320088;
                } else if ((u32)(level - 2) < 2) {
                    ang += 52.5f;
                    s = len * D_L01_001E1820_00320088;
                } else {
                    s = len * 0.35f;
                    ang += 30.0f;
                }
                func_0038CF68((f32 *)&vars->v20, (s32)&vars->v20, s);
                func_0038D890(&D_L01_002769C0_00320088[i], &vars->v20, &vars->v30, ang * 0.017453292f);
                vec_add_ba(&D_L01_002769C0_00320088[i], &vars->v10, &D_L01_002769C0_00320088[i]);
            }
            for (k4 = 0; k4 < D_L01_001DC940; k4++) {
                /* Per-level arms with the same delay: jump2 cross-jumps them after reload and only the
                 * compare stays (retail's unused sltiu $s2). rac2 precedent for equal arms merged at jump2:
                 * src/levels/08_tabora/L08_002BE8E8.c. */
                if (small) {
                    D_L01_001E17D8_00320088[k4] = k4 * 2 + func_00382468(8);
                } else if ((u32)(level - 2) < 2) {
                    D_L01_001E17D8_00320088[k4] = k4 * 2 + func_00382468(8);
                } else {
                    D_L01_001E17D8_00320088[k4] = k4 * 2 + func_00382468(8);
                }
            }
            {
                for (k5 = 1; k5 >= 0; k5--) {
                    D_L01_001E17F8_00320088[k5] = 0;
                }
            }
            func_L01_00321608((u8 *)m);
            D_L01_001E17A8_00320088 = 90;
            D_L01_001E17AC_00320088 = 0.01f;
            if (D_001A4BE0.state == 0x1D || D_001A4BE0.f16B0 != 0) {
                func_0038CE20(&a, D_L01_001E29E0_00320088, 10.0f);
            } else {
                func_0038CE20(&a, D_001A4BE0.moby + 0xC0, 10.0f);
            }
            func_0038CE20(&b, D_001A4BE0.moby + 0xE0, 1.5f);
            vec_add_ba(&a, (u8 *)&D_001A4BE0 + 0x80, &a);
            vec_add_ab(&a, &b, &a);
            func_L01_0034E558((s32)beam, 0x804020, &a, m, 0);
        }
        if (vars->w44 >= 5 && D_L01_001DC974 == 0) {
            func_L01_00322F80(m, &at, 0.7f);
        }
        if (D_L01_001DC974 == 0) {
            if (vars->w44 == 0x1B) {
                func_L01_00321A80((u8 *)m);
            }
            if (D_L01_001DFB40_00320088 % 3 != 0) {
                func_L01_00321710((u8 *)m);
            }
            func_L01_00404A10(func_L01_00322398, m);
        }
        func_0038CAD0((s32)&vars->w44);
    } else if ((u32)(D_L01_001E17B0_00320088 - 1) < 19) {
        if (D_L01_001DC98C != -1) {
            D_L01_001DC98C++;
        }
        func_003A52A0(5, 0, (u8 *)m);
    } else if (D_L01_001E17B0_00320088 >= 20 && D_L01_001DC988 != 0) {
        if (func_L01_00322180()) {
            func_L01_004EA7D8(-1);
            vars->w54 = func_L01_003F2058(D_L01_002AE910, 0);
            func_003A52A0(1, 0, (u8 *)m);
            if (vars->w50 != -1) {
                slot = D_001A30B0 + vars->w50 * 0x80;
                if (*(Moby_00320088 **)(slot + 0xDC) == m && slot[0xD0] != 0) {
                    func_003A4F28(vars->w50);
                }
            }
            vars->w50 = -1;
            D_L01_001DC970 = 1;
            func_L01_00321608((u8 *)m);
            for (i = 0; i < D_L01_001DC940; i++) {
                u8 *t = D_L01_001E17B8_00320088[i];

                ((Query_00320088 *)&a)->dir = *(vu0_q *)&D_L01_00276A30_00320088[i];
                func_L01_0034E558((s32)t, 0x804020, &a, m, 0);
                ((Query_00320088 *)&a)->w20 = 1;
                ((Query_00320088 *)&a)->owner = m;
                vec_sub_ba(&a, &D_L01_00276A30_00320088[i], &m->pos);
                func_0038CF68((f32 *)&a, (s32)&a, 1.0f);
                a.w = 5627.9248046875f;
                ((Query_00320088 *)&a)->oclass = m->oclass;
                ((Query_00320088 *)&a)->b18 = 3;
                ((Query_00320088 *)&a)->b19 = 2;
                {
                    s32 off = D_001425C0[0x47] * 0xF0;

                    ((Query_00320088 *)&a)->damage = ((Row_00320088 *)((s32)D_L01_002C5600 + off))->f6C;
                }
                ((Query_00320088 *)&a)->flags = 0x410000;
                func_0038CF68((f32 *)&a, (s32)&a, 0.5f);
                func_003D4D00(&D_L01_00276A30_00320088[i], 1.0f, 1, D_001A4BE0.moby, (s32)&a);
            }
        }
        if (vars->w44 >= 5 && D_L01_001DC974 == 0) {
            func_L01_00322F80(m, &at, 0.7f);
        }
        func_0038CAD0((s32)&vars->w44);
    }
    if (vars->w44 <= 0) {
        D_L01_001DC974 = 0;
        D_L01_001E17B0_00320088 = 0;
        D_L01_001DC970 = 0;
        func_L01_003220D0(m);
        D_L01_001DC988 = 0;
        D_L01_001DC984 = 0x7F40FF40;
    }
    if (D_L01_001E17B0_00320088 < 20 && D_L01_001DC974 == 0) {
        D_L01_001DC970 = 0;
        func_L01_003220D0(m);
        D_L01_001E17B0_00320088 = 0;
        D_L01_001DC988 = 0;
        D_L01_001DC984 = 0x7F40FF40;
    }
}
/* localdecomp:end func_L01_00320088 */

/* localdecomp:start func_L01_00321608 */
typedef int s128_00321608 __attribute__((mode(TI)));
typedef union {
    s128_00321608 q;
    f32 f[4];
} End_00321608;

__asm__(".extern D_L01_001DC940, 4");
extern s32 D_L01_001DC940;
extern End_00321608 D_L01_00276A30[];
extern u8 *func_L01_00322100(u8 *gun);
extern void func_L01_004CB128(void *at, u8 *target, s32 flag);
extern f32 func_003824E0(f32, f32);

/* hydra_arc_ends_set: sets the ends of the Spitting Hydra's spit arcs (the level's number,
   D_L01_001DC940) at the point in the gun's vars, 32 u along the aim; where func_L01_00322100
   picks a target it gets the target mark, and an end with none is jittered up to 0.2 on
   each axis. */
void func_L01_00321608(u8 *gun)
{
    End_00321608 *vars = *(End_00321608 **)(gun + 0x68);
    u8 *target;
    s32 i;

    for (i = 0; i < D_L01_001DC940; i++) {
        target = func_L01_00322100(gun);
        if (target != 0) {
            func_L01_004CB128(vars, target, 0);
        }
        D_L01_00276A30[i].q = vars->q;
        if (target == 0) {
            D_L01_00276A30[i].f[0] += func_003824E0(-0.2f, 0.2f);
            D_L01_00276A30[i].f[1] += func_003824E0(-0.2f, 0.2f);
            D_L01_00276A30[i].f[2] += func_003824E0(-0.2f, 0.2f);
        }
    }
}
/* localdecomp:end func_L01_00321608 */

/* localdecomp:start func_L01_00321710 */
#include "vu0.h"
extern End_00321608 D_L01_002769C0[];
__asm__(".extern D_L01_001DC940, 4");
extern f32 D_L01_001DC948;
__asm__(".extern D_L01_001DC948, 4");
extern f32 D_L01_001DC978;
__asm__(".extern D_L01_001DC978, 4");
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00445208(f32 *, void *, void *, void *, void *, f32);
void func_L01_00321710(u8 *gun) {
    extern u8 D_L01_002762C0[];
    u8 *vars = *(u8 **)(gun + 0x68);
    s32 i;
    s32 j;
    vu0_v4 t;
    f32 *r;
    f32 k;
    for (i = 0; i < D_L01_001DC940; i++) {
        vec_sub_ba(&t, &D_L01_00276A30[i], vars + 0x10);
        func_0038CF68(&t, &t, D_L01_001DC948);
        vec_add_ab(&t, &D_L01_00276A30[i], &t);
        r = (f32 *)((u8 *)D_L01_002762C0 + i * 0x100);
        for (j = 0; j < 16; j++) {
            k = j * 0.0625f;
            if (j == 15) {
                if (D_L01_001DC978) {
                    k = 1.0f;
                } else {
                    k = 1.0f;
                }
            }
            func_L01_00445208(r, vars + 0x10, &D_L01_00276A30[i], &D_L01_002769C0[i], &t, k);
            r[0] += func_003824E0(-D_L01_001DC978, D_L01_001DC978);
            r[1] += func_003824E0(-D_L01_001DC978, D_L01_001DC978);
            r[2] += func_003824E0(-D_L01_001DC978, D_L01_001DC978);
            r += 4;
        }
    }
}
/* localdecomp:end func_L01_00321710 */

/* localdecomp:start func_L01_003218A8 */
#include "vu0.h"
typedef struct { vu0_v4 pos; u8 pad10[0x38]; f32 phase; } Vars_003218A8;
extern s32 D_L01_001DC940_003218A8;
extern u8 *D_L01_001E17B8[] __attribute__((section(".sdata")));
extern vu0_v4 D_L01_001E29C0_003218A8[];
extern s32 D_L01_001DC984, D_L01_001DC97C;
__asm__(".extern D_L01_001DC940_003218A8, 4");
__asm__(".extern D_L01_001DC984, 4");
__asm__(".extern D_L01_001DC97C, 4");
void func_L01_003218A8(u8 *gun) {
    extern f32 func_0038DAB8(f32, f32);
    extern void func_L01_004CB128(void *, u8 *, s32);
    extern void func_0038CF68(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    extern f32 func_0038CF00(void *, void *);
    extern void func_L01_003F6F20(s32, u8 *, s32, Vars_003218A8 *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    Vars_003218A8 *vars = *(Vars_003218A8 **)(gun + 0x68);
    s32 i;
    vu0_v4 delta;
    f32 ratio;
    vars->phase = func_0038DAB8(vars->phase, 0.034906585f);
    for (i = 0; i < D_L01_001DC940_003218A8; i++) {
        u8 *target = D_L01_001E17B8[i];
        if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || (*(u16 *)(target + 0x34) & 2) || !target[0x31]) continue;
        func_L01_004CB128(vars, target, 0);
        vec_sub_ab(&delta, (vu0_v4 *)vars, &(D_L01_001E29C0_003218A8[0]));
        func_0038CF68(&delta, &delta, 1.0f);
        if (func_0038CE68(D_L01_001E29C0_003218A8 + 2, &delta) > 0.5f) {
            ratio = func_0038CF00(D_L01_001E29C0_003218A8, vars) / 150.0f;
            if (i == D_L01_001DC940_003218A8 - 1) D_L01_001DC984 = 0x7F2040FF;
            func_L01_003F6F20(0, gun, D_L01_001DC984, vars, D_L01_001DC97C, -1, 4,
                fabs_asm(0.9f - ratio * 0.65f), -vars->phase, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        }
    }
}
/* localdecomp:end func_L01_003218A8 */

/* localdecomp:start func_L01_00321A80 */
#include "vu0.h"
typedef struct {
    f32 vector[4];
    u8 *owner;
    u32 flags;
    u8 kind;
    u8 subtype;
    u16 class_id;
    f32 damage;
    s32 enabled;
} Hit_00321A80;
extern u8 D_001A4EC0[];
extern u8 *D_L01_00221098[];
extern vu0_v4 D_L01_001EAA20;
__asm__(".extern D_L01_001DC940, 4");
void func_L01_00321A80(u8 *self) {
    extern f32 func_L01_0040E548(void *, void *);
    extern u8 *func_L01_004669B0_00321A80(void *, f32, f32, f32, f32, s32, void *, u32, s32);
    extern s32 func_L01_00446780(u8 *, f32 *, s32, s32, s32, s32, f32, f32, f32);
    extern f32 func_0038D160(f32, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_L01_00443A18(f32, f32);
    extern f32 func_0038DAB8(f32, f32);
    extern u8 *func_L01_0046A610(f32 *, f32 *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
    Hit_00321A80 hit;
    vu0_v4 delta;
    f32 velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    End_00321608 *end;
    G_31DB28 *weapon;
    u8 *cam;
    u8 *particle;
    u8 *vars;
    u8 *mob;
    s32 i;
    s32 j;
    s32 spin;
    f32 angle;
    f32 size;
    f32 speed;
    f32 elevation;

    for (i = 0; i < D_L01_001DC940; i++) {
        end = &D_L01_00276A30[i];
        hit.owner = self;
        hit.flags = 0x410000;
        hit.damage = D_L01_002C5600[D_001425C0[0x47]].f6C;
        hit.enabled = 1;
        vec_sub_ba(hit.vector, end, self + 0x10);
        func_0038CF68(hit.vector, hit.vector, 0.7f);
        hit.class_id = *(u16 *)(self + 0xAA);
        hit.vector[3] = 5627.9248046875f;
        hit.kind = 1;
        hit.subtype = 1;
        if (func_L01_0040E548(self + 0x10, end) < 3600.0f &&
            func_003D3CB0(self + 0x10, end, 0, mob = D_001A4BE0.moby, (s32)&hit) != 0) {
            weapon = &D_L01_002C5600[D_001425C0[0x47]];
            if (((E240_321CB8 *)weapon)->x1 >= 4) {
                func_L01_00446780(self, end->f, 0x410000, 0, 1, 0, 2.0f, weapon->f6C, 0.0f);
            } else {
                func_L01_00446780(self, end->f, 0x410000, 0, 1, 0, 1.0f, weapon->f6C, 0.0f);
            }
            vec_sub_ab(&delta, &D_L01_001E29C0, &D_L01_001EAA20);
            angle = func_0038D160(delta.x, delta.y);
            cam = (u8 *)D_L01_001EAA00;
            for (j = 0; j < 20; j++) {
                func_0038CE20(velocity, D_001A4EC0, -(func_003824E0(0.2f, 3.0f) * 0.020000001415610313f));
                spin = func_L01_00443A18(1.0f, 2.0f);
                size = func_003824E0(0.3f, 0.75f) * 210000.0f;
                position[0] = *(f32 *)(cam + 0x20) + func_L01_00443A18(0.0f, 0.2f);
                position[1] = *(f32 *)(cam + 0x24) + func_L01_00443A18(0.0f, 0.2f);
                position[2] = *(f32 *)(cam + 0x28) + func_L01_00443A18(0.0f, 0.2f);
                particle = func_L01_004669B0_00321A80(position, 0.0f, 1.0f, 1.01f, size, spin, velocity, 0x7F202020, 0);
                if (particle != 0) {
                    particle[3] = 0x44;
                    *(s16 *)(particle + 0xA) = 75;
                    vars = particle + 0x20;
                    particle[9] = 0x44;
                    *(f32 *)(vars + 0x1C) = 4.0f;
                    *(s32 *)(vars + 4) = 3;
                    vars[0xA] = 0x30;
                    vars[0xB] = particle[0xA];
                }
                speed = func_003824E0(1.0f, 2.0f);
                elevation = func_003824E0(0.0f, 1.3962634f);
                size = func_0038DAB8(angle, func_L01_00443A18(0.0f, 1.3962634f));
                func_00382760(velocity, speed * 0.020000001415610313f, size, elevation);
                position[0] = *(f32 *)(cam + 0x20) + func_L01_00443A18(0.0f, 0.1f);
                position[1] = *(f32 *)(cam + 0x24) + func_L01_00443A18(0.0f, 0.1f);
                position[2] = *(f32 *)(cam + 0x28) + func_L01_00443A18(0.0f, 0.1f);
                size = func_003824E0(0.25f, 0.7f) * 210000.0f;
                particle = func_L01_0046A610(position, velocity, 25, 127, 0x7FFF8040, spin, size, 500.0f, 1.0f, 0.0f, 0.0f);
                if (particle != 0) {
                    particle[2] = D_L01_00221098[0x61][6];
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00321A80 */

/* localdecomp:start func_L01_00321F88 */
extern u8 *D_L01_001E17B8[] __attribute__((section(".sdata")));
extern f32 *func_00382348(u8 *);
s32 func_L01_00321F88(u8 *obj) {
    s32 i;
    s32 j;
    for (i = 0; i < 7; i++) {
        f32 *health = func_00382348(obj);
        if (D_L01_001E17B8[i] == obj) return 0;
        if (obj == 0) return 0;
        if (obj[0x20] == 0xFE) return 0;
        if (obj[0x20] == 0xFD) return 0;
        if (health == 0) return 0;
        if (*health <= 0.0f) return 0;
        if (*(u16 *)(obj + 0x34) & 2) return 0;
        if (obj[0x31] == 0) return 0;
    }
    for (j = 0; j < 7; j++) {
        if (D_L01_001E17B8[j] == 0) {
            D_L01_001E17B8[j] = obj;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00321F88 */

/* localdecomp:start func_L01_003220A0 */
extern u8 *D_L01_001E17B8[] __attribute__((section(".sdata")));
s32 func_L01_003220A0(void)
{
    s32 count = 0;
    s32 i;
    u8 **p = D_L01_001E17B8;
    for (i = 6; i >= 0; i--) {
        if (*p != 0) count++;
        p++;
    }
    return count;
}
/* localdecomp:end func_L01_003220A0 */

/* localdecomp:start func_L01_003220D0 */
extern s32 D_L01_001E17D0;

void func_L01_003220D0(void) {
    s32 i = 6;
    s32 *p = &D_L01_001E17D0;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
}
/* localdecomp:end func_L01_003220D0 */

/* localdecomp:start func_L01_00322100 */
extern u8 *D_L01_001E17B8[] __attribute__((section(".sdata")));
u8 *func_L01_00322100(u8 *gun) {
    s32 i;
    u8 *m;
    for (i = 0; i < 7; i++) {
        m = D_L01_001E17B8[i];
        if (m != 0) {
            D_L01_001E17B8[i] = 0;
            if (m[0x20] == 0xFE) goto invalid;
            if (m[0x20] == 0xFD) goto invalid;
            if (*(u16 *)(m + 0x34) & 2) goto invalid;
            if (m[0x31] != 0) goto valid;
invalid:
            return 0;
valid:
            return m;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00322100 */

/* localdecomp:start func_L01_00322180 */
s32 func_L01_00322180(void)
{
    s32 i;
    for (i = 0; i < 7; i++) {
        if (D_L01_001E17B8[i] != 0) return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00322180 */

/* localdecomp:start func_L01_003221B8 */
extern G_31DB28 D_L01_002C5600[];

extern s32 D_L01_001E17B0;
extern s32 D_L01_001DBCA0;
extern u8 D_00142607[];
extern E320_321CB8 D_L01_00276AA0[];
extern E160_321CB8 D_L01_00276D20[];
extern f32 func_003824E0(f32, f32);
extern void func_L01_003225F8(void *, s32, s32, u32, f32, f32, u32, s32, void *, s32, s32);

void func_L01_003221B8(u8 *a0) {
    s32 half;
    s32 i;
    f32 f;

    s32 t;
    half = D_L01_001E17B0 / 2;
    t = *(s32 *)(*(u8 **)(a0 + 104) + 68);
    D_L01_001DBCA0 |= 1;
    if (t != 0) {
        for (i = 0; i < 2; i++) {
            f = func_003824E0(0.025f, 0.03f);
            func_L01_003225F8(&D_L01_00276AA0[i], 20, half, 0x7F7F7F, f, func_003824E0(1.5f, 2.5f), 0xFF2020, 0, a0, 0, 1);
        }
        if (D_L01_001E17B0 >= 20 && (((E240_321CB8 *)&D_L01_002C5600) + D_00142607[0])->x1 >= 2) {
            for (i = 0; i < 2; i++) {
                f = func_003824E0(0.015f, 0.02f);
                func_L01_003225F8(&D_L01_00276D20[i], 10, half, 0xFF7F7F7F, f, func_003824E0(1.2f, 1.8f), 0xFFFF2020, 0, a0, 1, 0);
            }
        }
    }
}
/* localdecomp:end func_L01_003221B8 */

/* localdecomp:start func_L01_00322398 */
typedef struct { u8 b[256]; } Arc_00322398;
extern Arc_00322398 D_L01_002762C0[];
extern s32 D_L01_001E17D8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DC940, 4");
extern s32 D_L01_001DC974;
__asm__(".extern D_L01_001DC974, 4");
extern s32 D_L01_001E17A8;
extern f32 D_L01_001E17AC;
void func_L01_00322398(u8 *m) {
    extern s32 func_0038CAD0(s32);
    extern f32 func_003824E0(f32, f32);
    extern void func_L01_003225F8(void *, s32, s32, u32, f32, f32, u32, s32, void *, s32, s32);
    extern void func_003D9508(void *, s32, u32, s32, f32, f32, f32);
    u8 *vars = *(u8 **)(m + 0x68);
    s32 i;
    f32 a;
    if (*(s32 *)(vars + 0x44) != 0) {
        for (i = 0; i < D_L01_001DC940; i++) {
            if (func_0038CAD0((s32)&D_L01_001E17D8[i])) {
                a = func_003824E0(0.05f, 0.06f);
                func_L01_003225F8(&D_L01_002762C0[i], 16, 79, 0x7F7F7F, a,
                                  func_003824E0(3.0f, 5.0f), 0xFF2020, 0, m, 0, 0);
            }
        }
        if (D_L01_001DC974 == 0) {
            func_003D9508(vars + 0x10, 61, (D_L01_001E17A8 << 24) | 0xC82032, 1, D_L01_001E17AC, 0.08f, 0.0f);
            func_003D9508(vars + 0x10, 61, (D_L01_001E17A8 << 24) | 0xC82032, 1, D_L01_001E17AC * 2.0f, 0.08f, 0.0f);
            D_L01_001E17AC += 0.35f;
            D_L01_001E17A8 -= 6;
            if (D_L01_001E17A8 < 0) D_L01_001E17A8 = 0;
        }
    }
}
/* localdecomp:end func_L01_00322398 */

/* localdecomp:start func_L01_00322570 */
void func_L01_00322570(u8 *p)
{
    *(unsigned long *)(p + 128) = 0xFF9000000260;
    *(unsigned long *)(p + 112) = 0;
    *(f32 *)(p + 80) = 0.0f;
    *(f32 *)(p + 84) = 0.0f;
    *(f32 *)(p + 88) = 1.0f;
    *(f32 *)(p + 92) = 0.0f;
    *(f32 *)(p + 96) = 0.0f;
    *(f32 *)(p + 100) = 1.0f;
    *(f32 *)(p + 104) = 1.0f;
    *(f32 *)(p + 108) = 1.0f;
    *(f32 *)(p + 8) = -1.0f;
    *(f32 *)(p + 24) = 1.0f;
    *(f32 *)(p + 40) = -1.0f;
    *(f32 *)(p + 56) = 1.0f;
    *(f32 *)(p + 4) = -1.0f;
    *(f32 *)(p + 36) = 1.0f;
    *(f32 *)(p + 52) = 1.0f;
    *(f32 *)(p + 0) = 0.0f;
    *(f32 *)(p + 16) = 0.0f;
    *(f32 *)(p + 32) = 0.0f;
    *(f32 *)(p + 48) = 0.0f;
    *(f32 *)(p + 12) = 1.0f;
    *(f32 *)(p + 28) = 1.0f;
    *(f32 *)(p + 20) = -1.0f;
    *(f32 *)(p + 44) = 1.0f;
    *(f32 *)(p + 60) = 1.0f;
}
/* localdecomp:end func_L01_00322570 */

