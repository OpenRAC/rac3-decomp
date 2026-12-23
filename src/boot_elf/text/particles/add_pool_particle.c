#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
typedef int u128_t __attribute__((mode(TI)));
/* --- end of declarations from other files --- */

/* declarations of 3BE710.c's earlier functions (tools/port_from_us.py) */
extern s32 D_001DA2D0_003BE800;
extern u8 D_001DA2D4_003BE800;
extern s32 D_001DA2D8_003BE800;
extern s32 D_001DA2DC_003BE800;
extern s32 D_001D8D28_003BE800;
extern s32 D_001D8D40_003BE800;
extern u8 D_001D8D2C_003BE800[8];
extern u8 D_001D8D44_003BE800[8];
extern s32 D_002FCDC4[];
extern void func_003BBDC0(s32, s32);
extern void func_003BC7C0();
extern void func_003BE068(s32, s32 *, s32);
extern s32 func_003BE0F0();
extern void func_003BE1D8();
extern void func_003BE6C0();
extern void func_003BE8E0();
extern void func_003BE948();
extern s32 func_003BE940();
extern void func_003BF130();
typedef int Q_3B9098 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9098;
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; } Sub_3B9098;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    u8 hA[2];
    f32 fC;
    V4_3B9098 v10;
    Sub_3B9098 s20;
} S_3B9098;
extern s32 func_0038CEE0(void *);
extern void func_003CD608(s32);
typedef int u128_3B9160 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, fC, f10;
    u8 b14, b15;
    u8 pad16[6];
    void *f1C;
} Q_3B9160;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_3B9160 v10;
    Q_3B9160 q;
} P_3B9160;
extern void *func_003CD4C0(s32);
extern s32 func_00382848(s32);
extern u8 *D_002FCF20[];
extern void func_003BE948();
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; u8 pad16[6]; void *f1C; } Sub_3B9160;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u16 hA;
    f32 fC;
    Q_3B9160 q10;
    Sub_3B9160 s20;
} S_3B9160;
typedef int Q_3B92B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B92B8;
extern void func_0038D348(s32, s32, f32);
extern void func_0038D270(void *, void *, void *);
extern f32 func_0038D288(void *);
extern void func_0038D218(void *, void *, f32);
extern f32 func_0038D478(f32);
extern s32 func_00382848();
extern f32 func_003828C0(f32, f32);
extern S_3B9160 *func_003BEA10(Q_3B9160 *, f32 *, s32, s32, s32, s32, s32, f32, f32, f32);
extern void func_003BF168();
extern void func_0038A2F8();
extern void func_003BEFE0(void *);
typedef struct { u8 b[8]; } V8_3B98B8;
typedef struct { u128_t q[4]; } M4_3B98B8;
extern V8_3B98B8 D_001D8D80[];
extern M4_3B98B8 D_001D8D90[];
extern u8 D_001D8DD0;
extern s32 D_001D9348;
extern void func_003C33A0();
extern void func_003D9808();
extern void func_003D3158();
extern u8 D_001DA2D4[];
extern u8 D_001DA300[];
extern s32 D_001D9364[];
u8 func_003BDFB0(void);
extern u8 D_001DA2D4_003BF2B8;
extern volatile u8 D_001DA300_003BF2B8;
extern s32 D_001DA2D0;
extern s32 D_001D8D28;
extern s32 D_001D8D40;
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 h40; } S_3B9A08;
extern S_3B9A08 D_00225700_003BF2B8;
extern void func_003BCB20();
extern s32 func_003BE2C8();
extern s32 func_003BE2D0();
extern void func_003BE520();
extern void func_003BBD20();
extern s32 func_003BE0F0();
extern void func_003BE218();
extern void func_003BE6C0();
extern void func_003BE2F8();
extern void func_003882D0();
extern void func_003BE8E0();
extern void func_003BE318();
extern void func_003BE2F8();
extern void func_003BCB20();
extern u8 D_001DA310;
extern u8 D_001DA311;
extern s32 D_001D8DF0;
extern s32 D_001D8DF4;
extern void *D_002FCC40[];
extern void func_003BBDC0(s32, s32);
extern void func_003BC7C0();
extern void func_003BE068(s32, s32 *, s32);
extern s32 func_003BE0F0(void);
extern void func_003BE1D8(s32);
extern void func_003BF658();
extern void func_003BF498();
extern void func_003BE6C0(void *);
extern void func_003BE5B0(s32);
typedef struct { u8 pad[0x34]; u16 h34; u8 pad2[0x74]; s16 hAA; } S_3B9BE8;
extern s32 D_001D4B60[];
extern u8 func_00381BC0(void);
typedef int Q_3B9C50 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9C50;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u8 padA[2];
    s32 wC;
    Q_3B9C50 q10;
    V4_3B9C50 v20;
    Q_3B9C50 q30;
} S_3B9C50;
typedef struct { u8 pad[4]; u8 b4; } T_3B9C50;
extern f32 D_001D8E00;
extern f32 D_001D8E04;
extern s32 D_001D8E08;
extern s32 D_001D8E0C;
extern s32 D_001D8E10;
extern s32 D_001D8E14;
extern s32 D_001D8E18;
extern s32 D_001D8E1C;
extern f32 D_001D8E20;
extern u8 D_001D8E24;
extern u8 D_001D8E28;
extern T_3B9C50 *D_002FD004[];
extern void *func_003CD4C0(s32);
extern f32 func_003828C0(f32, f32);
extern s32 func_00382878(s32, s32);
extern void func_0038D348(s32, s32, f32);
typedef int Q_3B9DA8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9DA8;
typedef struct {
    u8 pad0[0x10];
    V4_3B9DA8 v10;
    V4_3B9DA8 v20;
    V4_3B9DA8 v30;
} S_3B9DA8;
extern void func_003CD608(s32);
typedef int Q_3B9E98 __attribute__((mode(TI)));
typedef struct { V4_3B9C50 a; V4_3B9C50 b; } E_3B9E98;
extern s32 func_003C2F40_003BF748(void *, s32);
extern S_3B9C50 *func_003BF500(V4_3B9C50 *, V4_3B9C50 *);
extern void func_00382960(V4_3B9C50 *, f32, f32);
extern f32 func_003828C0(f32, f32);
extern void func_0038D1D8(void *, void *, void *, f32);

