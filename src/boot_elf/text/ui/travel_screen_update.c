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
/* localdecomp:start func_003BF2B8 */
__asm__(".extern D_001DA2D4_003BF2B8, 16");
typedef struct { u8 pad[4]; u8 b4; } S_003BF2B8;
__asm__(".extern D_001DA2FC_003BF2B8, 16");
extern S_003BF2B8 D_001DA2FC_003BF2B8;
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
/* Per-frame update of a front-end screen that plays background scenes: advances the current
   scene and, when it ends, removes its mobys and starts a random next one, or the closing scene
   chosen by D_001DA2D0 if the caller asked to leave. Then sets the screen fade, 12 frames at
   each end of the scene. */
void func_003BF2B8(s32 leave_requested) {
    s32 next_scene;
    if (D_001DA2D4_003BF2B8 != 0) {
        func_003BCB20();
        if (func_003BE2C8() == 1) {
            func_003BE520();
        }
        if (func_003BE2C8() > 0 && func_003BE2D0() != 0) {
            func_003BBD20();
        }
        if (D_001DA2FC_003BF2B8.b4 == 0) {
            next_scene = 0;
            if (func_003BE2C8() > 0 && leave_requested != 0) {
                switch (D_001DA2D0) {
                case 0:
                    next_scene = D_001D8D28;
                    break;
                case 1:
                    next_scene = D_001D8D40;
                    break;
                }
                D_001DA2FC_003BF2B8.b4 = 1;
            } else {
                next_scene = func_003BE0F0();
            }
            func_003BE218(next_scene);
            func_003BE6C0(func_003BE8E0);
            func_003BE2F8();
            func_003882D0();
        }
    }
    {
        S_3B9A08 *g = &D_00225700_003BF2B8;
        func_003BE318(g->f34, g->h40, 0xC, 0xC);
    }
}
/* localdecomp:end func_003BF2B8 */

/* localdecomp:start func_003BF3E8 */
extern void func_003BE2F8();
extern void func_003BCB20();
 
/* Leaves a front-end screen: resets the state cleared by func_003BE2F8 and removes the scene's
   mobys. */
void func_003BF3E8(void) {
    func_003BE2F8();
    func_003BCB20();
}
/* localdecomp:end func_003BF3E8 */

/* localdecomp:start func_003BF410 */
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
__asm__(".extern D_001DA310, 16");
__asm__(".extern D_001DA311, 16");
__asm__(".extern D_001D8DF4, 16");
/* Enters a front-end screen: loads its four scenes (the first is the closing one, the other
   three are picked at random), starts one and installs the streak particle update. Returns 1. */
/* Inline-asm form (same as the frontbin twin at 0x3B9B60): retail sets $a0 before the two byte stores and
 * $a1 in the jal delay slot; no plain-C form found keeps $a1 after the stores (sched1 issues both argument
 * moves first). The $a0/$a1 pins and the empty memory barrier reproduce it. Mode S (frontbin's N-mode
 * constant-address workaround is not needed here). */
s32 func_003BF410(void) {
    register s32 first __asm__("$4") = 0;
    D_001DA310 = 0;
    D_001DA311 = 0;
    __asm__ volatile("" : : : "memory");
    {
        register s32 second __asm__("$5") = 0;
        func_003BBDC0(first, second);
    }
    func_003BC7C0(4, &D_001D8DF0);
    func_003BE068(3, &D_001D8DF4, D_001D8DF0);
    func_003BE1D8(func_003BE0F0());
    D_002FCC40[0] = func_003BF658;
    func_003BE6C0(func_003BF498);
    func_003BE5B0(1);
    return 1;
}
/* localdecomp:end func_003BF410 */
