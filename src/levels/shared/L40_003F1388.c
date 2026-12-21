#include "common.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F1388 */
extern f32 D_L40_00246DF0;
extern f32 D_L40_00246DF4;
__asm__(".extern D_L40_00246DF0, 4");
__asm__(".extern D_L40_00246DF4, 4");
extern s32 func_L01_0044E7D8(void *);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L40_003F1660(u8 *, s32);

typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    u8 pad36[0x8];
    u8 f3E;
    u8 pad3F[0x1];
    f32 f40;
    u8 pad44[0x2C];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    f32 fA4;
    u8 padA8[0x4];
    s32 fAC;
    u8 padB0[0xB7];
    u8 f167;
    u8 f168;
    u8 f169;
    u8 pad16A[0x2];
    s16 f16C;
    s16 f16E;
    u8 f170;
    u8 pad171[0x1F];
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 f1A8;
    u8 pad1A9[0x2E];
    u8 f1D7;
    u8 pad1D8[0x4];
    s32 f1DC;
    u8 pad1E0[0x98];
    f32 f278;
    u8 pad27C[0x8];
    s32 f284;
    s32 f288;
    u8 pad28C[0x8];
    s32 f294;
    s32 f298;
    u8 pad29C[0xC4];
    u128_3F1460 f360;
} V_003F1388;

/* ranger_bot_init_state: sets a new computer-controlled unit up: stores its position and colour, walker limits (speed, turning), health 5, hit flash colour 0x80 and puts it in state 1.
 * @return 0 */
s32 func_L40_003F1388(u8 *moby) {
    V_003F1388 *vars = *(V_003F1388 **)(moby + 0x68);

    vars->f360 = *(u128_3F1460 *)(moby + 0x10);
    vars->f294 = 0;
    vars->f298 = func_L01_0044E7D8(moby);
    vars->f170 = 0x1C;
    vars->f1A8 = 3;
    vars->f190 = 0.5f;
    vars->f194 = 0.5f;
    vars->f19C = 0.15f;
    vars->f1D7 = 1;
    vars->f1DC = -1;
    if (vars->f34 == 0) {
        vars->f34 = 5;
        vars->f30 = 5.0f;
    }
    vars->f3E = 1;
    vars->f40 = 0.2f;
    vars->f278 = *(f32 *)(moby + 0xF8);
    vars->f167 = 0x80;
    vars->f168 = 0;
    vars->f169 = 0;
    vars->f70 = 0.6f;
    vars->f74 = 0.3f;
    vars->f78 = 1.0f;
    vars->f7C = 1.0f;
    vars->f80 = 1.3962634f;
    vars->fA0 = 0.34906584f;
    vars->f9C = 0.00392f;
    vars->fA4 = 0.040000003f;
    vars->fAC = -1;
    vars->f16C = 4;
    vars->f16E = 0xF;
    func_L01_0045BD78(moby, D_L40_00246DF0 * 0.00040000002f, D_L40_00246DF4 * 0.020000001f, 0.010053097f, 0.25132743f);
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    vars->f288 = 0;
    vars->f284 = 0x10001;
    func_L01_004450F0(moby, 1, 0);
    ((void (*)(u8 *, s32, s32, s32))func_L40_003F1660)(moby, 0, 0, 0);
    return 0;
}
/* localdecomp:end func_L40_003F1388 */