/* localdecomp:start func_003BF968 */
extern s32 func_003BE2A8(void);
extern void func_003BF748(void *a);
/* Emits the streak particles over a moby unless func_003BE2A8 returns 2 or 3. */
void func_003BF968(void *moby) {
    if (func_003BE2A8() == 2) return;
    if (func_003BE2A8() == 3) return;
    func_003BF748(moby);
}
/* localdecomp:end func_003BF968 */

/* US draft of func_003BF9B8 (rac3-uya-decomp func_003BF8C8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003BF9B8 */
/* The flag pair at 0x1DA310: retail reaches the second byte with `lui` (the assembler's
   expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as
   macros) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The first byte goes through $gp, as the plain D_001DA310. */
extern u8 D_001DA310_003BF9B8[2];
__asm__(".extern D_001DA310_003BF9B8, 16");
typedef struct { u8 p0[0x34]; s32 w34; u8 p38[8]; s16 h40; u8 p42[0x15E]; s32 w1A0; } S_3BA108;
extern S_3BA108 D_00225700_003BF9B8[];
extern u32 D_001DA49C;
extern u32 D_001DA4A0;
extern u8 D_001DA310;
extern s32 D_001D8DF0;
extern void func_003C8190();
extern void func_003BCB20();
extern s32 func_003BE2C8();
extern s32 func_003BE2D0();
extern void func_003BBD20();
extern void func_003BE520();
extern s32 func_003BE0F0();
extern void func_003BE218();
extern void func_003BE6C0();
extern void func_003BE2F8();
extern void func_003882D0();
extern void func_003BF498();
extern void func_003BE318();
extern void func_003BF968();
__asm__(".extern D_001DA49C, 16");
__asm__(".extern D_001DA4A0, 16");
/* Per-frame update of a front-end screen that plays background scenes: updates the mobys,
   advances the scene and moves on to a random or the closing scene when it ends, emits streaks
   from the first scene moby and sets the fade. Returns 1 once a leave request has been taken and
   the scene playing then has ended. */
