#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3C4D90.c's earlier functions (tools/port_from_us.py) */
extern s32 func_003C4EF8_003C4F08(s16);
extern u32 D_001DA49C[];
extern u32 D_001DA4A4[];
extern f32 func_0038D288(s32 a);
extern void func_0038D348(s32 a, s32 b, f32 x);
extern f32 func_003828C0(f32, f32);
extern void func_0038D348(s32 a, s32 b, f32 x);
typedef int u128_3BF838 __attribute__((mode(TI)));
typedef struct { u128_3BF838 r[4]; } M_3BF838;
extern void func_0038D708();
extern void func_0038D990();
extern void func_0038DA20();
extern void func_003C4C60();
extern s32 func_0038D438(f32 *);
typedef struct { u8 pad[0x40]; } M_3BFAF8;
void func_0038D990(M_3BFAF8 *, void *);
void func_0038D3E0(void *, void *, M_3BFAF8 *);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BFBA8;
typedef int Q_3BFBA8 __attribute__((mode(TI)));
extern f32 D_001D5C00;
extern void func_0038D200(f32 *, void *, f32);
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BFC18;
typedef int Q_3BFC18 __attribute__((mode(TI)));
extern s32 D_001D5BEC_003C5538;
extern s32 D_001D5BF0;
typedef struct { u8 p0[0xB0]; V4_3BFC18 v; } S_3BFC18;
extern S_3BFC18 D_001A4BE0;
extern void func_0038D200(f32 *, void *, f32);
extern void func_003C54C8(void *, void *, s32);
extern void func_003C5538(void *);
extern s32 D_001D5BEC[];
extern void func_003C5538_003C5630();
extern void func_0038D348(s32, s32, f32);
extern void func_003C5630_003C56B0(void *);
extern void func_0038D200(f32 *, void *, f32);
extern void func_003C5728(s32, f32 *, s32);
extern void func_0038D270(f32 *, f32 *, s32);
extern void func_0038DBF0(f32 *, f32 *);
extern void func_0038D9D0(s32, f32 *, s32);
extern void func_0038D068(s32, f32 *, s32);

typedef int Q_3BFEF0 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BFEF0;
typedef struct { f32 m[4][4]; s32 c[4]; f32 uv[8]; long gs[4]; } P_3BFEF0;
extern V_3BFEF0 D_00222400;
extern f32 D_001D9180[2];
extern void func_0038D408();
extern void func_003D3158();
typedef struct {
    u8 p0[7]; u8 f7; u8 p8[9]; u8 f11; u8 f12; u8 p13; u8 f14; u8 p15; u8 f16; u8 f17; u8 p18[4];
    f32 f1C; f32 f20; f32 f24; f32 f28; f32 f2C; f32 f30; f32 f34; u16 f38; u8 p3A[0x12];
    f32 f4C; f32 f50; f32 f54; u8 p58[8]; f32 f60; f32 f64; u8 p68[4]; s8 f6C; s8 f6D; s8 f6E; s8 f6F;
    u8 p70[2]; s8 f72; s8 f73; u8 p74[2]; u8 f76; u8 p77; u8 f78; u8 f79; u8 f7A; u8 p7B[5];
    f32 f80; f32 f84; f32 f88; u8 p8C[4]; f32 f90; f32 f94;
} E_3C0188;
typedef struct { u8 p0[0x1C]; f32 *f1C; } T_3C0188;
typedef struct {
    u8 p0[0x34]; u16 f34; u8 p36[0xE]; f32 f44; u8 p48[4]; f32 f4C; u8 p50[0x18]; T_3C0188 *f68; u8 p6C[0x2C]; s32 f98;
} O_3C0188;
extern s32 D_001D5BEC_003C5A98;
extern void func_003C5238(void *, void *);
extern f32 func_0038D248(void *, void *);
extern void func_003C6720(void *, f32 *, f32 *, f32, f32, f32);
extern f32 func_0038D2B8(f32 *);
extern f32 func_003C54A0(s32, s32, s32);
extern s32 func_003C6420();
extern void func_003C6680();
extern f32 func_0038D540(f32, f32);
extern void func_0038DE98(f32, f32);
extern void func_0038D398(void);
typedef struct { f32 x, y, z, w; } V4_3C0188;
typedef int Q_3C0188 __attribute__((mode(TI)));
/* localdecomp:start func_003C5A98 */
extern void func_003C3DC8(void *, s32, s32, s32);
extern void func_003C4DF8(void *, void *);



