#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} Vec_00349D18;
typedef struct {
    u8 pad[0x68];
    Vec_00349D18 *w68;
} Obj_00349D18;

/* localdecomp:start func_L31_003494B0 */
typedef int u128_003494B0 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Cls_003494B0;

typedef struct {
    u8 pad0[0xA0];
    s32 unkA0;
    u8 padA4[0xB8 - 0xA4];
    s32 unkB8;
    s32 unkBC;
    s32 unkC0;
} Vars_003494B0;

typedef struct {
    u8 pad0[0x10];
    u128_003494B0 pos;
    u8 pad20[0x24 - 0x20];
    Cls_003494B0 *cls;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 unk30;
    u8 pad31;
    s16 unk32;
    u8 pad34[0x68 - 0x34];
    Vars_003494B0 *vars;
} Moby_003494B0;

extern Moby_003494B0 *func_003C24B0(s32, s32);
extern void func_L31_00348FE8(void *, s32);

/* Spawns a vid-comic enemy (class 0x1644, 1.5 times size) at pos with cuboid a1 and returns it,
   or 0 if no moby slot is free. */
Moby_003494B0 *func_L31_003494B0(u128_003494B0 *pos, s32 cuboid) {
    Moby_003494B0 *moby = func_003C24B0(0x1644, 0xD0);
    Vars_003494B0 *vars;

    if (moby == 0) {
        return 0;
    }
    moby->unk30 = 0xFF;
    moby->unk32 = 0x40;
    moby->scale = moby->cls->unk24 * 1.5f;
    vars = moby->vars;
    moby->pos = *pos;
    vars->unkA0 = 3;
    vars->unkC0 = cuboid;
    vars->unkBC = -1;
    vars->unkB8 = 0;
    func_L31_00348FE8(moby, 0);
    return moby;
}
/* localdecomp:end func_L31_003494B0 */

/* localdecomp:start func_L31_00349560 */
typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    s32 unk2C;
    f32 unk30;
    u8 pad34[0x40 - 0x34];
    u8 unk40[4];
    s32 unk44;
} Vars_00349560;

typedef struct {
    u8 pad0[0x10];
    f32 unk10[4];
    u8 unk20;
    u8 pad21[0x48 - 0x21];
    f32 unk48;
    u8 pad4C[0x68 - 0x4C];
    Vars_00349560 *vars;
    u8 pad6C[0xF0 - 0x6C];
    f32 unkF0[4];
} Moby_00349560;

extern s32 D_L31_001DF340 __attribute__((section(".data")));
extern s32 D_L31_001DD0D4;
extern f32 D_L31_001DD098;
__asm__(".extern D_L31_001DD0D4, 4");
__asm__(".extern D_L31_001DD098, 4");
extern void func_L31_00349A18(void);
extern void func_L31_003496E8(void *);
extern void func_L31_00349D18(Obj_00349D18 *o, f32 *out1, f32 *out2, f32 t);
extern void func_L31_00349DD0(void *, f32);
extern void func_L31_003498F8(u8 *);
extern void func_L30_0034DAC0(void *);
extern void func_L31_00349830(s32);
extern void func_L31_00349868(u8 *);

/* Update of a swinging vid-comic hazard: advances its travel cycle, flies along its arc (leaving
   a trail of segments), damages the hero and keeps its glow light. */
void func_L31_00349560(Moby_00349560 *moby) {
    Vars_00349560 *vars = moby->vars;

    if (vars->unk44 != 0) {
        return;
    }
    if (moby->unk20 == 0) {
        func_L31_00349A18();
    }
    func_L31_003496E8(moby);
    switch (moby->unk20) {
    case 1:
        func_L31_00349D18((Obj_00349D18 *)moby, moby->unk10, moby->unkF0,
                          vars->unk28 ? (vars->unk2C ? 1.0f - vars->unk30 : vars->unk30) : vars->unk30);
        if (D_L31_001DF340 % D_L31_001DD0D4 == 0) {
            func_L31_00349DD0(moby, vars->unk28 ? (vars->unk2C ? 1.0f - vars->unk30 : vars->unk30) : vars->unk30);
        }
        func_L31_003498F8((u8 *)moby);
        break;
    case 2:
        if (D_L31_001DF340 % D_L31_001DD0D4 == 0) {
            func_L31_00349DD0(moby, vars->unk28 ? (vars->unk2C ? 1.0f - vars->unk30 : vars->unk30) : vars->unk30);
        }
        func_L31_003498F8((u8 *)moby);
        break;
    case 0x42:
        func_L30_0034DAC0(vars->unk40);
        break;
    }
    func_L31_00349830((s32)moby);
    func_L31_00349868((u8 *)moby);
    moby->unk48 = D_L31_001DD098;
}
/* localdecomp:end func_L31_00349560 */