s32 func_003BF9B8(s32 leave_requested) {
    u32 moby;
    s32 done;
    u8 leaving;
    S_3BA108 *scene;
    done = 0;
    for (moby = D_001DA49C; moby < D_001DA4A0; moby += 0x100) {
        func_003C8190(moby);
    }
    D_001DA310 = func_003BDFB0();
    if (D_001DA310 != 0) {
        func_003BCB20();
        if (func_003BE2C8() == 1) {
            func_003BE520();
        }
        if (func_003BE2C8() > 0 && func_003BE2D0() != 0) {
            func_003BBD20();
        }
        leaving = D_001DA310_003BF9B8[1];
        if (leave_requested != 0) { if (leaving != 0) done = 1; }
        if (leaving == 0) {
            s32 next_scene;
            if (func_003BE2C8() > 0 && leave_requested != 0) {
                next_scene = D_001D8DF0;
                D_001DA310_003BF9B8[1] = 1;
            } else {
                next_scene = func_003BE0F0();
            }
            func_003BE218(next_scene);
            func_003BE6C0(func_003BF498);
            func_003BE2F8();
            func_003882D0();
        }
    }
    scene = D_00225700_003BF9B8;
    if (scene->w1A0 != 0) func_003BF968(scene->w1A0);
    func_003BE318(scene->w34, scene->h40, 12, 12);
    return done;
}
/* localdecomp:end func_003BF9B8 */

/* localdecomp:start func_003BFB30 */
extern void func_003BE2F8();
extern void func_003BCB20();
 
/* Leaves a front-end screen: resets the state cleared by func_003BE2F8 and removes the scene's
   mobys. */
void func_003BFB30(void) {
    func_003BE2F8();
    func_003BCB20();
}
/* localdecomp:end func_003BFB30 */

extern f32 D_001DA340;
extern s32 D_001DA338;
extern u8 D_001DA33C;
extern u8 D_001DA344[2];
extern s32 D_001D8E30;
extern u8 D_001D8E34[];
extern void *D_002FCDA4[];
extern void func_003BBDC0(s32, s32);
extern void func_003BC7C0();
extern s32 func_003BE0F0(void);
extern void func_003BE1D8(s32);
extern void func_003BE6C0(void *);
extern void func_003BFC18();
extern void func_003C0010();
/* localdecomp:start func_003BFB58 */
__asm__(".extern D_001DA340, 16");
__asm__(".extern D_001DA338, 16");
__asm__(".extern D_001DA33C, 16");
__asm__(".extern D_001DA344, 16");
extern f32 D_001DA340;
extern s32 D_001DA338;
extern u8 D_001DA33C;
extern u8 D_001DA344[2];
extern s32 D_001D8E30;
extern u8 D_001D8E34[];
extern void *D_002FCDA4[];
/* Enters the front-end screen with the engine-powered ship: resets its counters, loads its
   scenes, creates the particle pool and installs the glow particle update. Returns 1. */
s32 func_003BFB58(void) {
    extern void func_003BBDC0(s32, s32);
    extern void func_003BC7C0();
    extern void func_003BE068(s32, s32 *, s32);
    extern s32 func_003BE0F0(void);
    extern void func_003BE1D8(s32);
    extern void func_003BE6C0(void *);
    extern void func_003BFC18();
    extern void func_003BFC78(void);
    extern void func_003C0010();
    D_001DA340 = 1.0f;
    D_001DA338 = 0;
    D_001DA33C = 0;
    D_001DA344[0] = 0;
    D_001DA344[1] = 0;
    func_003BBDC0(0, 0);
    func_003BC7C0(4, &D_001D8E30);
    func_003BE068(3, (s32 *)D_001D8E34, D_001D8E30);
    func_003BE1D8(func_003BE0F0());
    func_003BE6C0(func_003BFC18);
    func_003BFC78();
    D_002FCDA4[0] = func_003C0010;
    return 1;
}
/* localdecomp:end func_003BFB58 */