/* Starts a moby's knockback reaction of the given kind: picks an animation and its speeds from
   the class data (or the fallbacks in knock), blends to it, and computes the launch velocity
   from the hit direction, under either gravity type. Returns 0 if no animation fits. */
s32 func_003C5A98(O_3C0188 *moby, E_3C0188 *knock, f32 *hit_dir, s32 kind, s32 seq) {
    u8 cc[2];
    f32 m30[4] __attribute__((aligned(16)));
    f32 m40[4] __attribute__((aligned(16)));
    f32 m50[4] __attribute__((aligned(16)));
    f32 speed;
    f32 up_speed;
    f32 c;
    f32 d;
    f32 ee;
    f32 f;
    f32 g;
    s32 picked_seq;
    s32 have_anim;
    f32 *t;

    t = moby->f68->f1C;
    if (seq != -1) {
        picked_seq = seq;
    }
    c = knock->f24;
    d = knock->f28;
    speed = knock->f1C;
    up_speed = knock->f20;
    g = knock->f2C;
    if (t != 0) {
        knock->f30 = *t;
        knock->f34 = *t;
    }
    knock->f14 = 0;
    have_anim = 1;
    switch (kind) {
    case 1:
    default:
        have_anim = 0;
        knock->f7 = 0xFF;
        break;
    case 2:
        knock->f7 = 0xFF;
        if (seq != -1) {
            func_003C6680(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f78);
            func_003C3DC8(moby, seq, knock->f78, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6420((void *)moby, 0, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f78)) {
            func_003C3DC8(moby, picked_seq, knock->f78, 2);
            moby->f44 = moby->f4C;
        } else if (!func_003C6420((void *)moby, 1, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f78)) {
            if (knock->f11 != 0xFF) {
                speed *= 0.5f;
                up_speed *= 0.5f;
                ee = knock->f6C;
                f = knock->f6D;
                func_003C3DC8(moby, knock->f11, knock->f78, 2);
                moby->f44 = moby->f4C;
            } else {
                have_anim = 0;
            }
        }
        break;
    case 3:
        knock->f7 = 0xFF;
        if (seq != -1) {
            func_003C6680(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f79);
            func_003C3DC8(moby, seq, knock->f79, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6420((void *)moby, 1, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f79)) {
            func_003C3DC8(moby, picked_seq, knock->f79, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6420((void *)moby, 0, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f79)) {
            func_003C3DC8(moby, picked_seq, knock->f79, 2);
            moby->f44 = moby->f4C;
        } else if (knock->f12 != 0xFF) {
            speed *= 0.75f;
            up_speed *= 0.75f;
            ee = knock->f6E;
            f = knock->f6F;
            func_003C3DC8(moby, knock->f12, knock->f79, 2);
            moby->f44 = moby->f4C;
        } else {
            have_anim = 0;
        }
        break;
    case 6:
        knock->f7 = 0xFF;
        if (seq != -1) {
            func_003C6680(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0]);
            func_003C3DC8(moby, picked_seq, 0, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6420((void *)moby, 5, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[0])) {
            func_003C3DC8(moby, picked_seq, 0, 2);
            moby->f44 = moby->f4C;
        } else {
            have_anim = 0;
        }
        break;
    case 4:
        knock->f7 = 0xFF;
        knock->f38 |= 1;
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (seq != -1) {
            func_003C6680(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f7A);
            func_003C3DC8(moby, picked_seq, knock->f7A, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6420((void *)moby, 3, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &knock->f7A)) {
            func_003C3DC8(moby, picked_seq, knock->f7A, 2);
            moby->f44 = moby->f4C;
        } else if (knock->f16 != 0xFF) {
            ee = knock->f72;
            f = knock->f73;
            func_003C3DC8(moby, knock->f16, knock->f7A, 2);
            moby->f44 = moby->f4C;
        } else {
            have_anim = 0;
        }
        break;
    case 5:
        knock->f7 = 0xFF;
        knock->f38 |= 2;
        moby->f98 = 0;
        moby->f34 &= 0xEFFF;
        if (seq != -1) {
            func_003C6680(moby, seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1]);
            func_003C3DC8(moby, picked_seq, 0, 2);
            moby->f44 = moby->f4C;
        } else if (func_003C6420((void *)moby, 4, &picked_seq, &speed, &up_speed, &c, &d, &ee, &f, &g, &cc[1])) {
            func_003C3DC8(moby, picked_seq, 0, 2);
            moby->f44 = moby->f4C;
        } else if (knock->f17 != 0xFF) {
            speed *= 1.5f;
            up_speed *= 1.5f;
            ee = knock->f72;
            f = knock->f73;
            func_003C3DC8(moby, knock->f17, 0, 2);
            moby->f44 = moby->f4C;
        } else {
            have_anim = 0;
        }
        knock->f90 = 0.125663713f;
        knock->f94 = 0.50265485f;
        break;
    }
    func_003C4DF8(moby, knock);
    if (have_anim) {
        if (kind != 1) {
            if (D_001D5BEC_003C5A98 != 0) {
                f32 s = func_003C54A0((s32)moby, (s32)hit_dir, 0);
                if (s < 1.0f) s = 1.0f;
                func_003C5538_003C5630((u8 *)moby + 0x10, m30, 0);
                func_0038D348((s32)m50, (s32)hit_dir, -1.0f);
                func_003C5238(m50, &knock->f64);
                {
                    f32 t = func_0038D248(m30, hit_dir);
                    func_0038D348((s32)m40, (s32)m30, t);
                }
                {
                    Q_3C0188 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3C0188 *)hit_dir));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3C0188 *)m40));
                    __asm__("vsub.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(V4_3C0188 *)hit_dir) : "j"(x));
                }
                if (func_0038D288((s32)hit_dir) < 1.0f) {
                    func_0038D348((s32)hit_dir, (s32)hit_dir, 1.0f);
                }
                func_0038D200(&knock->f80, hit_dir, speed);
                func_0038D348((s32)m40, (s32)m30, -up_speed * s);
                {
                    Q_3C0188 x, y;
                    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(V4_3C0188 *)&knock->f80));
                    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V4_3C0188 *)m40));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
                    __asm__("sqc2 %1, %0" : "=m"(*(V4_3C0188 *)&knock->f80) : "j"(x));
                }
            } else {
                func_003C6720(moby, hit_dir, hit_dir, 5.0f, 0.7853982f, 4.0f);
                if (func_0038D2B8(hit_dir) < 1.0f) {
                    ((void (*)(f32 *, f32 *, f32))func_0038D398)(hit_dir, hit_dir, 1.0f);
                }
                if (hit_dir[2] < 1.0f) {
                    hit_dir[2] = 1.0f;
                }
                knock->f80 = hit_dir[0] * speed;
                knock->f84 = hit_dir[1] * speed;
                knock->f88 = hit_dir[2] * up_speed;
                knock->f64 = ((f32 (*)(f32, f32))func_0038DE98)(func_0038D540(hit_dir[0], hit_dir[1]), 3.1415901f);
            }
            if (knock->f76 != 0 && kind < 4) {
                knock->f4C = 0.0f;
                knock->f50 = 0.0f;
                knock->f54 = -1.0f;
                knock->f60 = -1.0f;
            } else {
                knock->f54 = ee;
                knock->f60 = f;
                knock->f4C = c;
                knock->f50 = d;
                knock->f2C = g;
            }
        }
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003C5A98 */
