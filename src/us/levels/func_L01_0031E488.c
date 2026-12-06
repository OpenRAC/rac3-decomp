#include "common.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L01_0031E968. */
/* localdecomp:start func_L01_0031E488 */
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
extern s32 D_L01_001D673C;
extern s32 D_L01_001D6740;
typedef struct {
    u8 pad0[0x6C];
    f32 f6C;
    u8 pad70[0x80];
} G_31DB28;

extern u8 D_L01_001425C0[];
extern G_31DB28 D_L01_002C5640[];
extern s32 D_L01_001DB02C;
extern T_31DB28 *D_L01_001A71A0[];
extern void func_L01_00443840(T_31DB28 *, H_31DB28 *);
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
extern Opt_0031E968 D_L01_001DC908[];
typedef struct {
    Q_0031E968 velocity;
    f32 spin[4];
    s16 timer;
    s16 delay;
    s32 big;
    s32 effect;
    s32 alt;
} Vars_0031E968;
extern u8 *D_L01_001EEB00[];
extern f32 D_L01_001DC8E0, D_L01_001DC8EC, D_L01_001DC8F0, D_L01_001DC8FC, D_L01_001DC900;
__asm__(".extern D_L01_001DC8E0, 4");
__asm__(".extern D_L01_001DC8EC, 4");
__asm__(".extern D_L01_001DC8F0, 4");
__asm__(".extern D_L01_001DC8FC, 4");
__asm__(".extern D_L01_001DC900, 4");
extern void *func_L01_0032FE90(vu0_q *pos, s32 notify, s32 w20, s32 w24, s32 w28, s32 w2C, s16 h32, s16 h30,
                        f32 scale, f32 last, f32 f6C, f32 f68,
                        s16 h18, s16 h1C, s16 h1A, s16 h1E, s16 h16, s16 h3C, s32 w64, s32 owner,
                        s32 u0, s32 u1, s32 u2, s32 u3, s32 u4, s32 u5,
                        s32 w58, s32 w5C, s32 w60, s16 h36);
