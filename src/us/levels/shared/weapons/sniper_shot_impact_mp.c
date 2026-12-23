#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005510B0 (src/levels/shared/L39_00550D48.c) */
/* localdecomp:start func_L39_00550780 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x12];
    f32 f34;
    u8 pad38[0x48];
} S_005510B0;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} G_005510B0;

typedef struct {
    vu0_q v0;
    void *p10;
    s32 i14;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} __attribute__((aligned(16))) A_005510B0;

typedef struct {
    vu0_q a;
    vu0_v4 b;
} __attribute__((aligned(16))) L_005510B0;

extern S_005510B0 mp_weapon_table_us[];
extern G_005510B0 coll_result_mp_us;
extern u8 hero_weapon_bits_decode_table_us[];
extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 func_L01_0032FE90_00550780(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_int_mp_us(s32, s32);
extern void func_00388830(void *, void *, f32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern s32 func_003CF790(void *, s32, void *, void *, f32);

static __inline__ void init_005510B0(L_005510B0 *s, vu0_v4 *pos, vu0_q *v) {
    vu0_q *b = (vu0_q *)&s->b;
    vu0_q t = *(vu0_q *)pos;
    vu0_q u = *v;
    *b = t;
    s->a = u;
}

static __inline__ s32 chk_005510B0(u8 *o, s32 sh) {
    u32 buf[2];
    u8 *p;
    u8 *dst;
    u32 n, m, base, t, a, b, q;
    s32 i;
    u16 x;

    p = o + 0x1A41;
    if (o[0x1A41] == 0) {
        x = 0;
    } else {
        n = o[0x1A41];
        m = n + 1;
        base = ((u32)p - n) & 7;
        dst = (u8 *)buf;
        i = 0;
        do {
            t = (base + i) & 7;
            i += 3;
            *dst++ = hero_weapon_bits_decode_table_us[t * 209 + m];
        } while (i < 24);
        a = buf[0] ^ (u32)p;
        b = buf[1] ^ a;
        buf[0] = a;
        q = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
        buf[1] = q;
        x = *(u16 *)(buf + 1);
    }
    return ((s16)x >> sh) & 1;
}

void sniper_shot_impact_mp(u8 *a0, void *a1) {
    L_005510B0 seg;
    u8 *st;
    S_005510B0 *p;
    s32 i;
    s32 vis;

    init_005510B0(&seg, (vu0_v4 *)(a0 + 0x10), (vu0_q *)a1);
    st = *(u8 **)(a0 + 0x68);
    seg.b.w = 1.5f;
    if (sphere_in_view_mp(&seg.b, 0, 96.0f) >= 0 || st[0x38] == 1) {
        vu0_v4 dir;

        func_L01_0032FE90_00550780(&seg, 0, 0xC, 4, 5, 5, 0, 0, 0.13f, 0.0f, 0.0f, 0.0f,
                          0, 1, 0, 0, 0, 0, 0x10000, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF20FF, 0xFF8F00,
                          0xFF6430, 0x7FFFA0FF, 0x28FF00FF, 0xFF6430, 0);

        {
            vu0_q qa, qb, qr;
            __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(a0 + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)(*(u8 **)(st + 0x3C) + 0x23A0)));
            __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
            __asm__("sqc2 %1, %0" : "=m"(dir) : "j"(qr));
            func_00388830(&dir, &dir, rand_range_mp_us(0.1f, 0.2f));
            for (i = 0; i < 2; i++) {
                dir.x += rand_range_mp_us(-0.05f, 0.05f);
                dir.y += rand_range_mp_us(-0.05f, 0.05f);
                dir.z += rand_range_mp_us(-0.05f, 0.05f);
                particle_spawn_glare_us(&seg, &dir, rand_int_mp_us(0x19, 0x28), 0.004055556f);
            }
        }
    }
    vis = *(s32 *)(st + 0x4C);
    if ((vis == 0 || vis == coll_result_mp_us.f18) && !chk_005510B0(*(u8 **)(st + 0x3C), 3)) {
        return;
    }
    {
    A_005510B0 args;
    args.p10 = a0;
    args.i14 = 0x1010001;
    if (hero_weapon_upgraded_mp(*(void **)(st + 0x3C), 3)) {
        S_005510B0 *tb = mp_weapon_table_us;
        p = tb + tb[3].b21;
    } else {
        p = mp_weapon_table_us;
        p += 3;
    }
    args.f1C = p->f34;
    args.i20 = 1;
    args.v0 = *(vu0_q *)st;
    func_00388830(&args, &args, 1.0f);
    args.b18 = 3;
    *(f32 *)((u8 *)&args + 0xC) = 5627.9248f;
    args.b19 = 2;
    args.h1A = *(u16 *)(a0 + 0xAA);
    func_003CF790(&seg, 1, *(void **)(*(u8 **)(st + 0x3C) + 0x2524), &args, 2.0f);
    }
}
/* localdecomp:end func_L39_00550780 */