/* localdecomp:start func_003BFC00 */
extern s32 D_0016C5E4[];
/* Returns whether the value at D_0016C5E4 is 1. */
s32 func_003BFC00(void) {
    return D_0016C5E4[0] == 1;
}
/* localdecomp:end func_003BFC00 */

/* US draft of func_003BFC18 (rac3-uya-decomp func_003BFB28, commit 13cf5c5), names moved to PAL addresses
   where known. The US draft's func_003C09D0 is func_003C0AD8 in PAL (the callback stored at p->x64). */


/* localdecomp:start func_003BFC18 */
typedef struct { u8 pad[0x34]; u16 mode_bits; u8 pad2[0x2E]; void *update; u8 pad3[0x42]; s16 class_id; } S_3BA368;
extern void func_003C0AD8();
extern void func_003C0118(S_3BA368 *p);
/* Sets up one moby of a newly started scene: class 0x1E01 (probably a ship) gets its update
   function and engine glows and has mode bit 2 cleared; every other moby has it set. */
void func_003BFC18(S_3BA368 *moby) {
    s32 keep = 0;
    if (moby->class_id == 0x1E01) {
        moby->update = func_003C0AD8;
        func_003C0118(moby);
        keep = 1;
    }
    if (keep) moby->mode_bits &= ~2;
    else moby->mode_bits |= 2;
}
/* localdecomp:end func_003BFC18 */

/* localdecomp:start func_003BFC78 */
extern void func_003A8620(void *);
extern u8 D_0031D130[];
 
/* Initializes the particle pool at D_0031D130. */
void func_003BFC78(void) {
    func_003A8620(D_0031D130);
}
/* localdecomp:end func_003BFC78 */

/* localdecomp:start func_003BFC98 */
extern u8 *D_001D6EEC[];
/* Copies a particle template into the first free slot of the particle pool (350 slots of 0x50
   bytes) and tags it with its owner. Does nothing if there is no pool or no free slot. */
void func_003BFC98(s32 owner, u8 *source) {
    u8 *particle;
    s32 i;
    if (D_001D6EEC[0] == 0) return;
    particle = D_001D6EEC[0];
    i = 0;
    do {
        i++;
        if (*(s32 *)(particle + 0x48) == 0) {
            *(s32 *)(particle + 0x38) = *(s32 *)(source + 0x38);
            *(s32 *)(particle + 0x3C) = *(s32 *)(source + 0x3C);
            *(s32 *)(particle + 0x30) = *(s32 *)(source + 0x30);
            *(s32 *)(particle + 0x44) = *(s32 *)(source + 0x44);
            *(f32 *)(particle + 0x24) = *(f32 *)(source + 0x24);
            *(f32 *)(particle + 0x20) = *(f32 *)(source + 0x20);
            *(f32 *)(particle + 0x28) = *(f32 *)(source + 0x28);
            *(s32 *)(particle + 0x34) = *(s32 *)(source + 0x34);
            *(s32 *)(particle + 0x2C) = *(s32 *)(source + 0x2C);
            *(s32 *)(particle + 0x40) = *(s32 *)(source + 0x40);
            *(s32 *)(particle + 0x4C) = *(s32 *)(source + 0x4C);
            *(u128_t *)(particle + 0) = *(u128_t *)(source + 0);
            *(u128_t *)(particle + 0x10) = *(u128_t *)(source + 0x10);
            *(s32 *)(particle + 0x48) = owner;
            return;
        }
        particle += 0x50;
    } while (i < 0x15E);
}
/* localdecomp:end func_003BFC98 */
