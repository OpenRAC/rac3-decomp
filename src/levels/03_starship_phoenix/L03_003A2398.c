#include "common.h"

/* declared by functions of L03_003A2328.c, which this file was cut from */
void func_L01_004450F0(s32, s32, s32);

/* localdecomp:start func_L03_003A2398 */
/* localdecomp:start func_L03_003A2398 */
typedef struct T_003A2398 {
    char pad0[0x35C];
    void *owner;
    s32 flag;
    char pad1[0x25C0 - 0x364];
    char *cur;
} T_003A2398;
extern T_003A2398 D_001A4BE0_003A2398;
extern s32 D_L03_002A1420[];
extern s32 D_L03_002D09B0[];
extern s32 D_001A71A0[];
extern s32 D_001DF99C_sda;
extern s32 D_001DE3F0_sda; __asm__(".extern D_001DE3F0_sda, 4");
extern char *D_001D52FC;
extern u8 D_00142765[];
extern u32 D_00142C1C[];

extern s32 func_0038CB00(void *);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L02_003BAAB0(void *, void *);
extern s32 func_L01_004BA800(void);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_0039EF28(void);
extern void func_L01_00456230(void *, s32);
extern void func_003A52A0(s32, s32, void *);
extern f32 func_00382538(void);
extern void func_L01_00511A40(void *, s32, f32);
extern void func_L01_00446780(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void func_L03_003A2BB8(void *);
extern void func_L03_003A2A10(s32);
extern void func_L03_003A2790(void *, void *);
extern s32 func_L01_00511A98(void);
extern void func_L01_005003D0(s32, s32);
extern void func_L03_003A1B70(void *, int);
extern s32 func_L01_004AAC98(s32, s32, s32, s32);

/* Update for a teleporter pad, its color pulsing. The hero stands on it and confirms the prompt;
   spark rings and a fade dissolve him, then he is moved to the linked exit moby. A missing
   progress flag instead has the pad activate another moby. */
void func_L03_003A2398(char *moby) {
    char *pvars = *(char **)(moby + 0x68);
    f32 pulse;
    if (func_0038CB00(pvars + 0x24) != 0) {
        *(s16 *)(pvars + 0x24) = 50;
    }
    pulse = func_0038D0B0((f32)*(s16 *)(pvars + 0x24) * 6.2831855f / 50.0f);
    *(s32 *)(moby + 0x78) = func_0038DBD8(0x80B0B0B0, 0x80505050, pulse * 0.5f + 0.5f);
    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        func_L02_003BAAB0((void *)D_001A71A0[0], D_L03_002A1420);
        func_L01_004450F0((s32)moby, 2, -1);
        break;
    case 1:
        break;
    case 2:
        if (D_001A4BE0_003A2398.flag != 0 && D_001A4BE0_003A2398.owner == moby) {
            if (func_L01_004BA800() == 0) {
                func_L01_004450F0((s32)moby, 3, -1);
            }
        }
        break;
    case 3:
        func_L01_00452560(0, 12, 0xA27, 1, 0, 0, 0);
        if (D_001A4BE0_003A2398.flag == 0 || D_001A4BE0_003A2398.owner != moby) {
            func_L01_004450F0((s32)moby, 2, -1);
        }
        if (D_L03_002D09B0[0] == 12) {
            char *pad_input = D_001D52FC;
            if (*(s32 *)(pad_input + 0x1A4) & 0x10) {
                D_00142765[0] = 1;
                func_0039EF28();
                if ((D_00142C1C[0] & 0x40000000) == 0) {
                    char *linked_moby = (char *)D_001DF99C_sda + (*(s32 *)(pvars + 8) << 8);
                    func_L01_00456230(linked_moby, 1);
                    *(u8 *)(linked_moby + 0x30) = 0xFF;
                    (*(void (**)(char *))(linked_moby + 0x64))(linked_moby);
                    func_L01_004450F0((s32)moby, 2, -1);
                } else {
                    f32 angle;
                    f32 full = 1.0f;
                    func_003A52A0(0, 0, moby);
                    *(u16 *)(D_001A4BE0_003A2398.cur + 0x34) |= 0x2000;
                    angle = func_00382538();
                    *(f32 *)(pvars + 0x18) = angle;
                    *(f32 *)(pvars + 0x14) = 0.03490658849f;
                    *(f32 *)(pvars + 0x1C) = 0.8f;
                    *(f32 *)(pvars + 0x20) = 0.8f;
                    *(f32 *)(pvars + 0xC) = full;
                    *(f32 *)(pvars + 0x10) = 0.3f;
                    func_L01_00511A40(moby + 0x10, 0, *(f32 *)(moby + 0xF8));
                    func_L01_00446780((u8 *)moby, (u8 *)moby + 0x10, 0x10000, 0, 1, 0, 1.5f, 20.0f, full);
                    func_L01_004450F0((s32)moby, 4, -1);
                }
            }
        }
        break;
    case 4:
        func_L03_003A2BB8(moby);
        func_L03_003A2A10(-1);
        func_L03_003A2790(moby, &D_001DE3F0_sda);
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(char **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(char **)(moby + 0x24) + 0x10);
        if (func_L01_00511A98() == 2) {
            func_L01_005003D0(0x74, 1);
            func_L01_004450F0((s32)moby, 5, -1);
        }
        break;
    case 5: {
        char *hero_moby;
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(*(char **)(moby + 0x24) + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(char **)(moby + 0x24) + 0x10);
        hero_moby = D_001A4BE0_003A2398.cur;
        if ((u8)hero_moby[0x23] >= 0xD) {
            func_L03_003A2A10(-1);
            func_L03_003A2790(moby, &D_001DE3F0_sda);
            func_L03_003A2BB8(moby);
        } else {
            char *exit_moby;
            *((u8 *)&D_001A4BE0_003A2398 + 0x25E5) = 1;
            exit_moby = (char *)D_001DF99C_sda + (*(s32 *)pvars << 8);
            func_L03_003A1B70(exit_moby, 1);
            func_L01_004AAC98(1, 0, (s32)exit_moby, 0x19CD);
            func_L01_004450F0((s32)moby, 2, -1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L03_003A2398 */
/* localdecomp:end func_L03_003A2398 */
/* localdecomp:end func_L03_003A2398 */
/* localdecomp:end func_L03_003A2398 */

/* localdecomp:start func_L03_003A2790 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003A2790;
typedef struct { u8 pad[0x68]; f32 *p68; } S_003A2790;
typedef struct { u8 pad[0xE0]; V4_003A2790 v; } A_003A2790;
typedef struct { u8 pad0[0x25C0]; void *q; } H_003A2790;
typedef struct { u8 pad[0xD4]; u8 *p; } G_003A2790;
extern H_003A2790 D_001A4BE0_003A2790;
extern G_003A2790 D_L03_0021F298_003A2790;
extern u8 D_L03_002A1420_003A2790[];
__asm__(".extern D_001A4BE0_003A2790, 16");
__asm__(".extern D_L03_0021F298_003A2790, 16");
__asm__(".extern D_L03_002A1420_003A2790, 16");
void func_L02_003BAFA0(f32, void *, void *, void *, s32);
void func_0038CF68(V4_003A2790 *, V4_003A2790 *, f32);
f32 func_L01_00443A18(f32, f32);
f32 func_003824E0(f32, f32);
s32 func_00382498(s32, s32);
u8 *func_L01_004713C8(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);

/* Emits 24 rising sparks in two colors from random points on the hero's body; the strength at
   pvars+0x10 ramps up to 1. */
void func_L03_003A2790(void *moby_ptr, void *colors_ptr) {
    A_003A2790 *moby = moby_ptr;
    s32 *colors = colors_ptr;
    char point[0x10];
    V4_003A2790 velocity;
    f32 *pvars = *(f32 **)((u8 *)moby + 0x68);
    s32 i;
    for (i = 0; i < 24; i++) {
        s32 spin;
        f32 size;
        u8 *particle;
        func_L02_003BAFA0(0.0f, D_001A4BE0_003A2790.q, D_L03_002A1420_003A2790, point, 0);
        velocity = moby->v;
        func_0038CF68(&velocity, &velocity, pvars[4] * 0.040000003f);
        spin = (s32)func_L01_00443A18(2.0f, 5.0f);
        size = func_003824E0(0.05f, 0.1f);
        particle = func_L01_004713C8(point, &velocity, (s32)((f32)((func_00382498(20, 25) * 5 + 2) / 6) * pvars[4]), colors[0], spin, 0x7F, 0x7F, size * 210000.0f, 2100.0f, -0.0012f, 1);
        spin = -(spin * 2);
        particle = func_L01_004713C8(point, &velocity, (s32)((f32)((func_00382498(20, 25) * 5 + 2) / 6) * pvars[4]), colors[1], spin, 0x30, 0x30, (size *= 4.0f) * 210000.0f, 4200.0f, -0.0012f, 0);
        if (particle) particle[2] = *D_L03_0021F298_003A2790.p;
    }
    pvars[4] = pvars[4] + 0.035000004f;
    if (pvars[4] > 1.0f) pvars[4] = 1.0f;
}
/* localdecomp:end func_L03_003A2790 */
