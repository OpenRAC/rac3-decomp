#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern s32 D_0037FA44[];
typedef struct {
    char pad_0[0x74];
    s32 field_74;      
    s32 field_78;       
} TargetStruct_0037BA20;
extern TargetStruct_0037BA20 D_0037F9D0;
extern s32 D_0037FA44[];
extern s8 D_001D8BF0[1];
typedef struct { u8 pad[0xC]; u8 *buf[4]; } S_3B5CA0;
extern S_3B5CA0 D_0037F9D0_003BB538[];
extern u8 D_002D0040[];
extern void func_0038CF58();
typedef struct { u32 a; u32 b; } E_3B5D10;
extern E_3B5D10 D_001DA1B0_003BB5A8[1];
extern u8 D_001D5BDC;
extern u8 D_00280FC0[];
extern void *D_001DA1B0[];
extern u32 D_001DA1B4[];
extern s32 func_003BB8E8(s32);
extern void func_0038CF58();
typedef struct { s32 id; s32 fl; } E_3B5F88;
typedef struct { u8 pad[4]; s16 f4; } S_3B5F88;
extern E_3B5F88 D_001DA1B0_003BB820[1];
extern s32 D_001DA1B4_003BB820[2];
extern s32 D_001DA1B4_003B5F88b[2];
extern S_3B5F88 D_1CCFD0_003BB820[];
extern void func_003A2958();
extern s32 D_001DA1B0_003BB8E8[];
extern s32 D_001DA1B4_003BB8E8[];
extern f32 D_001D8C2C;
extern s32 func_0038DFB8(f32, s32, s32);
extern s32 func_003E8128(s32, s32);
extern f32 D_001D8C30;
extern f32 D_001D8C2C;
typedef struct { s32 f0; s32 f4; } E_3B61A0;
extern E_3B61A0 D_0037FA58[];
extern s32 D_0037FA64[];
extern char D_001D8C40[];
extern char D_001D8C48[];
extern s32 func_003823D0();
extern s32 func_11B2E8();
extern u8 D_001D8CB0;
extern s32 D_001D8CEC;
extern s32 D_001D8CE8;
extern void func_13BC30(s32, void *, unsigned long);
extern void func_003A58F0();
extern void func_11F0A0();
extern s32 D_001D8CE0_003BBC00;
extern s32 D_001DA1F0_003BBC00[1];
extern s32 D_001DA218_003BBC00[1];
extern s32 D_001DA240_003BBC00[1];
extern void func_13CA20();
extern void func_13CA28();
extern s32 func_13B620_003BBC00();
extern s32 func_13C0B8(s32, s32, s32, s32, s32, s32, void *, long);
extern void func_003BBBF0();
extern int D_001D8CE0_003BBCA8;
extern int D_001DA218[];
extern int D_001DA240[];
extern s32 func_13C230(int, int, int);
extern void func_0013CA20(void);
extern s32 func_0013BF00(s32);
extern void func_0013CA28(void);
extern s32 func_0013B620(void);
extern s32 func_0013BED0(void);
extern u32 D_001D8CE0;
extern s32 D_001DA1F4[];
extern s32 D_001D4B4C[];
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x90]; s32 tbl[1]; } B_3B6F28;
extern B_3B6F28 *D_00227598_003BC7C0[];
typedef struct { s32 a[1]; } A_3B6F28;
extern s32 D_001DA218_003BC7C0[2];
extern s32 D_001DA240_003BC7C0[2];
extern s32 D_001DA1F0_003BC7C0[2];
typedef struct { u8 pad[0xA4]; u32 fA4; } S_1A30B0_3B6F28;
extern S_1A30B0_3B6F28 D_001A30B0;
extern void func_003BBB80();
extern void func_11F0A0();
extern s32 func_13BED0();
typedef struct { u8 p0[0xC]; s32 fC; } P_3B70A8;
extern P_3B70A8 *D_00227598[];
extern s32 D_0037FFE8[];
extern void func_11F0A0();
extern unsigned long func_0039B088(s32);
typedef struct { s32 off; s32 sz; } E_3B71B8;
typedef struct { u8 pad0[0x68]; s32 f68; s32 f6C; u8 pad70[0x20]; s32 f90[0x44]; } S_225780_3B71B8;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } H_3B71B8;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 *f14; H_3B71B8 *f18; } S_227600_3B71B8;
extern S_225780_3B71B8 D_00225700_003BCA50;
extern S_227600_3B71B8 D_00227580;
extern s32 D_001DA058;
extern void func_0038CF58();
extern void func_003C2C38(s32 p);
typedef struct { u8 p0[0x44]; s16 n; u8 p1[0x15A]; void *slot[1]; } S_B7288;
typedef struct { u8 p0[0xC]; u8 c; u8 p1[0x3B]; s32 q[1]; } I_B7288;
typedef struct { u8 p0[0x24]; I_B7288 *in; } O_B7288;
extern S_B7288 D_00225700;
extern void func_003865D0(void);
extern void func_003C3178(void);
extern void func_00388348(void);
extern void func_003BCC10(void);
extern void func_00392AC8(void);
extern s32 D_001D9D1C;
extern void (*D_001D8CC0)(void);
typedef struct { u8 p0[0x15C]; s32 f15C; s32 f160; s32 f164; } S_142430_3B7378;
extern S_142430_3B7378 D_142430_003BCC10;
extern s32 D_001D99A4;
extern s32 D_001D4BC4;
extern s32 D_001D9BC8;
extern f32 D_001D8CF0;
extern void func_00389620(s32);
extern void func_003A97F8(s32, unsigned long);
extern long func_00389978(s32);
extern void func_0038B8B0(s32, s32, s32, s32, s32, s32, s32, s32, long, long);
extern void func_00397A18(f32, f32, f32, f32, f32, s32, s32, long);
extern void func_00389750(void);
extern void func_0038B200(s32, s32, s32, s32);
typedef struct { u8 pad[0x22]; u16 f22; } S_16C580c;
extern S_16C580c D_16C580_003BCE00;
extern s32 (*D_001D8CB8)();
extern s32 D_001D8CD4;
extern void (*D_001D8CBC)(s32);
extern s32 D_001D5B94;
extern s32 D_001D9D00;
extern void func_003CD410();
extern void func_003CD708();
extern s32 D_001D9348;
extern s32 D_001D9364;
extern s32 D_001D9C10;
extern s32 D_001D9C08;
extern s32 D_001D9C0C;
extern s32 D_001A1ED0_3BCDD8[];
extern u8 D_00100AE0[];
extern u8 D_002FDC00[];
extern void func_003A97F8(s32, unsigned long);
extern void func_003BD108();
extern void func_003877A0();
extern void func_003865D0();
extern void func_003CF4A8();
extern void func_003AA028(s32);
extern void func_003A9A90();
extern void func_00389620(s32);
extern void func_0038A208();
extern void func_00389750();
extern void func_003A9A30();
extern void func_003C3C18();
extern void func_0038A190();
extern void func_11F0A0(s32);
extern void func_003CD790();
extern void func_003A9348();
extern void func_003A96A8(s32);
extern void func_003D0538();
extern void func_003CF408();
extern void func_003C3568();
extern void func_0038A348();
extern void func_003868A0(s32);
extern void func_003D8978_003BCEB0(s32);
extern void func_003D89F8();
extern void func_003D9618_003BCEB0(s32);
extern void func_003CE608(void);
extern void func_003CE568(void);
extern void func_003CE678(void);
extern void func_003A97F8(s32, unsigned long);
extern s32 D_001A1ED8[];
typedef struct { u8 p0[0x18]; s16 f18; u8 p1A[0x142]; s32 f15C; s32 f160; s32 f164; u8 p168[0x14]; s32 f17C; } S_142430_3B78C8;
typedef struct { u8 p0[7]; u8 f7; u8 p8[8]; } S_1CCFD0_3B78C8;
typedef struct { u8 p0[0x10]; u32 f10; } S_2276C0_3B78C8;
typedef struct { u8 p0[0x90]; s32 f90[6]; } S_1A30B0_3B78C8;
extern s32 D_001D5B94;
extern s32 D_001D9D2C;
extern s32 D_001D4CEC;
extern s32 D_001D545C;
extern s32 D_001D9D04;
extern u8 D_00227480[];
extern S_2276C0_3B78C8 D_00227640;
extern S_1A30B0_3B78C8 D_1A30B0;
extern S_142430_3B78C8 D_142430;
extern S_1CCFD0_3B78C8 D_1CCFD0;
extern void func_0038CF58();
extern void func_003C3140();
extern void func_11F0A0();
extern s32 func_13CF80(s32, s32, s32, s32, s32);
extern void func_13CA28(void);
extern void func_003A5830(void);
extern void func_003A2028(void);
extern s32 func_13BF00(s32);
extern s32 func_13BED0(void);
extern void func_0039C7F0(void);
extern void func_0039B1C0(void);
extern s32 func_13CF40(s32);
extern s32 func_003A2B50(s32);
extern void func_0038A618(s32);
extern s32 func_0039A530(void);
extern s32 func_13CDF0(s32);
extern void func_003A9E88(void);
extern u8 D_001D5571;
s32 func_003A7A18_003BD338(s32);
extern s32 D_001D9D04;
typedef struct { u8 pad0[0x7]; s8 f7; } S_001CCFD0_003B7AA0_003B7AA0;
extern S_001CCFD0_003B7AA0_003B7AA0 D_001CCFD0[];
typedef struct { u8 p0[0x15C]; s32 f15C; s32 f160; s32 f164; } S_142430_3B7EB0;
typedef struct { u8 p0[7]; u8 f7; } S_1CCFD0_3B7EB0;
extern u8 D_001D8CD1;
extern s32 D_001DA1F0;
extern void (*D_001D8CC4)(void);
extern S_142430_3B7EB0 D_142430_003BD748;
extern S_1CCFD0_3B7EB0 D_1CCFD0_003BD748;
extern void func_11F0A0();
extern void func_0039C7F0(void);
extern void func_0039B1C0(void);
extern s32 func_0039A5C0(void);
extern s32 func_13BF00(s32);
extern s32 func_13BED0(void);
extern void func_003A9E88(void);
extern void func_003882D0(void);
extern u8 D_001D5BDC;
extern s32 D_001D9D04;
extern u8 D_001D8CD0;
extern u8 D_001D8CD1;
extern s32 D_001D9D54;
extern s32 D_001D9BC8;
extern s32 D_001D6E90;
extern s32 D_001D4B48;
extern u8 D_001D8CF4;
extern f32 D_001D8CF0;
extern s32 func_0039F008(s32, s32);
extern void func_003BD160(void);
extern s32 func_003BD3E8(void);
extern void func_003882D0(void);
extern void func_003A3F70(void);
extern s32 func_003BCE00(s32);
extern void func_003875F8(void);
extern void func_003BCBB8(void);
extern void func_0039C7F0(void);
extern void func_0039B1C0(void);
extern void func_003A96A8(s32);
extern s32 func_0039A5C0(void);
extern void func_003A9588(void);
extern void func_003A9508(void);
extern void func_003927B0(void);
extern void func_003BE5B8(void);
extern void func_00392B28(s32);
extern void func_00392698(void);
extern void func_00392730(s32);
extern void func_0038A618(s32);
extern void func_003BD748(void);
typedef int u128_3B8168 __attribute__((mode(TI)));
typedef struct { u8 p0[0x38]; s32 idx; u8 p1[0x28]; u8 *tab; } S_3B8168;
extern S_3B8168 D_00225700_003BDA00;
extern f32 D_002259B0[];
typedef struct { u8 p0[0x140]; u128_3B8168 q; u8 p1[0x10]; f32 m[3][4]; } D_3BDA00;
extern u8 D_002222C0[];
extern void func_003877A0();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
extern u8 D_001DA2A0[];
extern s32 D_001DA2B0[];
extern f32 D_001DA2B4[];
extern f32 D_001DA2B8[];
typedef int u128_3B8440 __attribute__((mode(TI)));
extern s32 D_001DA2A0_003BDCF0[2];
extern f32 D_001DA2BC;
extern s32 D_001DA2B0_003BDCF0;
extern f32 D_001DA2B4_003BDCF0;
extern f32 D_001DA2B8_003BDCF0;
extern void func_003C3310_003BDCF0(void *, s32, void *);
extern void func_0038DE98(f32, f32);
extern f32 func_0038D490(f32);
extern void func_0038A140(void (*)(), s32);
extern void func_003BDB18(void);