void func_L01_0031E488(u8 *obj) {
    extern void func_003BFC18(u8 *, f32 *, s32);
    extern s32 func_L01_004C7670(void);
    extern void func_L01_004C6EC8(u8 *, u8 *);
    extern void func_L01_004C4AD8(s32, void *, s32);
    extern void func_L01_004C4190(u8 *, void *, f32);
    extern s32 func_L01_004C42C0(Move_0031E968 *, s32);
    extern s32 func_L01_004C73B0(s32);
    extern void func_00389118(void *, void *, void *);
    extern s32 func_003CF790(void *, s32, void *, void *, f32);
    extern s32 func_003BF5E0(void *);
    extern f32 *func_0037E0B8(void *);
    extern f32 func_003887C8(void *, void *);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00388730(void *, void *);
    extern f32 func_00388770(void *);
    extern void func_00388830(void *, void *, f32);
    extern void func_00388758(float *, float *, float *);
    extern f32 func_L01_00440918(f32, f32);
    extern f32 func_0037E250(f32, f32);
    extern void func_003BF2F8(f32 *, u8 *, f32);
    extern s32 func_0039FE80(s32, s32, u8 *);
    extern s32 func_003883C8(void *);
    extern void func_L01_0031AC38(void *, s32, s32);
    extern void func_L01_004C4AB8(s32);
    extern void func_003BD360(Moby_0031BEF0 *);
    extern void func_L01_00444070(u8 *, f32);
    f32 normal[4] __attribute__((aligned(16)));
    f32 old[4] __attribute__((aligned(16)));
    Vars_0031E968 *vars = *(Vars_0031E968 **)(obj + 0x68);
    f32 scale;

    func_003BFC18(obj + 0x10, normal, 1);
    if (func_L01_004C7670()) {
        func_L01_004C6EC8(obj + 0x10, obj + 0x10);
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
        func_L01_004C4AD8(vars->effect, &vars->velocity, 0);
        func_L01_004C4190(obj + 0x10, &vars->velocity, 0.00405555591f);
        opt = D_L01_001DC908[0];
        factor = 1.5f;
        radius = D_L01_001DC8EC;
        if (vars->big != 0) {
            radius = D_L01_001DC8FC;
        }
        move.start = *(Q_0031E968 *)old;
        move.end = *(Q_0031E968 *)(obj + 0x10);
        move.velocity = vars->velocity;
        move.hit = obj;
        move.options = &opt;
        move.mode = 3;
        move.radius = radius;
        move.factor0 = D_L01_001DC8E0;
        move.factor1 = factor;
        move.flags = 0;
        move.unknown = 0;
        move.field98 = 0;
        res = func_L01_004C42C0(&move, -1);
        r = func_L01_004C73B0(move.out94);
        *(Q_0031E968 *)(obj + 0x10) = move.end;
        vars->velocity = move.velocity;
        func_00389118(obj + 0xC0, obj + 0xC0, vars->spin);
        func_00389118(obj + 0xD0, obj + 0xD0, vars->spin);
        func_00389118(obj + 0xE0, obj + 0xE0, vars->spin);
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
                count = func_003CF790(obj + 0x10, 1, D_L01_001A71A0[0], 0, 7.0f);
                idx = -1;
                if (count != 0) {
                    f32 best = 10000.0f;
                    for (k = 0; k < count; k++) {
                        u8 *o = D_L01_001EEB00[k];
                        f32 *hp;
                        f32 d;
                        if (o[0x31] == 0) continue;
                        if (func_003BF5E0(o) != 0) continue;
                        hp = func_0037E0B8(o);
                        if (hp == 0) continue;
                        if (*hp <= 0.0f) continue;
                        if (o == 0) continue;
                        if (*(u8 **)(o + 0x24) == 0) continue;
                        if ((*(u8 **)(o + 0x24))[0x46] != 5) continue;
                        d = func_003887C8(o + 0x10, obj + 0x10);
                        if (d < best) {
                            best = d;
                            idx = k;
                        }
                    }
                    if (idx >= 0) {
                        u8 *o = D_L01_001EEB00[idx];
                        f32 *hp = func_0037E0B8(o);
                        f32 speed;
                        *(Q_0031E968 *)v = *(Q_0031E968 *)(o + 0x10);
                        if (D_L01_001D673C != 0) {
                            func_003886E8(q, o + 0xE0, hp[4]);
                            vec_add_ab(v, v, q);
                        } else {
                            v[2] += hp[4];
                        }
                        func_003886E8(q, normal, func_00388730(normal, &vars->velocity));
                        vec_sub_ab(a, &vars->velocity, q);
                        speed = func_00388770(a);
                        if (speed != 0.0f) {
                            f32 dot;
                            vec_sub_ab(b, v, obj + 0x10);
                            dot = func_00388730(b, normal);
                            func_003886E8(c, normal, dot);
                            vec_sub_ab(e, b, c);
                            if (speed < 0.0666666701f) speed = 0.0666666701f;
                            func_00388830(e, e, speed);
                            vec_add_ab(&vars->velocity, e, q);
                        }
                    }
                }
                *(Q_0031E968 *)v = vars->velocity;
                v[2] = 0.0f;
                func_00388758(v, v, normal);
                func_00388830(v, v, 1.0f);
                ang = func_L01_00440918(0.0f, 0.5235988f);
                if (fabs_asm(ang) < 0.00001f) {
                    func_003BF2F8(q, (u8 *)normal, ang);
                    func_00389118(v, v, q);
                }
                func_003BF2F8(vars->spin, (u8 *)v, func_0037E250(0.0523598827f, 0.104719765f));
                func_0039FE80(0, 0, obj);
            }
        }
        {
            Dmg_0031E968 dmg;
            dmg.owner = obj;
            dmg.kind = 0x01030000;
            dmg.power = (D_L01_002C5640 + D_L01_001425C0[0x13])->f6C;
            if (vars->alt != 0) {
                dmg.power = (D_L01_002C5640 + D_L01_001425C0[0x3F])->f6C * 0.1f;
            }
            hit = 0;
            dmg.enabled = 1;
            dmg.dir.q = vars->velocity;
            range = 2.0f;
            func_00388830(dmg.dir.lane, dmg.dir.lane, 1.0f);
            dmg.type = 3;
            dmg.dir.lane[3] = 5627.9248046875f;
            dmg.flag = 1;
            dmg.klass = *(u16 *)(obj + 0xAA);
            if (vars->big != 0) {
                range = 7.0f;
            }
            if (func_003883C8(&vars->timer) || (res > 0 && (r == 1 || r == 2))) {
                hit = 1;
            } else if (vars->delay == 0) {
                n = func_003CF790(obj + 0x10, 1, D_L01_001A71A0[0], 0, range);
                for (i = 0; i < n; i++) {
                    u8 *o = D_L01_001EEB00[i];
                    f32 *hp = func_0037E0B8(o);
                    s32 immune = func_003BF5E0(o);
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
                    func_L01_00443840((T_31DB28 *)o, (H_31DB28 *)&dmg);
                    hit = 1;
                    if (immune == 0) {
                        if (vars->big != 0) {
                            func_L01_0031AC38(o, 0xA6, *(s32 *)(obj + 0xB8));
                        } else {
                            func_L01_0031AC38(o, 0x13, *(s32 *)(obj + 0xB8));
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
            func_0039FE80(1, 0, obj);
            scale = 0.6f;
            if (vars->big != 0) scale = 1.2f;
            if (vars->alt != 0 && vars->big != 0) scale = 1.0f;
            func_L01_0032FE90((vu0_q *)(obj + 0x10), 0, 6, 5, 6, 8, 10, 0, scale, 0.0f, 0.0f, 0.0f,
                0, 0, 0, 0, 0, 0, 0,
                D_L01_001DB02C,
                0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_004C4AB8(vars->effect);
            func_003BD360((Moby_0031BEF0 *)obj);
            return;
        }
        break;
    }
    case 2:
        func_L01_004C4AB8(vars->effect);
        func_003BD360((Moby_0031BEF0 *)obj);
        return;
    }
    scale = D_L01_001DC8F0;
    if (vars->big != 0) {
        scale = D_L01_001DC900;
    }
    if (D_L01_001D673C == 0 && D_L01_001D6740 == 0) {
        func_L01_00444070(obj, scale);
    }
}
/* localdecomp:end func_L01_0031E488 */
