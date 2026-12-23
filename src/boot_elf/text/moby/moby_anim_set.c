#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern f32 func_003C3FA0(f32, f32, f32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3C3280.c's earlier functions (tools/port_from_us.py) */
typedef struct { f32 x, y, z, w; } V4_3BDAC8;
typedef struct { f32 m[12]; V4_3BDAC8 v; } M_3BDAC8;
typedef int Q_3BDAC8 __attribute__((mode(TI)));
extern void func_003CA858();
extern void func_0038D200(f32 *, void *, f32);
extern void func_0038D950();
extern void func_0038DA20();
extern int D_001DA050_003C3478;
extern int D_001DA490_003C3478;
extern s32 D_001D4BB0_003C3478;
extern void func_003CB408();
extern void func_003A99D0();
typedef struct { s16 a; s16 b; } T_BDC90;
typedef struct { u8 c[0xC]; s32 fC; } E_BDC90;
typedef struct { u8 p0[0x20]; E_BDC90 *f20; } O_BDC90;
extern s32 D_002DDFF0[];
extern O_BDC90 *D_002DA740[];
extern T_BDC90 D_002DD830[];
extern int D_001DA4E4_003C3640;
extern s32 D_001DA4E0;
extern s32 D_001D9D34_003C3640;
extern s32 D_001D5BA8_003C3640;
extern void func_003D1AC0();
extern void func_003D1768();
typedef struct { u8 pB_[0xB]; u8 bB; u8 pC[0x14]; s32 f20; } T_3BDEA8;
typedef struct { u8 p0[0x24]; T_3BDEA8 *f24; } O_3BDEA8;
extern u8 *D_001DA530;
extern u8 D_002FC1A0[];
extern u8 D_00380120[];
extern u8 D_001D7830[];
extern void func_0038D108();
extern u8 D_00380250[];
extern s32 D_001D9D30;
extern s32 D_001D9D38;
extern void func_11F0A0(s32);
extern void func_0038D108(u32 *, s32, s32);
extern void func_003CB6B8();
extern void func_0038CF58();
extern void func_0038D108();
extern u8 D_002DA380[];
extern void func_0038D108();
extern u8 D_002DA380[];
extern void func_003A9348(void *);
extern u8 D_002FC1A0[];
extern void func_003A96F0();
extern void func_003A97F8(s32, unsigned long);
extern u8 D_00110790[];
extern u8 D_00100080[];
extern u16 D_00110780[];
extern s32 D_001D9D1C_003C3A78;
extern s32 D_001DA050_003C3A78;
extern s32 D_001D9D38_003C3A78;
extern s32 D_001D9D30_003C3A78;
extern s32 D_001DA490_003C3A78;
extern u8 *D_001DA530_003C3A78;
extern s32 D_001DA054_003C3A78;
extern s32 D_001DA498_003C3A78;
extern s32 D_001DA4E4_003C3A78;
extern void *D_001DA498_003C3B38;
extern void func_003A97F8(s32, unsigned long);
extern void func_11F0A0(s32);
extern void func_003C3A48(void);
extern void *func_003CB798(s32, void *, s32, s32);
extern void func_003C3A18(void);
extern void func_003C3478(void);
extern void func_003C39A8(void);
extern void func_003C3640(void);
extern void func_003C3780(void);
extern s32 D_001DA4E4[];
extern u8 *D_001DA530;
extern u8 D_002FC1A0[];
extern void func_003C39F0();
extern void func_003C3A78();
extern void func_003C3BB8();
s32 func_003CB798_003C3C18(s32, s32, s32, s32);
extern s32 D_001DA498;
extern s32 D_001DA49C;
extern s32 D_001DA4D4;
extern int D_001DA49C;
extern int D_001DA4A4;

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3CD8);

/* localdecomp:start func_003C3CF0 */
typedef struct { u8 p10[0x10]; u8 n; u8 f11; } T_3BE418;
typedef struct { u8 p0[0x48]; T_3BE418 *e[1]; } Q_3BE418;
typedef struct {
    u8 p0[0x24]; Q_3BE418 *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; s32 f44; f32 f48; f32 f4C; u8 p50[8]; f32 *f58; u8 p5c[4]; u8 f60; u8 p61[0xB]; u8 f6C;
} S_3BE418;
extern void func_003C2D68();
/* Cuts the moby straight to keyframe key of sequence seq, without blending. The key is clamped
   to the sequence's last one, and the following key wraps to 0. */
void func_003C3CF0(S_3BE418 *moby, s32 seq, s32 key) {
    s32 clamped_key;
    s32 last_key;
    clamped_key = key;
    if (!(key < moby->f24->e[seq]->n)) clamped_key = moby->f24->e[seq]->n - 1;
    moby->f42 = seq;
    moby->f40 = clamped_key;
    moby->f41 = clamped_key + 1;
    last_key = moby->f24->e[seq]->n - 1;
    if (last_key < moby->f41) moby->f41 = last_key;
    moby->f43 = seq;
    moby->f44 = 0;
    if (!(moby->f41 < moby->f24->e[seq]->n)) moby->f41 = 0;
    func_003C2D68(moby);
    moby->f4C = *moby->f58;
    moby->f60 &= 0xFD;
    moby->f6C = moby->f24->e[seq]->f11;
}
/* localdecomp:end func_003C3CF0 */