/* localdecomp:start func_003BDE10 */
/* PROVISIONAL, VU0 j-constraint form. */
typedef int Q_3B8560 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B8560;
typedef struct { u8 p0[0xC]; u8 c; } I_3B8560;
typedef struct {
    u8 p0[0x10];
    V4_3B8560 v10;
    u8 p20[0x4];
    I_3B8560 *f24;
    u8 p28[0xA];
    s16 f32;
    u8 p34[0xC];
    u8 f40, f41, f42, f43;
    f32 f44;
    u8 p48[0x19];
    u8 f61, f62;
    u8 p63[0x5];
    u8 *f68;
    u8 p6C[0x3E];
    s16 fAA;
} O_3B8560;
typedef struct { u8 p0[0x38]; s32 f38; u8 p3C[0x8]; s16 n; u8 p46[0x15A]; O_3B8560 *slot[1]; } S_3B8560;
extern S_3B8560 D_00225700_003BDE10;
extern void func_0038D200(f32 *, void *, f32);
extern void func_003C2D68();
extern void func_003C7FF0();
extern void func_003BDCF0(u8 *);
/* Poses every moby in the scene for the current scene frame. Positions come from a per-moby key
   list in its pvars at half the frame rate, blending halfway on odd frames; the animation frames
   are set to match, and mobys of certain classes also get the engine glow. */