/* localdecomp:start func_L31_003496E8 */
/* func_L31_003496E8: matches except the two nops retail has before its one div.s
 * (needs `func_L31_003496E8 2` in config/levels/divs_nops.txt). */
typedef int Q_003496E8 __attribute__((mode(TI)));
extern void func_L01_004450F0(void *, s32, s32);

/* Sets the hazard's place in its repeating cycle from the frame counter: fly out, wait, fly
   back, wait. Stores the progress and return flag, switches between moving and waiting states
   and snaps the position when a wait begins. */
void func_L31_003496E8(void *moby) {
    u8 *m = moby;
    u8 *vars = *(u8 **)(m + 0x68);
    s32 travel_frames = *(s32 *)(vars + 0x38);
    s32 wait_frames = *(s32 *)(vars + 0x3C);
    s32 phase = (D_L31_001DF340 + *(s32 *)(vars + 0x34)) % ((travel_frames + wait_frames) * 2);
    if (phase < travel_frames) {
        *(s32 *)(vars + 0x2C) = 0;
        *(f32 *)(vars + 0x30) = (f32)phase / (f32)travel_frames;
        if (m[0x20] != 1) {
            func_L01_004450F0(m, 1, -1);
        }
        return;
    }
    phase -= travel_frames;
    if (phase < wait_frames) {
        *(s32 *)(vars + 0x2C) = 0;
        *(f32 *)(vars + 0x30) = 1.0f;
        if (m[0x20] != 2) {
            *(Q_003496E8 *)(m + 0x10) = *(Q_003496E8 *)(vars + 0x0);
            func_L01_004450F0(m, 2, -1);
        }
        return;
    }
    phase -= wait_frames;
    if (phase < travel_frames) {
        *(s32 *)(vars + 0x2C) = 1;
        *(f32 *)(vars + 0x30) = (f32)phase / (f32)travel_frames;
        if (m[0x20] != 1) {
            func_L01_004450F0(m, 1, -1);
        }
        return;
    }
    *(f32 *)(vars + 0x30) = 0.0f;
    *(s32 *)(vars + 0x2C) = 1;
    if (m[0x20] != 2) {
        *(Q_003496E8 *)(m + 0x10) = *(Q_003496E8 *)(vars + 0x10);
        func_L01_004450F0(m, 2, -1);
    }
}
/* localdecomp:end func_L31_003496E8 */

/* localdecomp:start func_L31_00349830 */
extern float D_L31_001DD09C;
extern float D_L31_001DD0A0;
extern u8 D_L31_001D66B0[];
extern void func_L30_0034CB68(s32, u8 *, s32, s32, s32, s32, float, float);
/* Damages whatever the hazard touches, pushing along D_L31_001D66B0, with its damage and radius
   settings. */
void func_L31_00349830(s32 moby) {
    func_L30_0034CB68(moby, D_L31_001D66B0, 1, -1, 0, 0, D_L31_001DD09C, D_L31_001DD0A0);
}
/* localdecomp:end func_L31_00349830 */

/* localdecomp:start func_L31_00349868 */
typedef int u128_00349868 __attribute__((mode(TI)));
typedef union {
    u128_00349868 q;
    f32 f[4];
} Pos_00349868;

typedef struct {
    u8 pad0[0x30];
    f32 unk30;
    u8 pad34[0x40 - 0x34];
    u8 unk40[0x10];
} Vars_00349868;

extern f32 D_L31_001DD0A8;
extern f32 D_L31_001DD0BC;
extern s32 D_L31_001DD0B4;
extern s32 D_L31_001DD0B8;
extern f32 D_L31_001DD0C0;
extern f32 D_L31_001DD0C4;
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(f32, s32, s32);
extern void func_L30_0034CF28(void *, void *, s32, f32, f32);

/* Keeps the hazard's glow light just above it, with a color that pulses with its progress along
   the arc. */
void func_L31_00349868(u8 *moby) {
    Pos_00349868 pos;
    Vars_00349868 *vars;
    f32 wave;
    s32 colour;

    vars = *(Vars_00349868 **)(moby + 0x68);
    pos.q = *(u128_00349868 *)(moby + 0x10);
    pos.f[2] += D_L31_001DD0A8 * 0.5f;
    wave = func_0038D0B0(func_0038DB48(D_L31_001DD0BC * vars->unk30));
    colour = func_0038DBD8(wave * 0.5f + 0.5f, D_L31_001DD0B4, D_L31_001DD0B8);
    func_L30_0034CF28(&pos, vars->unk40, colour, D_L31_001DD0C0, D_L31_001DD0C4);
}
/* localdecomp:end func_L31_00349868 */