/* localdecomp:start func_003C3DC8 */
/* the same code as frontbin's func_003C3A10 */
typedef struct {
    u8 p0[0x24]; Q_3BE418 *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} S_003C3DC8;
extern u128_t D_002DA100[];
extern void func_003C7258_003C3DC8(void *, s32, u16);
extern s32 func_003C30E8();
extern void func_003C8ED0();
/* Blends the moby from its current pose to keyframe key of sequence seq over the given ticks,
   saving the current pose in a slot if a blend or joint layer is in progress. With no ticks it
   cuts straight there. */
void func_003C3DC8(S_003C3DC8 *moby, s32 seq, s32 key, s32 ticks) {
    s32 pose_slot;
    if (key >= moby->f24->e[seq]->n) key = moby->f24->e[seq]->n - 1;
    if (ticks <= 0) {
        func_003C3CF0((S_3BE418 *)moby, seq, key);
        return;
    }
    if (moby->f42 == moby->f43) {
        if (moby->f60 & 2) moby->f44 = 0.0f;
    }
    if (key >= 1 && key <= 11) func_003C7258_003C3DC8(moby, seq, key);
    if (moby->f44 > 0.025f || moby->f50 != 0 || moby->f54 != 0) {
        pose_slot = func_003C30E8(moby);
        if (pose_slot >= 0) {
            func_003C8ED0(moby, pose_slot | 0x300);
            D_002DA100[pose_slot] = moby->f80;
            if (moby->f42 != 0xFF) moby->fA9 = moby->f42;
            moby->f42 = 0xFF;
            moby->f40 = pose_slot;
        }
    }
    moby->f41 = key;
    moby->f43 = seq;
    func_003C2D68(moby);
    moby->f48 = 1.0f;
    moby->f44 = 0.0f;
    moby->f4C = 1.0f / (f32)ticks;
    moby->f60 &= 0xFD;
    moby->f6C = moby->f24->e[seq]->f11;
}
/* localdecomp:end func_003C3DC8 */
TEXT_PADDING(4);

typedef struct {
    u8 p0[0x24]; Q_3BE418 *f24; u8 p28[0x18];
    u8 f40; u8 f41; u8 f42; u8 f43; f32 f44; f32 f48; f32 f4C; void *f50; void *f54; u8 p58[8]; u8 f60; u8 p61[0xB]; u8 f6C;
    u8 p6D[0x13]; u128_t f80; u8 p90[0x19]; u8 fA9;
} S_3BE4F0;
extern u128_t D_002DA100[];
extern void func_003C7258_003C3CB0();
extern s32 func_003C30E8();
extern void func_003C8ED0();

LINKER_REMNANT("asm/boot_elf/remnants", func_003C3F80);

extern f32 func_0038D478(f32);
/* localdecomp:start func_003C3FA0 */
extern f32 func_0038D478 (f32);

/* Interpolates from a to b by t along a half cosine wave, easing in and out. Returns the exact
   end values when t is 0 or 1. */
f32 func_003C3FA0 (f32 a, f32 b, f32 t)
{
  f32 weight;
  if (t == 0.0f)
    return a;
  if (t == 1.0f)
    return b;
  weight = (1.0f - func_0038D478 (t * 3.1415927f)) * 0.5f;
  return a + (b - a) * weight;
}
/* localdecomp:end func_003C3FA0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4038);

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_3BE7F0;
extern V_3BE7F0 D_00227660;
s32 func_003D4068(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
/* localdecomp:start func_003C40E8 */
s32 func_003D4068(V_3BE7F0 *, V_3BE7F0 *, s32, s32, s32);
/* Casts a ray straight down from dz above pos to height 0.01 and returns the height of the hit,
   or 0 when nothing is hit. */
f32 func_003C40E8(V_3BE7F0 *pos, s32 flags, s32 ignore, f32 dz) {
    V_3BE7F0 bottom = *pos;
    V_3BE7F0 top = *pos;
    bottom.z = 0.01f;
    top.z += dz;
    if (func_003D4068(&top, &bottom, flags | 2, ignore, 0)) return D_00227660.z;
    return 0.0f;
}
/* localdecomp:end func_003C40E8 */

/* localdecomp:start func_003C4158 */
typedef int Q_3BE860 __attribute__((mode(TI)));
extern V_3BE7F0 D_001A4C90;
extern void func_003C5538_003C4158();
/* Casts a ray from scale units above pos, along the local up direction, towards the point in
   D_001A4C90. Writes the hit point to out and returns 1, or writes that point and returns 0. */
s32 func_003C4158(V_3BE7F0 *out, void *pos, s32 flags, s32 ignore, f32 scale) {
    V_3BE7F0 center, start, up;
    Q_3BE860 x, y;
    func_003C5538_003C4158(pos, &up, 1);
    center = D_001A4C90;
    func_0038D200((f32 *)&start, &up, scale);

    __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(V_3BE7F0 *)pos));
    __asm__("lqc2 %0, %1" : "=j"(x) : "m"(start));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(x) : "j"(x), "j"(y));
    __asm__("sqc2 %1, %0" : "=m"(start) : "j"(x));
    if (func_003D4068(&start, &center, flags | 2, ignore, 0)) {
        *out = D_00227660;
        return 1;
    }
    *out = center;
    return 0;
}
/* localdecomp:end func_003C4158 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003C4240);