void func_003BDE10(void) {
    s32 i;
    for (i = 0; i < D_00225700_003BDE10.n; i++) {
        V4_3B8560 a, b;
        Q_3B8560 x, y, r;
        O_3B8560 *moby = D_00225700_003BDE10.slot[i];
        s32 frame = D_00225700_003BDE10.f38;
        s32 key = frame >> 1;
        u8 *keys = moby->f68;
        s32 class_id;
        moby->f44 = (f32)(frame & 1) * 0.5f;
        func_0038D200(&a.x, keys + key * 16, 1.0f - moby->f44);
        func_0038D200(&b.x, keys + (key + 1) * 16, moby->f44);
        __asm__("lqc2 %0, %1" : "=j"(x) : "m"(*(Q_3B8560 *)&a));
        __asm__("lqc2 %0, %1" : "=j"(y) : "m"(*(Q_3B8560 *)&b));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(r) : "j"(x), "j"(y));
        __asm__("sqc2 %1, %0" : "=m"(moby->v10) : "j"(r));
        moby->f42 = moby->f24->c - 1;
        moby->f43 = moby->f24->c - 1;
        moby->f40 = key;
        moby->f41 = key + 1;
        func_003C2D68(moby);
        moby->f62 = 0xFF;
        moby->f61 = 0xFF;
        moby->f32 = 0x1FF;
        func_003C7FF0(moby);
        moby->f42 = moby->f24->c - 1;
        moby->f43 = moby->f24->c - 1;
        class_id = moby->fAA;
        if (class_id == 10 || class_id == 0x19C9 || class_id == 0x1159 || class_id == 0x57 || class_id == 0x259 || class_id == 0x1F6B) {
            func_003BDCF0((u8 *)moby);
        }
    }
}
/* localdecomp:end func_003BDE10 */

