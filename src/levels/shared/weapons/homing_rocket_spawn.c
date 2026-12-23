#include "common.h"

typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; void *w68; } M_3D5548;
typedef struct {
    void (*fn0)(void *);
} Iface;
typedef struct {
    char pad0[0x30];
    int timer;
    char pad34[0x3E - 0x34];
    unsigned char b62;
    char pad3F[0x40 - 0x3F];
    float f64;
} Vars;
typedef struct {
    char pad0[0x30];
    unsigned char b48;
    char pad31[0x32 - 0x31];
    short h50;
} Obj;

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L12_003D50C8 */
/* PAL port of the NTSC-U match src/us/levels/func_L12_003D3430.c */


extern s32 D_001A65C0[];
extern u8 *func_003C24B0(s32, s32);
extern f32 func_0038CED8(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CEA8(void *);
extern void func_0038D308(void *, void *);
extern void func_L01_004450F0(Obj *, int, int);
extern void func_003C7C38(void *);

/* Spawns a homing rocket (class 0x1C17) owned by owner, aimed at target from pos with the given
   velocity and damage, and returns it, or 0 if no moby could be spawned. Its lifetime is 350
   frames when D_001A65C0 is set, else 133. */
u8 *func_L12_003D50C8(u8 *owner, u8 *target, u8 *pos, u8 *velocity, f32 damage) {
    u8 *moby;
    u8 *pvars;

    moby = func_003C24B0(0x1C17, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        *(u8 **)(moby + 0xB8) = owner;
        *(u8 **)(pvars + 0x28) = target;
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x40;
        moby[0x31] = 1;
        *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * 0.75f;
        *(u128_t *)(moby + 0x10) = *(u128_t *)pos;
        *(f32 *)(moby + 0xF4) = -func_0038D160(func_0038CED8(velocity), *(f32 *)(velocity + 8));
        *(f32 *)(moby + 0xF8) = func_0038D160(*(f32 *)velocity, *(f32 *)(velocity + 4));
        func_0038D308(moby + 0xC0, moby + 0xF0);
        *(u128_t *)pvars = *(u128_t *)velocity;
        *(f32 *)(pvars + 0x38) = func_0038CEA8(velocity);
        *(f32 *)(pvars + 0x20) = damage;
        if (D_001A65C0[0] != 0) {
            *(s32 *)(pvars + 0x24) = 350;
        } else {
            *(s32 *)(pvars + 0x24) = 133;
        }
        *(s32 *)(pvars + 0x2C) = 0;
        *(s32 *)(pvars + 0x3C) = -1;
        func_L01_004450F0(moby, 1, -1);
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L12_003D50C8 */