/* US draft of func_003BDFB0 (rac3-uya-decomp func_003BDEC0, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_003BDFB0 */
extern void func_0039AA70(s32);
extern void func_003BBC00(s32);
extern s32 func_003BDA00(void);
extern void func_003BDE10(void);
extern s32 D_001D8CDC;
extern s32 D_0016C5E4[];
typedef struct { u8 pad0[0x34]; s32 f34; s32 f38; s32 f3C; s16 f40; } S_003B8700;
extern S_003B8700 D_00225700_003BDFB0[];
/* Advances the current scene by one frame, starting its sound on the first frame and updating
   the camera and mobys. Returns 1, and counts the scene as finished, once the frame counter has
   passed the scene's length; from frame 0x50 it also loads the next set through func_0039AA70
   every frame. */
s32 func_003BDFB0(void) {
    S_003B8700 *scene = D_00225700_003BDFB0;
    s32 frame;
    s32 next_set;
    s32 finished;

    finished = 0;
        scene->f38 = scene->f38 + 1;
        frame = scene->f34 + 1;
        scene->f34 = frame;
    if (frame == 1) {
        func_003BBC00(D_0016C5E4[0]);
    }
    if (scene->f40 >= scene->f34) {
        if (scene->f38 >= 0x50) {
            next_set = scene->f3C + 1;
            scene->f3C = next_set;
            func_0039AA70(next_set);
        }
        func_003BDA00();
        func_003BDE10();
    } else {
        finished = 1;
        D_001D8CDC = D_001D8CDC + 1;
    }
    return finished;
}
/* localdecomp:end func_003BDFB0 */
