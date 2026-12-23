#include "common.h"

typedef struct S_351E18o {
    u8 pad0[0x10];
    s32 x10;
} S_351E18o;
typedef struct S_351E18m {
    u8 pad0[0x10];
    f32 x10;
    f32 x14;
    f32 x18;
    u8 pad1c[4];
    u8 x20;
    u8 pad21[3];
    S_351E18o *x24;
    u8 pad28[8];
    u8 x30;
    u8 x31;
    u8 pad32[2];
    u8 x34;
    u8 pad35[0x33];
    struct S_351E18v *x68;
    u8 pad6c[3];
    u8 x6F;
    u8 pad70[0x25];
    u8 x95;
    u8 pad96[2];
    s32 x98;
    u8 pad9c[0x16];
    s16 xB2;
} S_351E18m;
typedef struct S_351E18v {
    u8 pad0[0x30];
    f32 x30;
    u8 pad34[0x0A];
    u8 x3E;
    u8 pad3f[0x1F];
    u8 x5E;
    u8 x5F;
    u8 pad60[0x1E0];
    s32 x240;
    u8 pad244[0x8C];
    s32 x2D0;
    f32 x2D4;
    s32 x2D8;
    f32 x2DC;
    u8 pad2e0[0x30];
    u8 x310[0x30];
    unsigned long x340;
    u8 pad348[0x9C];
    s32 x3E4;
    u8 pad3e8[8];
    S_351E18m *x3F0[8];
    u8 pad410[0x1D4];
    s32 x5E4;
} S_351E18v;
typedef struct {
    u8 p0[0xAA];
    s16 h170;
} T_352978;
typedef struct {
    u8 p0[0x47];
    u8 b71;
    T_352978 *target;
    u8 p4C[0x430];
    s32 w1148;
} V_352978;
typedef struct {
    u8 p0[0x68];
    V_352978 *pVar;
} M_352978;
typedef struct {
    u8 pad0[0x2E8];
    s32 x2E8;
    u8 pad2EC[0x2F8 - 0x2EC];
    s32 x2F8;
} V_00352B58;
typedef struct {
    u8 pad0[33];
    u8 x21;
    u8 pad22[104 - 34];
    V_00352B58 *x68;
    u8 pad6C[170 - 108];
    s16 xAA;
} M_00352B58;
typedef struct {
    void (*f0)(u8 *);
    void (*f4)(u8 *);
} Cls_00352C58;

typedef struct { char pad[0x20]; unsigned char flag; char pad2[0x47]; char *p; } S;

/* localdecomp:start func_L01_003500C0 */
/* Does nothing. */
void func_L01_003500C0(void) {

}
/* localdecomp:end func_L01_003500C0 */

/* localdecomp:start func_L01_003500C8 */
#include "vu0.h"
typedef struct { f32 f[4]; } F4_3500C8;
typedef struct { f32 f[2]; } F2_3500C8;
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[3]; u8 b23; u8 p24[0x10]; u16 h34; u8 p36[0x62]; s32 w98;
} M_3500C8;
typedef struct {
    u8 p0[0x31]; u8 b31;
} M31_3500C8;
typedef struct {
    f32 fade; s32 color; M_3500C8 *target; u8 no_particles; u8 fade_out; s8 bE; u8 bF;
} S_3500C8;
extern F4_3500C8 D_L01_001DD450;
extern F2_3500C8 D_L01_001DD460[];
extern F2_3500C8 D_L01_001DD468[];
extern F4_3500C8 D_L01_001DD470;
extern s32 func_00382468(s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_0046C470(void *, void *, s32, s32, f32, s32, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_0044E820(void *, s32);
extern void func_0038D308(void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_003C2880(u8 *);

/* Update of an effect that fades another moby in, or out when its mode byte is set. At the start
   it gives that moby its class's collision and can burst 30 drifting particles around it; when
   the fade ends it removes itself, after hiding the moby if it faded out. */
void func_L01_003500C8(u8 *moby) {
    F4_3500C8 colors;
    F2_3500C8 sizes;
    F2_3500C8 radii;
    F4_3500C8 rise_speeds;
    vu0_v4 position;
    vu0_v4 velocity;
    S_3500C8 *pvars;
    f32 f20;
    f32 height;
    s32 color;
    s32 i;
    s32 idx;
    s32 o4;
    s32 o8;
    s32 j4;

    pvars = *(S_3500C8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        f20 = 0.1f;
        func_003A52A0(func_00382468(2), 0, moby);
        pvars->target->h34 &= ~0x41;
        pvars->target->h34 |= *(u16 *)(*(u8 **)((u8 *)pvars->target + 0x24) + 0x44) & 0x1000;
        pvars->target->w98 = *(s32 *)(*(u8 **)((u8 *)pvars->target + 0x24) + 0x10);
        pvars->target->h34 |= 0x100;
        func_0038CF68((u8 *)pvars->target + 0xC0, (u8 *)pvars->target + 0xC0, f20);
        func_0038CF68((u8 *)pvars->target + 0xD0, (u8 *)pvars->target + 0xD0, f20);
        colors = D_L01_001DD450;
        sizes = D_L01_001DD460[0];
        radii = D_L01_001DD468[0];
        rise_speeds = D_L01_001DD470;
        if (pvars->fade_out != 0) {
            pvars->fade = 1.0f;
        } else {
            *(s32 *)&pvars->fade = 0;
        }
        if (pvars->no_particles == 0) {
            for (i = 0; i < 30; i++) {
                idx = i & 1;
                o4 = idx * 4;
                o8 = idx * 8;
                func_L01_00443B88(&position, 0.0f, *(f32 *)((u8 *)&radii + o4) * (f32)pvars->bE);
                vec_add_ab(&position, &position, &pvars->target->pos);
                height = func_003824E0(0.0f, (f32)pvars->bE + (f32)pvars->bE);
                position.z = position.z + height;
                j4 = (idx * 2 + 1) * 4;
                color = func_0038DBD8(*(s32 *)((u8 *)&colors + o8), *(s32 *)((u8 *)&colors + j4), func_003824E0(0.0f, 1.0f));
                f20 = *(f32 *)((u8 *)&sizes + o4);
                f20 = f20 * (f32)pvars->bE;
                qzero(&velocity);
                velocity.z = func_003824E0(*(f32 *)((u8 *)&rise_speeds + o8), *(f32 *)((u8 *)&rise_speeds + j4)) * (f32)pvars->bE * 0.020000001f;
                func_L01_0046C470(&position, &velocity, color, 0x3C, f20, func_00382468(0xFF) & 0xFF, 0, pvars->bF, 0);
            }
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        pvars->target->b23 = (s32)(pvars->fade * 127.0f);
        func_L01_0044E820(pvars->target, func_0038DBD8(0xF0FF2000, pvars->color, pvars->fade));
        func_0038D308((u8 *)pvars->target + 0xC0, (u8 *)pvars->target + 0xF0);
        func_0038CF68((u8 *)pvars->target + 0xC0, (u8 *)pvars->target + 0xC0, pvars->fade);
        func_0038CF68((u8 *)pvars->target + 0xD0, (u8 *)pvars->target + 0xD0, pvars->fade);
        if (pvars->fade_out == 0) {
            func_003C4138(&pvars->fade, 1.0f, 0.040000003f);
            if (pvars->fade == 1.0f) {
                pvars->target->h34 &= ~0x100;
                pvars->target->h34 &= ~2;
                func_L01_0044E820(pvars->target, pvars->color);
                func_003C2880(moby);
            }
        } else {
            func_003C4138(&pvars->fade, 0.0f, 0.10000001f);
            if (pvars->fade == 0.0f) {
                pvars->target->h34 &= ~0x100;
                pvars->target->h34 &= ~2;
                func_L01_0044E820(pvars->target, pvars->color);
                pvars->target->h34 |= 1;
                ((M31_3500C8 *)pvars->target)->b31 = 0;
                func_003C2880(moby);
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_003500C8 */

/* localdecomp:start func_L01_00350590 */
typedef struct {
    u8 pad0[0x68];
    u8 *p68;
} S_00350590;
typedef struct {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[4];
    s32 w2C;
} Sm_00350590;
extern void func_L01_00350658(S *);
extern s32 func_003A52A0(s32, s32, void *);
__asm__(".extern D_L01_001DD49C, 4");
extern void *D_L01_001DD49C;
__asm__(".extern D_L01_001D6694, 4");
extern s32 D_L01_001D6694;
__asm__(".extern D_L01_001DD4A8, 4");
extern s32 D_L01_001DD4A8;
__asm__(".extern D_L01_001DD4AC, 4");
extern s32 D_L01_001DD4AC;
extern u8 *D_001D52FC;
typedef struct {
    u8 pad0[0x1210];
    s32 w1210;
    u8 pad1214[0x25ED - 0x1214];
    u8 b25ED;
} Sh_00350590;
extern Sh_00350590 D_001A4BE0;

/* Initializes the moby on its first frame. While the object at D_L01_001DD49C exists and
   D_L01_001D6694 is clear, a new press of the hero's button mask (not R1, hero not busy,
   D_L01_001DD4A8 neither 1 nor 2) plays the moby's sound 3, sets D_L01_001DD4A8 to 1 and starts
   a count of 0x25 in D_L01_001DD4AC and in pvars +0x24. */
void func_L01_00350590(S_00350590 *moby) {
    Sm_00350590 *pvars;
    s32 pressed;

    pvars = moby->p68;
    func_L01_00350658((S *)moby);
    if (D_L01_001DD49C != 0) {
        if (D_L01_001D6694 == 0) {
            pressed = *(s32 *)(D_001D52FC + 0x1A4);
            if ((pressed & D_001A4BE0.w1210) != 0) {
                if (D_L01_001DD4A8 != 1) {
                    if (D_L01_001DD4A8 != 2) {
                        if (D_001A4BE0.b25ED == 0) {
                            if ((pressed & 8) == 0) {
                                pvars->w2C = 0;
                                func_003A52A0(3, 0, moby);
                                D_L01_001DD4A8 = 1;
                                D_L01_001DD4AC = 0x25;
                                pvars->w24 = 0x25;
                            }
                        }
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L01_00350590 */

LINKER_REMNANT("asm/levels", func_L01_00350650);

/* localdecomp:start func_L01_00350658 */
/* On a moby's first frame, moves it from state 0 to 1 and clears pvars +0x24. */
void func_L01_00350658(S *moby)
{
    char *pvars = moby->p;
    if (moby->flag == 0) {
        moby->flag = 1;
        *(int *)(pvars + 0x24) = 0;
    }
}
/* localdecomp:end func_L01_00350658 */

LINKER_REMNANT("asm/levels", func_L01_00350678);

/* localdecomp:start func_L01_00350688 */
__asm__(".extern D_L01_001DD49C, 4");
extern void *D_L01_001DD49C;
extern f32 D_L01_001E1A10[] __attribute__((section(".sdata")));

/* Clears the pointer D_L01_001DD49C and the four floats at D_L01_001E1A10. */
void func_L01_00350688(void) {
    f32 zero = 0.0f;
    D_L01_001DD49C = 0;
    D_L01_001E1A10[3] = zero;
    D_L01_001E1A10[2] = zero;
    D_L01_001E1A10[1] = zero;
    D_L01_001E1A10[0] = zero;
}
/* localdecomp:end func_L01_00350688 */

/* localdecomp:start func_L01_003506B8 */
__asm__(".extern D_L01_001DD49C, 4");
extern void *D_L01_001DD49C;
extern void func_L01_003E4008_003506B8(void *p);

/* Removes the moby at D_L01_001DD49C through func_L01_003E4008 and clears the pointer. */
void func_L01_003506B8(void) {
    func_L01_003E4008_003506B8(D_L01_001DD49C);
    D_L01_001DD49C = 0;
}
/* localdecomp:end func_L01_003506B8 */

/* localdecomp:start func_L01_003506E0 */
/* Ps2EeAs only uses $gp for these if it knows they are small before the use. */
__asm__(".extern D_L01_001DD570, 4");
__asm__(".extern D_L01_001DD578, 4");
__asm__(".extern D_L01_001DD598, 4");
extern s32 D_L01_001DD570;
extern s32 D_L01_001DD578;
extern s32 D_L01_001DD598;

/* Returns one of three data blocks by selector (0 to 2) and writes its length in bytes (4, 0x1C
   or 0xC) to size. Returns 0 and leaves size alone for any other selector. */
void *func_L01_003506E0(s32 a0, s32 selector, s32 *size) {
    switch (selector) {
    case 0:
        *size = 4;
        return &D_L01_001DD570;
    case 1:
        *size = 0x1C;
        return &D_L01_001DD578;
    case 2:
        *size = 0xC;
        return &D_L01_001DD598;
    default:
        return 0;
    }
}
/* localdecomp:end func_L01_003506E0 */

/* localdecomp:start func_L01_00350750 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef union { u8 b[0x2A00]; s16 h[0x1500]; u16 uh[0x1500]; s32 i[0xA80]; u32 u[0xA80]; f32 f[0xA80]; u8 *ptr[0xA80]; u128_t q[0x2A0]; } Hero_350750;
typedef union { u8 b[0x600]; s8 c[0x600]; s16 h[0x300]; u16 uh[0x300]; s32 i[0x180]; u32 u[0x180]; f32 f[0x180]; u8 *ptr[0x180]; u128_t q[0x60]; } Obj_350750;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_350750;

extern Hero_350750 D_001A4BE0_00350750;
extern u8 D_001BBC40[];
extern u8 D_0014275B[];
extern u8 D_0014275C[];
extern s32 D_001D545C;
extern s32 D_L01_001D6694_00350750;
extern u8 D_L01_001D66B0[8];
extern u8 D_L01_001E29C0[];
extern u8 *D_L01_001E001C;
extern Obj_350750 *D_L01_001EAA18[];
extern f32 D_L01_002F1510[];
extern f32 D_L01_002F16F0[];
extern f32 D_L01_001DAA30;
extern f32 D_L01_001DAA38;
extern s32 D_L01_001DD5A4;
__asm__(".extern D_L01_001DD5A4, 4");
extern f32 D_L01_001DD4C4;
__asm__(".extern D_L01_001DD4C4, 4");
extern f32 D_L01_001DD4CC;
__asm__(".extern D_L01_001DD4CC, 4");
extern f32 D_L01_001DD4D0;
__asm__(".extern D_L01_001DD4D0, 4");
extern f32 D_L01_001DD4D4;
__asm__(".extern D_L01_001DD4D4, 4");
extern s32 D_L01_001DD4D8;
__asm__(".extern D_L01_001DD4D8, 4");
extern void func_L01_00353880_00350750(s32);

extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern f32 func_00382538(void);
extern f32 *func_00382348(void *);
extern s32 func_0038CAD0_00350750(void *);
extern s32 func_0038CB00_00350750(void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern void func_003C2880_00350750(Obj_350750 *);
extern void func_003C2EC0(Obj_350750 *, s32, void *);
extern void func_003C3A10_00350750(Obj_350750 *, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_003C4098(void *, void *, void *, f32);
extern void func_003C41A0(void *, f32, f32, f32, f32, void *);
extern void func_003C7C38_00350750(Obj_350750 *);
extern void func_L01_00315900_00350750(Obj_350750 *, s32, void *);
extern s32 func_L01_00352950_00350750(Obj_350750 *);
extern void func_L01_003534C0_00350750(Obj_350750 *);
extern void func_L01_003535F0_00350750(Obj_350750 *);
extern void func_L01_003537A0_00350750(Obj_350750 *, s32);
extern void func_L01_00353A88_00350750(Obj_350750 *, void *, f32);
extern s32 func_L01_00353DC8_00350750(Obj_350750 *, void *);
extern s32 func_L01_003FB640(void *, s32, Obj_350750 *, f32);
extern void func_L01_00409598(Obj_350750 *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_L01_0041A4F0(void);
extern f32 func_L01_004395E0(Obj_350750 *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_004450F0_00350750(Obj_350750 *, s32, s32);
extern s32 func_L01_00446058(Obj_350750 *, s32, s32);
extern s32 func_L01_00446780(Obj_350750 *, f32, void *, s32, f32, f32, s32, s32, s32);
extern void func_L01_004468C8(Obj_350750 *, f32, f32, f32, s32, s32, s32, s32, s32);
extern void func_L01_00446A70(Obj_350750 *, Obj_350750 *, s32, void *, void *, f32);
extern void func_L01_00448890(void *, f32, f32, f32, f32, void *, s32);
extern void func_L01_0044E318(Obj_350750 *, void *);
extern void func_L01_0044E340(void *, s32, s32, f32);
extern void func_L01_0044E468(void *, s32);
extern void func_L01_0044E740(void *);
extern s32 func_L01_00454370(Obj_350750 *, void *);
extern s32 func_L01_004561B8(Obj_350750 *);
extern s32 func_L01_004561E0(Obj_350750 *);
extern void func_L01_00456230_00350750(Obj_350750 *, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_00456500(void *, s32);
extern void func_L01_00458F78(Obj_350750 *, void *, s32, s32);
extern void func_L01_00459188(Obj_350750 *, void *, void *);
extern void func_L01_004591B8(Obj_350750 *, void *, void *);
extern u8 *func_L01_004592A8(Obj_350750 *, void *, s32, void *);
extern u8 *func_L01_004593B8(Obj_350750 *, void *, void *, void *, void *);
extern void func_L01_0045A748(Obj_350750 *, void *);
extern void func_L01_0045A898(void *, void *, f32);
extern s32 func_L01_0045A9F0(Obj_350750 *);
extern s32 func_L01_0045AA10(Obj_350750 *, f32);
extern s32 func_L01_0045AA30(Obj_350750 *, void *);
extern void func_L01_0045BD78_00350750(Obj_350750 *, f32, f32, f32, f32);
extern s32 func_L01_0045BDE8(Obj_350750 *, s32);
extern void func_L01_004AA7E8_00350750(Obj_350750 *, s32);
extern void func_L01_004AADE8(s32, s32, Obj_350750 *, s32);

/* Per-frame update of the One-Eyed Tyhrranoid (class 0x16BD): handles removal, hiding, its
   changes of class and damage, then runs its behavior and state switches (wander, follow,
   attack, leap, death). pvars +0x3A0 counts frames on which it barely moved. */
void func_L01_00350750(Obj_350750 *moby) {
    V4_350750 previous_position, s20, s30, s40, s50, s60, s70, s80;
    Obj_350750 *pvars;

    pvars = (Obj_350750 *)moby->ptr[0x68 / 4];
    if (pvars->i[0x5D8 / 4] != 0 && (D_001BBC40[moby->b[0xB0] + D_001D545C * 0x10] & 0x80) && moby->b[0x31] == 0) {
        func_003C2880_00350750(moby);
        return;
    }
    if (pvars->i[0x5D0 / 4] != -1 && moby->b[0x95] != 7 && moby->b[0x20] != 0) {
        if (func_L01_00456500(D_L01_001E29C0, pvars->i[0x5D0 / 4]) == 0) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & ~0x1000;
            func_L01_004AA7E8_00350750(moby, 1);
            return;
        } else {
            Obj_350750 *class_data = (Obj_350750 *)moby->ptr[0x24 / 4];
            moby->uh[0x34 / 2] &= 0xFFBE;
            moby->uh[0x34 / 2] |= class_data->uh[0x44 / 2] & 0x1000;
            moby->i[0x98 / 4] = class_data->i[0x10 / 4];
        }
    }
    if ((D_L01_001DD5A4 != 0 || D_0014275C[0] != 0) && pvars->i[0x5E0 / 4] == 0) {
        if (func_L01_00446058(moby, 0x1BA0, 0x16BD) != 0) {
            if (D_001D545C == 0x10 || D_001D545C == 4 || D_001D545C == 9) {
                pvars->h[0x34 / 2] = 6;
                pvars->b[0x44] = 0x19;
                if (func_L01_0041A4F0() != 0) {
                    pvars->h[0x34 / 2] = (f32)pvars->h[0x34 / 2] * (D_001D545C == 7 && D_0014275B[0] != 0 ? D_L01_001DAA30 : D_L01_002F1510[D_001D545C]);
                    pvars->b[0x44] = (f32)pvars->b[0x44] * (D_001D545C == 7 && D_0014275B[0] != 0 ? D_L01_001DAA38 : D_L01_002F16F0[D_001D545C]);
                }
                pvars->b[0x45] = pvars->b[0x44];
                pvars->b[0x46] = pvars->b[0x44];
                pvars->f[0x30 / 4] = pvars->h[0x34 / 2];
            }
            moby->h[0xAA / 2] = 0x16BD;
            pvars->i[0x5E0 / 4] = 1;
            moby->uh[0x34 / 2] |= 0x1000;
            ((Obj_350750 *)moby->ptr[0x24 / 4])->b[0x46] = 5;
        }
    } else if ((D_001D545C == 0xD || D_001D545C == 0x10 || D_001D545C == 0x1D || D_001D545C == 0xC)
               && pvars->i[0x5EC / 4] == 0 && D_0014275C[0] == 0) {
        pvars->i[0x5EC / 4] = 1;
        func_L01_00446058(moby, 0x1ED8, 0x16BD);
        moby->h[0xAA / 2] = 0x16BD;
        moby->uh[0x34 / 2] |= 0x1000;
        ((Obj_350750 *)moby->ptr[0x24 / 4])->b[0x46] = 5;
    }
    if (moby->b[0x95] != 4 && pvars->f[0x30 / 4] <= 0.0f) {
        moby->i[0x98 / 4] = ((Obj_350750 *)moby->ptr[0x24 / 4])->i[0x10 / 4];
        func_003C7C38_00350750(moby);
        *(u128_t *)&previous_position = *(u128_t *)D_L01_001D66B0;
        func_L01_00446A70(moby, moby, 0x10000, &moby->q[1], D_L01_001D66B0, 100.0f);
    }
    if (moby->b[0x20] != 0x13) {
        moby->f[0x2C / 4] = ((Obj_350750 *)moby->ptr[0x24 / 4])->f[0x24 / 4] * pvars->f[0x5D4 / 4];
    }
    if (func_L01_00352950_00350750(moby) != 0) {
        func_L01_003537A0_00350750(moby, 1);
        return;
    }
    *(u128_t *)&previous_position = moby->q[1];
    if (pvars->h[0x234 / 2] == 1 && ((Obj_350750 *)pvars->ptr[0x230 / 4])->h[0xAA / 2] == 0x173B) {
        pvars->h[0x234 / 2] = 0;
    }
    if (D_L01_001D6694_00350750 == 2) {
        if ((moby->b[0x34] ^ 1) & 1) {
            moby->i[0x98 / 4] = 0;
            moby->uh[0x34 / 2] = (moby->uh[0x34 / 2] | 0x41) & ~0x1000;
            func_L01_004AA7E8_00350750(moby, 1);
            pvars->i[0x5E8 / 4] = 1;
        }
        return;
    }
    if (pvars->i[0x5E8 / 4] != 0) {
        Obj_350750 *class_data = (Obj_350750 *)moby->ptr[0x24 / 4];
        moby->uh[0x34 / 2] &= 0xFFBE;
        moby->uh[0x34 / 2] |= class_data->uh[0x44 / 2] & 0x1000;
        moby->i[0x98 / 4] = class_data->i[0x10 / 4];
        pvars->i[0x5E8 / 4] = 0;
    }

    switch (moby->b[0x95]) {
    case 0: {
        u8 *linked_moby = D_L01_001E001C + (pvars->i[0x334 / 4] << 8);
        if (pvars->h[0x346 / 2] == 0 && pvars->i[0x2E8 / 4] != 0) {
            moby->i[0x98 / 4] = ((Obj_350750 *)moby->ptr[0x24 / 4])->i[0x10 / 4];
            func_L01_00353A88_00350750(moby, &moby->q[1], pvars->f[0x350 / 4]);
        } else if (func_L01_00456250(linked_moby) != 0) {
            func_L01_004450F0_00350750(moby, 4, 1);
            if (moby->b[0x43] != 3) {
                func_003C3A10_00350750(moby, 3, func_00382498(0, 0xA), 0);
            }
        }
        break;
    }
    case 1: {
        s32 found;

        if (func_L01_004561E0(moby) != 0 && pvars->h[0x2E6 / 2] == 0) {
            pvars->h[0x2E6 / 2] = (func_00382498(0, 0x28) * 5 + 2) / 6;
        }
        found = 0;
        if (pvars->i[0x3E0 / 4] == -1) {
            found = 1;
        } else {
            u8 *linked_moby = D_L01_001E001C + (pvars->i[0x3E0 / 4] << 8);
            f32 *q = func_00382348(linked_moby);
            if (linked_moby == 0 || linked_moby[0x20] == 0xFE) {
                found = 1;
            } else if (linked_moby[0x20] == 0xFD) {
                found = 1;
            } else if (q != 0 && *q <= 0.0f) {
                found = 1;
            }
        }
        if (pvars->h[0x234 / 2] == 1 && func_0038CB00_00350750(&pvars->h[0x2E6 / 2]) != 0 && found) {
            if (moby->b[0x43] != 4) {
                func_003C3A10_00350750(moby, 4, 0, 8);
            }
            func_L01_004450F0_00350750(moby, 8, 3);
            if (pvars->i[0x338 / 4] != -1) {
                func_L01_004450F0_00350750(moby, 6, -1);
            }
        } else if (pvars->i[0x2E8 / 4] != 0 && func_0038CB00_00350750(&pvars->h[0x2E6 / 2]) != 0) {
            func_L01_004450F0_00350750(moby, moby->b[0x20], 2);
            pvars->i[0x2E8 / 4] = 0;
            if (pvars->i[0x2E0 / 4] < 0xFA) {
                pvars->i[0x2E0 / 4] = (func_00382498(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        if (func_L01_00353DC8_00350750(moby, pvars->ptr[0x230 / 4]) != 0) {
            func_L01_004450F0_00350750(moby, 0x15, 8);
        }
        break;
    }
    case 2:
        if (pvars->h[0x234 / 2] == 1) {
            if (moby->b[0x43] != 4) {
                func_003C3A10_00350750(moby, 4, 0, 8);
            }
            func_L01_004450F0_00350750(moby, 8, 3);
        } else if (pvars->i[0x2E0 / 4] == 0) {
            func_L01_004450F0_00350750(moby, moby->b[0x20], 1);
        }
        if (func_L01_00353DC8_00350750(moby, pvars->ptr[0x230 / 4]) != 0) {
            func_L01_004450F0_00350750(moby, 0x15, 8);
        }
        break;
    case 3:
        if (pvars->h[0x234 / 2] != 1 && func_L01_004561E0(moby) == 0 && func_00382468(0x1E) == 0) {
            func_L01_004450F0_00350750(moby, 4, 2);
            if (moby->b[0x43] != 3) {
                func_003C3A10_00350750(moby, 3, func_00382468(3), (func_00382498(8, 0xC) * 5 + 2) / 6);
            }
            pvars->i[0x2E0 / 4] = (func_00382498(0x30C, 0x384) * 5 + 2) / 6;
        }
        break;
    case 4: {
        s32 r = func_L01_00454370(moby, &pvars->b[0x160]);
        if (r & 1) {
            func_L01_003534C0_00350750(moby);
            func_L01_00315900_00350750(moby, 0, func_L01_00353880_00350750);
            return;
        }
        if (r & 2) {
            if (pvars->h[0x234 / 2] == 1) {
                if (moby->b[0x43] != 4) {
                    func_003C3A10_00350750(moby, 4, 0, 8);
                }
                func_L01_004450F0_00350750(moby, 8, 3);
            } else {
                if (moby->b[0x43] != 0) {
                    func_003C3A10_00350750(moby, 0, 0, 8);
                }
                func_L01_004450F0_00350750(moby, 7, 2);
                pvars->i[0x2E0 / 4] = (func_00382498(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    case 7:
        if (pvars->h[0x346 / 2] != 0
            && ((pvars->i[0x334 / 4] != -1 && func_L01_00456250(D_L01_001E001C + (pvars->i[0x334 / 4] << 8)) != 0 && func_0038CB00_00350750(&pvars->h[0x2E6 / 2]) != 0)
                || (pvars->h[0x234 / 2] == 1 && func_0038CB00_00350750(&pvars->h[0x2E6 / 2]) != 0))) {
            Obj_350750 *class_data;
            if (moby->b[0x43] != 0) {
                func_003C3A10_00350750(moby, 0, func_00382498(0, 0xA), 0);
            }
            func_L01_00456230_00350750(moby, 1);
            moby->f[0x18 / 4] = func_003C3D30(&moby->q[1], 0, 0, 0.5f);
            if (moby->b[0x95] == 9) {
                func_L01_004450F0_00350750(moby, 0x18, -1);
            } else {
                func_L01_004450F0_00350750(moby, 2, 1);
            }
            class_data = (Obj_350750 *)moby->ptr[0x24 / 4];
            moby->uh[0x34 / 2] &= 0xFFBE;
            moby->uh[0x34 / 2] |= class_data->uh[0x44 / 2] & 0x1000;
            moby->i[0x98 / 4] = class_data->i[0x10 / 4];
            moby->b[0x31] = 0;
            moby->uh[0x34 / 2] |= 1;
            func_L01_00409598(moby, &moby->q[1], &moby->b[0xF0], 0, 2, 3, 0x25, 0x25, 0x80FF40, 0x108F10);
        }
        break;
    case 8:
        if (pvars->h[0x234 / 2] == 1) {
            func_L01_004450F0_00350750(moby, 2, 1);
        }
        break;
    }

    switch (moby->b[0x20]) {
    case 1:
        break;
    case 2:
        func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        if ((moby->b[0x60] & 2) && pvars->i[0x340 / 4] == 0) {
            func_L01_004450F0_00350750(moby, 4, -1);
            if (moby->b[0x43] != 3) {
                func_003C3A10_00350750(moby, 3, 0, 8);
            }
        }
        break;
    case 3:
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 4) {
                func_003C3A10_00350750(moby, 4, 0, 8);
            }
            func_L01_004450F0_00350750(moby, 8, 3);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby) != 0) {
            f32 a = func_00382538();
            f32 r = func_003824E0(2.0f, 6.0f);
            qzero(&pvars->b[0x320]);
            pvars->f[0x320 / 4] = func_0038D098(a) * r;
            pvars->f[0x324 / 4] = func_0038D0B0(a) * r;
            vec_add_ab(&pvars->b[0x320], &pvars->b[0x320], &pvars->b[0x310]);
            if (pvars->i[0x33C / 4] != -1 && func_L01_00456500(&pvars->b[0x320], pvars->i[0x33C / 4]) == 0) {
                pvars->q[0x320 / 16] = pvars->q[0x310 / 16];
            }
            pvars->i[0x330 / 4] = func_00382498(0x12C, 0x212);
            func_L01_0045BD78_00350750(moby, 0.00219999999f, 0.0300000012f, 0.00181514258f, 0.125663713f);
        }
        func_L01_0045A898(moby, &pvars->b[0x320], moby->f[0xF8 / 4]);
        func_L01_00448890(&moby->f[0xF8 / 4], func_0038D160(pvars->f[0x320 / 4] - moby->f[0x10 / 4], pvars->f[0x324 / 4] - moby->f[0x14 / 4]),
                          0.00181514258f, 0.00181514258f, 0.0349065885f, &pvars->b[0x30C], 0);
        if (func_0038CF38(&moby->q[1], &pvars->b[0x320]) < 0.75f) {
            f32 a = func_00382538();
            f32 r = func_003824E0(2.0f, 6.0f);
            qzero(&pvars->b[0x320]);
            pvars->f[0x320 / 4] = func_0038D098(a) * r;
            pvars->f[0x324 / 4] = func_0038D0B0(a) * r;
            vec_add_ab(&pvars->b[0x320], &pvars->b[0x320], &pvars->b[0x310]);
            if (pvars->i[0x33C / 4] != -1 && func_L01_00456500(&pvars->b[0x320], pvars->i[0x33C / 4]) == 0) {
                pvars->q[0x320 / 16] = pvars->q[0x310 / 16];
            }
        }
        if (func_0038CAD0_00350750(&pvars->b[0x330]) != 0) {
            if (moby->b[0x43] != func_00382468(2) + 1) {
                func_003C3A10_00350750(moby, func_00382468(2) + 1, 0, 8);
            }
            func_L01_004450F0_00350750(moby, 2, -1);
        }
        break;
    case 5:
        if (func_L01_004561B8(moby) != 0) {
            f32 a = func_0038DAB8(moby->f[0xF8 / 4], func_L01_00443A18(60.0f, 80.0f) * 0.0174532924f);
            f32 r = func_003824E0(3.0f, 4.0f);
            qzero(&pvars->b[0x2F0]);
            pvars->f[0x2F0 / 4] = func_0038D098(a) * r;
            pvars->f[0x2F4 / 4] = func_0038D0B0(a) * r;
            vec_add_ab(&pvars->b[0x2F0], &moby->q[1], &pvars->b[0x2F0]);
            func_L01_0045BD78_00350750(moby, 0.00219999999f, 0.0300000012f, 0.00181514258f, 0.125663713f);
        }
        func_L01_0045A898(moby, &pvars->b[0x2F0], moby->f[0xF8 / 4]);
        func_L01_00448890(&moby->f[0xF8 / 4], func_0038D160(pvars->f[0x2F0 / 4] - moby->f[0x10 / 4], pvars->f[0x2F4 / 4] - moby->f[0x14 / 4]),
                          0.00181514258f, 0.00181514258f, 0.0349065885f, &pvars->b[0x30C], 0);
        if (func_0038CF38(&moby->q[1], &pvars->b[0x2F0]) < 0.75f) {
            f32 a = func_0038DAB8(moby->f[0xF8 / 4], func_L01_00443A18(60.0f, 80.0f) * 0.0174532924f);
            f32 r = func_003824E0(3.0f, 4.0f);
            qzero(&pvars->b[0x2F0]);
            pvars->f[0x2F0 / 4] = func_0038D098(a) * r;
            pvars->f[0x2F4 / 4] = func_0038D0B0(a) * r;
            vec_add_ab(&pvars->b[0x2F0], &moby->q[1], &pvars->b[0x2F0]);
        }
        if (pvars->h[0x234 / 2] == 1
            && (func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 1.91986215f
                || D_001A4BE0_00350750.f[0x174 / 4] > 0.0300000012f)) {
            if (moby->b[0x43] != 4) {
                func_003C3A10_00350750(moby, 4, 0, 5);
            }
            func_L01_004450F0_00350750(moby, 8, -1);
        }
        break;
    case 6:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0045BD78_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        func_L01_0045BD78_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        if (func_L01_0045BDE8(moby, pvars->i[0x338 / 4]) != 0 || func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 6.0f) {
            func_L01_004450F0_00350750(moby, 8, -1);
        }
        break;
    case 8:
        if (func_L01_004561B8(moby) != 0) {
            pvars->f[0x308 / 4] = func_L01_00443A18(0.0f, 15.0f) * 0.0174532924f;
            func_L01_00459188(moby, pvars->ptr[0x230 / 4], &pvars->b[0x360]);
            func_L01_0045BD78_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (pvars->ptr[0x230 / 4] != pvars->ptr[0x3B0 / 4]) {
            func_L01_00459188(moby, pvars->ptr[0x230 / 4], &pvars->b[0x360]);
        }
        func_L01_00458F78(moby, &pvars->b[0x360], 0, 0);
        func_L01_0045A748(moby, &pvars->b[0x360]);
        if (pvars->f[0x120 / 4] < pvars->f[0x98 / 4] * 0.8f) {
            pvars->i[0x3A0 / 4]++;
        }
        *(u128_t *)&s20 = moby->q[1];
        s20.z += 0.600000024f;
        if (D_001A4BE0_00350750.i[0x25CC / 4] != 0x12 && func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 1.0f
            && func_0038DBA0(moby->f[0xF8 / 4], func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.436332315f) {
            func_L01_004450F0_00350750(moby, 0xA, -1);
            if (moby->b[0x43] != 0xC) {
                func_003C3A10_00350750(moby, 0xC, 0, 8);
            }
        }
        if (func_L01_003FB640(&s20, 1, moby, 0.600000024f) != 0 && D_L01_001EAA18[0] != 0
            && D_L01_001EAA18[0] == (Obj_350750 *)pvars->ptr[0x230 / 4] && (u8 *)D_L01_001EAA18[0] != D_001A4BE0_00350750.ptr[0x25C0 / 4]) {
            func_L01_004450F0_00350750(moby, 0xA, -1);
            if (moby->b[0x43] != 0xC) {
                func_003C3A10_00350750(moby, 0xC, 0, 8);
            }
        }
        if (func_0038CF38(&moby->q[1], &pvars->b[0x220]) < 2.5f) {
            pvars->f[0x308 / 4] = 0.0f;
        }
        if (fabs_asm(moby->f[0x18 / 4] - pvars->f[0x228 / 4]) > 4.0f && D_001A4BE0_00350750.i[0x360 / 4] != 0 && pvars->i[0x478 / 4] != 0) {
            if (moby->b[0x43] != 4) {
                func_003C3A10_00350750(moby, 4, 0, 8);
            }
            func_L01_004450F0_00350750(moby, 0xF, -1);
        }
        break;
    case 15:
        if (func_L01_004561B8(moby) != 0) {
            u8 *n;
            pvars->i[0x474 / 4] = 0;
            pvars->i[0x470 / 4] = 0;
            n = func_L01_004592A8(moby, &pvars->b[0x410], pvars->i[0x3E8 / 4], &pvars->b[0x440]);
            pvars->ptr[0x3EC / 4] = n;
            *(u128_t *)&s20 = *(u128_t *)(n + 0x10);
            func_L01_004591B8(moby, &s20, &pvars->b[0x360]);
            func_L01_0045BD78_00350750(moby, 0.00480000023f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (pvars->i[0x474 / 4] == 0) {
            func_L01_00458F78(moby, &pvars->b[0x360], 0, 0);
            func_L01_0045A748(moby, &pvars->b[0x360]);
        } else {
            if (pvars->i[0x3A0 / 4] >= 9) {
                func_L01_004450F0_00350750(moby, 8, -1);
                if (moby->b[0x43] != 4) {
                    func_003C3A10_00350750(moby, 4, 0, 8);
                }
            }
            func_L01_0045A748(moby, pvars->ptr[0x3EC / 4] + 0x10);
        }
        if (func_0038CF38(&moby->q[1], pvars->ptr[0x3EC / 4] + 0x10) <= 1.5f) {
            pvars->i[0x474 / 4] = 1;
            *(u128_t *)&s20 = pvars->q[0x220 / 16];
            pvars->ptr[0x3EC / 4] = func_L01_004593B8(moby, pvars->ptr[0x3EC / 4], &pvars->b[0x440], &pvars->b[0x470], &s20);
            if (pvars->ptr[0x3EC / 4] == 0) {
                func_L01_004450F0_00350750(moby, 8, -1);
                if (moby->b[0x43] != 4) {
                    func_003C3A10_00350750(moby, 4, 0, 8);
                }
            }
        }
        break;
    case 10: {
        f32 t = func_L01_004395E0(moby);
        if (t > 6.0f && t < 10.0f && moby->b[0x42] == 0xC) {
            *(u128_t *)&s20 = moby->q[1];
            if (pvars->b[0x5F] != 0) {
                func_L01_004468C8(moby, 0.5f, (f32)pvars->b[0x44], 0.75f, 1, 0x10000, 0, 1, 0);
            } else {
                func_L01_004468C8(moby, 0.5f, (f32)pvars->b[0x44], 0.75f, 1, 1, 0, 1, 0);
            }
        }
        if (moby->b[0x60] & 2) {
            func_L01_004450F0_00350750(moby, 0xC, -1);
            if (moby->b[0x43] != 6) {
                func_003C3A10_00350750(moby, 6, 1, 3);
            }
        }
        break;
    }
    case 12:
        if (func_L01_004561B8(moby) != 0) {
            pvars->f[0x2F8 / 4] = moby->f[0x18 / 4];
        }
        if (moby->b[0x42] == 6) {
            f32 t = func_L01_004395E0(moby);
            if (t > 2.0f && t < 18.0f) {
                func_0038CF68(&s40, &moby->b[0xC0], -0.0843750015f);
                vec_add_ba(&s20, &moby->q[1], &s40);
            }
            if (t > 2.0f && t < 12.0f) {
                func_003C41A0(&s20.z, pvars->f[0x2F8 / 4] + 1.0f, 0.1f, 0.2f, 0.1f, &pvars->b[0x300]);
            }
            if (t == 12.0f) {
                pvars->f[0x300 / 4] = 0.0f;
            }
            if (t > 12.0f && t < 18.0f) {
                func_003C41A0(&s20.z, func_003C3D30(&moby->q[1], 0, 0, 0.5f), 0.027777778f, 0.333333343f, 0.25f, &pvars->b[0x300]);
            }
            if (t > 2.0f && t < 18.0f) {
                vec_sub_ab(&s30, &s20, &moby->q[1]);
                func_L01_0045AA30(moby, &s30);
            } else {
                func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
            }
            if (moby->b[0x60] & 2) {
                if (func_00382468(0xA) == 0) {
                    if (moby->b[0x43] != 9) {
                        func_003C3A10_00350750(moby, 9, 0, 7);
                    }
                    func_L01_004450F0_00350750(moby, 0xD, -1);
                } else {
                    func_L01_004450F0_00350750(moby, 8, -1);
                    if (moby->b[0x43] != 4) {
                        func_003C3A10_00350750(moby, 4, 0, 5);
                    }
                }
            }
        }
        break;
    case 13:
        func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x60] & 2) {
            func_L01_004450F0_00350750(moby, 8, -1);
            if (moby->b[0x43] != 4) {
                func_003C3A10_00350750(moby, 4, 0, 5);
            }
        }
        break;
    case 11:
        if (func_L01_004561B8(moby) != 0) {
            pvars->h[0x2E6 / 2] = 0;
        }
        func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x42] == 1) {
            f32 a;
            func_003C2EC0(moby, 0, &s50);
            a = func_0038D160(s70.x, s70.y);
            if (func_0038DBA0(a, func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.436332315f) {
                pvars->h[0x2E6 / 2] = moby->uh[0x96 / 2] + 5;
            }
            if ((pvars->h[0x2E6 / 2] != 0 && moby->uh[0x96 / 2] == pvars->h[0x2E6 / 2]) || D_001A4BE0_00350750.f[0x174 / 4] > 0.040000003f) {
                if (moby->b[0x43] != 4) {
                    func_003C3A10_00350750(moby, 4, 0, 5);
                }
                func_L01_004450F0_00350750(moby, 8, -1);
            }
        }
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 2) {
                func_003C3A10_00350750(moby, 2, 0, 5);
            }
            func_L01_004450F0_00350750(moby, 0xE, -1);
        }
        /* falls through: no break in the original */
    case 14:
        if (func_L01_004561B8(moby) != 0) {
            pvars->h[0x2E6 / 2] = 0;
        }
        func_L01_0045AA10(moby, moby->f[0xF8 / 4]);
        if (moby->b[0x42] == 2) {
            f32 a;
            func_003C2EC0(moby, 0, &s20);
            a = func_0038D160(s40.x, s40.y);
            if (func_0038DBA0(a, func_0038D160(pvars->f[0x220 / 4] - moby->f[0x10 / 4], pvars->f[0x224 / 4] - moby->f[0x14 / 4])) < 0.436332315f) {
                pvars->h[0x2E6 / 2] = moby->uh[0x96 / 2] + 5;
            }
            if (pvars->h[0x234 / 2] == 1
                && ((pvars->h[0x2E6 / 2] != 0 && moby->uh[0x96 / 2] == pvars->h[0x2E6 / 2]) || D_001A4BE0_00350750.f[0x174 / 4] > 0.040000003f)) {
                if (moby->b[0x43] != 4) {
                    func_003C3A10_00350750(moby, 4, 0, 5);
                }
                func_L01_004450F0_00350750(moby, 8, -1);
            }
        }
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 3) {
                func_003C3A10_00350750(moby, 3, 0, 3);
            }
            func_L01_004450F0_00350750(moby, 5, -1);
        }
        break;
    case 21:
        if (func_L01_004561B8(moby) != 0 && moby->b[0x43] != 0) {
            func_003C3A10_00350750(moby, 0, 0, 8);
        }
        func_L01_0045AA10(moby, func_0038D160(((Obj_350750 *)pvars->ptr[0x230 / 4])->f[0x10 / 4] - moby->f[0x10 / 4], ((Obj_350750 *)pvars->ptr[0x230 / 4])->f[0x14 / 4] - moby->f[0x14 / 4]));
        if (func_L01_00353DC8_00350750(moby, pvars->ptr[0x230 / 4]) == 0) {
            func_L01_004450F0_00350750(moby, 0x16, -1);
        }
        break;
    case 22: {
        Obj_350750 *t;
        if (moby->b[0x43] != 9) {
            func_003C3A10_00350750(moby, 9, 0, 8);
        }
        t = (Obj_350750 *)pvars->ptr[0x230 / 4];
        func_L01_0045AA10(moby, func_0038D160(t->f[0x10 / 4] - moby->f[0x10 / 4], t->f[0x14 / 4] - moby->f[0x14 / 4]));
        if (moby->b[0x60] & 2) {
            if (moby->b[0x43] != 0) {
                func_003C3A10_00350750(moby, 0, 0, 5);
            }
            func_L01_004450F0_00350750(moby, 0x17, -1);
        }
        break;
    }
    case 23:
        func_L01_004450F0_00350750(moby, 2, 1);
        break;
    case 19: {
        Obj_350750 *o;
        if (func_L01_004561B8(moby) != 0) {
            pvars->i[0xA8 / 4] |= 0x400;
        }
        if (pvars->f[0x34C / 4] < 1.0f) {
            pvars->f[0x34C / 4] += D_L01_001DD4C4;
            if (pvars->f[0x34C / 4] > 1.0f) {
                pvars->f[0x34C / 4] = 1.0f;
            }
            moby->f[0x2C / 4] = ((Obj_350750 *)moby->ptr[0x24 / 4])->f[0x24 / 4] * pvars->f[0x34C / 4] * pvars->f[0x5D4 / 4];
        }
        pvars->f[0x118 / 4] -= 0.00392000005f;
        pvars->f[0x110 / 4] *= 0.988000035f;
        pvars->f[0x114 / 4] *= 0.988000035f;
        if (pvars->f[0x118 / 4] < -0.540000021f) {
            pvars->f[0x118 / 4] = -0.540000021f;
        }
        if (pvars->ptr[0x348 / 4] != 0) {
            ((Obj_350750 *)pvars->ptr[0x348 / 4])->i[0x98 / 4] = 0;
        }
        func_L01_0045AA30(moby, &pvars->b[0x110]);
        if ((o = (Obj_350750 *)pvars->ptr[0x348 / 4]) != 0) {
            o->i[0x98 / 4] = ((Obj_350750 *)o->ptr[0x24 / 4])->i[0x10 / 4];
        }
        if (moby->f[0x18 / 4] - func_003C3D30(&moby->q[1], 0, 0, 0.5f) < 0.25f) {
            func_L01_0045A9F0(moby);
            func_L01_004450F0_00350750(moby, 0x14, -1);
        }
        break;
    }
    case 20:
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b[0x43] != 5) {
                func_003C3A10_00350750(moby, 5, 0, 8);
            }
            pvars->i[0xA8 / 4] &= ~0x400;
        }
        func_L01_0045A9F0(moby);
        if (moby->b[0x60] & 2) {
            func_L01_004450F0_00350750(moby, 8, 3);
            if (moby->b[0x43] != 4) {
                func_003C3A10_00350750(moby, 4, func_00382498(0, 0xA), 0);
            }
        }
        break;
    case 24: {
        f32 t;
        if (func_L01_004561B8(moby) != 0) {
            if (moby->b[0x43] != 4) {
                func_003C3A10_00350750(moby, 4, 0, 5);
            }
            pvars->f[0x300 / 4] = 0.0800000057f;
        }
        pvars->f[0x300 / 4] += D_L01_001DD4D0;
        t = 1.0f - (pvars->f[0x300 / 4] + 0.0800000057f) / 0.160000011f;
        *(u128_t *)&s30 = pvars->q[0x2F0 / 16];
        *(u128_t *)&s40 = pvars->q[0x320 / 16];
        func_003C4098(&s20, &s30, &s40, t);
        s20.z = moby->f[0x18 / 4] + pvars->f[0x300 / 4];
        moby->f[0xF4 / 4] = t * 1.57079637f;
        vec_sub_ab(&s30, &s20, &moby->q[1]);
        func_L01_0045AA30(moby, &s30);
        if (t >= 1.0f) {
            func_L01_004450F0_00350750(moby, 0x19, -1);
        }
        break;
    }
    case 25:
        if (func_L01_004561B8(moby) != 0) {
            moby->q[1] = pvars->q[0x320 / 16];
            moby->f[0xF4 / 4] = 1.57079637f;
            if (func_00382468(0xA) == 0) {
                if (moby->b[0x43] != 9) {
                    func_003C3A10_00350750(moby, 9, 0, 5);
                }
            } else if (moby->b[0x43] != 0xB) {
                func_003C3A10_00350750(moby, 0xB, 0, 5);
            }
            pvars->f[0x328 / 4] = func_003C3D30(&pvars->b[0x320], 0, 0, 0.5f);
            func_L01_0044E318(moby, &pvars->b[0x480]);
            func_L01_0044E340(&pvars->b[0x480], 0x20, 1, D_L01_001DD4D4);
            func_L01_0044E340(&pvars->b[0x480], 0x18, 2, D_L01_001DD4D4);
            func_L01_0044E340(&pvars->b[0x480], 0x10, 3, D_L01_001DD4D4);
            func_L01_0044E340(&pvars->b[0x480], 8, 4, D_L01_001DD4D4);
            if (D_001D545C == 0xD) {
                func_L01_004AADE8(0x13, 0, moby, 0);
            }
        }
        pvars->f[0x300 / 4] += D_L01_001DD4D0;
        if (pvars->f[0x300 / 4] < D_L01_001DD4CC) {
            pvars->f[0x300 / 4] = D_L01_001DD4CC;
        }
        qzero(&s20);
        s20.z = pvars->f[0x300 / 4];
        func_L01_0045AA30(moby, &s20);
        func_L01_0044E468(&pvars->b[0x480], D_L01_001DD4D8);
        s30.x = func_0038D098(moby->f[0xF8 / 4]) * 0.5f;
        s30.y = func_0038D0B0(moby->f[0xF8 / 4]) * 0.5f;
        s30.z = 0.0f;
        vec_add_ba(&s30, &s30, &moby->q[1]);
        if (func_L01_00446780(moby, 0.5f, &s30, 0x2000001, 1.0f, 1.0f, 0, 1, 0) != 0
            && (u8 *)D_L01_001EAA18[0] == D_001A4BE0_00350750.ptr[0x25C0 / 4]) {
            D_001A4BE0_00350750.h[0x1DE / 2] = 0x32;
        }
        if (moby->f[0x18 / 4] <= pvars->f[0x328 / 4]) {
            func_L01_004450F0_00350750(moby, 0x1A, -1);
        }
        break;
    case 26:
        if (func_L01_004561B8(moby) != 0) {
            func_L01_0044E740(&pvars->b[0x480]);
            func_L01_00315900_00350750(moby, 0, func_L01_00353880_00350750);
        }
        break;
    }
    vec_sub_ab(&s20, &previous_position, &moby->q[1]);
    /* Count up when it moved less than half of pvars +0x98 (probably its top speed), down
       otherwise. */
    if (func_0038CEA8(&s20) < pvars->f[0x98 / 4] * 0.5f) {
        pvars->i[0x3A0 / 4]++;
    } else {
        pvars->i[0x3A0 / 4]--;
    }
    func_L01_003535F0_00350750(moby);
}
/* localdecomp:end func_L01_00350750 */

/* localdecomp:start func_L01_00352950 */
extern void func_L01_00353880_00352950(s32 a);
extern void func_L01_003536A0(M_00352B58 *o);
extern void func_L01_003534C0(M_352978 *m);
extern s32 func_L01_00352E60(S_351E18m *m);
extern void func_003C7C38(S_351E18m *m);
extern f32 func_L01_0040E548(void *a, void *b);
extern void func_L01_004472C0(S_351E18m *m);
extern void func_L01_00315900(S_351E18m *m, s32 a, void *b);
extern void func_L01_00452860(S_351E18m *m, void *a, s32 b);
extern s32 func_L01_00452F78(S_351E18m *m, s32 a, s32 b, s32 c);
extern void func_L01_00456BD0(S_351E18m *m, s32 a);
extern void func_L01_00456C98(S_351E18m *m, s32 a1, f32 f12, f32 f13, void *a2, s32 a3, s32 t0, s32 t1, f32 f14, s32 t2, s32 t3, s32 s0, s32 s8);
extern s32 D_001D545C;
extern s32 D_L01_001DFB40;
extern u8 D_L01_001E2A40[];
/* Damage and awareness step run first in the One-Eyed Tyhrranoid's update. It initializes the
   moby, handles death, leaving the level bounds, infection and target search, and returns 1 when
   the rest of the update must be skipped. */
s32 func_L01_00352950(S_351E18m *moby) {
    S_351E18v *pvars = moby->x68;
    s32 i;
    s32 j;

    if (moby->x20 == 0 && func_L01_00352E60(moby) != 0) {
        return 1;
    }
    if (pvars->x30 > 0.0f) {
        for (i = 0; i < 8; i++) {
            if (pvars->x3F0[i] != 0) {
                pvars->x3F0[i]->x98 = pvars->x3F0[i]->x24->x10;
                func_003C7C38(pvars->x3F0[i]);
            }
        }
    }
    if ((moby->x34 ^ 1) & 1) {
        if (moby->x31 != 0 && func_L01_0040E548(D_L01_001E2A40, &moby->x10) < 576.0f) {
            func_L01_004472C0(moby);
            moby->x6F = 22;
        }
    }
    if (pvars->x3E == 2) {
        ((void (*)(S_351E18m *moby))func_L01_003534C0)(moby);
        return 1;
    }
    if (moby->x18 <= 79.0f && pvars->x240 != 0 && D_001D545C == 1) {
        ((void (*)(S_351E18m *moby))func_L01_003534C0)(moby);
        func_L01_00315900(moby, 0, ((void (*)(void))func_L01_00353880_00352950));
        return 1;
    }
    if (moby->x10 < 2.0f || moby->x10 > 1021.0f || moby->x14 < 2.0f || moby->x14 > 1021.0f || moby->x18 < 2.0f || moby->x18 > 1021.0f) {
        return 1;
    }
    func_L01_00452860(moby, &pvars->x30, 0);
    if (func_L01_00452F78(moby, 0, 0, 0) != 0) {
        for (j = 0; j < 8; j++) {
            if (pvars->x3F0[j] != 0) {
                pvars->x3F0[j]->x98 = 0;
                func_003C7C38(pvars->x3F0[j]);
            }
        }
        ((void (*)(S_351E18m *moby))func_L01_003536A0)(moby);
    }
    if (pvars->x5E != 0) {
        ((void (*)(S_351E18m *moby))func_L01_003534C0)(moby);
        return 1;
    }
    if (((*(unsigned long *)&moby->x30 & 0x104100000000UL) != 0x4100000000UL || moby->x98 != 0) && pvars->x30 > 0.0f && moby->x95 != 0) {
        if (pvars->x5F != 0) {
            func_L01_00456BD0(moby, 5);
        } else if (D_001D545C != 9 || (u8)(moby->x95 - 3) < 2) {
            func_L01_00456BD0(moby, 3);
        }
    }
    if ((moby->xB2 + 8) % 8 != D_L01_001DFB40 % 8) {
        return 0;
    }
    if (pvars->x5F != 0) {
        if (moby->x95 == 1) {
            func_L01_00456C98(moby, pvars->x2D0, pvars->x2D4, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 3, 0, 0, 0);
        } else {
            func_L01_00456C98(moby, pvars->x2D8, pvars->x2DC, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 3, 0, 0, 0);
        }
    } else if (moby->x95 == 1 || (moby->x95 == 7 && (pvars->x340 & 0xFFFFFFFF00000000UL))) {
        if (pvars->x3E4 != 0) {
            func_L01_00456C98(moby, pvars->x2D0, pvars->x2D4, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 2, 0, 0, 0);
        } else {
            func_L01_00456C98(moby, pvars->x2D0, pvars->x2D4, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 1, pvars->x5E4 != 0, 0, 0);
        }
    } else {
        if (pvars->x3E4 != 0) {
            func_L01_00456C98(moby, pvars->x2D8, pvars->x2DC, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 2, 0, 0, 0);
        } else {
            func_L01_00456C98(moby, pvars->x2D8, pvars->x2DC, 10.0f, pvars->x310, 0, 0, 0, 1.0f, 1, pvars->x5E4 != 0, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00352950 */

/* localdecomp:start func_L01_00352E60 */
typedef int u128_00352E60 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x34];
    u16 x34;
    u8 pad36[0x62];
    s32 x98;
    u8 pad9C[0x0E];
    s16 xAA;
    u8 padAC[0x54];
} E_00352E60;
extern s32 func_00382498(s32, s32);
extern void func_L01_00459218(u8 *, u8 *, s32, u8 *);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_0045BD78(u8 *, f32, f32, f32, f32);
extern Cls_00352C58 *func_L01_0043B548(s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_004AA7E8(u8 *, s32);
extern s32 D_001D545C;
extern u8 *D_L01_001E001C;
extern u8 *D_L01_001E0020;

typedef struct {
    u8 pad0[0x17C];
    f32 f17C, f180, f184, f188, f18C;
    u8 pad190[0x10];
    f32 f1A0;
    u8 pad1A4[5];
    u8 b1A9;
    s16 h1AA;
    u8 pad1AC[0x2C];
    u8 b1D8, b1D9, b1DA, b1DB;
} T_00352E60;

/* First-frame setup of the One-Eyed Tyhrranoid: random scale and health, up to eight
   nearby-class mobys (classes 0x1BAF, 0x1BBE, 0x1E8D) hidden and remembered, movement and attack
   settings, and the starting state. Always returns 0. */
s32 func_L01_00352E60(S_351E18m *m) {
    u8 *moby = (u8 *)m;
    u8 *pvars = *(u8 **)(moby + 0x68);
    T_00352E60 *state = (T_00352E60 *)pvars;
    E_00352E60 *other;
    s32 helper_count;
    s32 k;
    f32 a, b, r;
    Cls_00352C58 *t;
    u8 **helpers;
    u8 *nav_block;
    u8 *path_slot;
    if (func_00382468(2)) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    moby[0x30] = 0x40;
    helper_count = 0;
    nav_block = pvars + 0x410;
    path_slot = pvars + 0x3E8;
    r = func_003824E0(1.25f, 1.5f);
    helpers = (u8 **)(pvars + 0x3F0);
    *(f32 *)(pvars + 0x5D4) = r;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24) * r;
    *(s16 *)(pvars + 0x5DC) = 0x19;
    *(s16 *)(pvars + 0x5DE) = 0;
    for (k = 7; k >= 0; k--) {
        helpers[k] = 0;
    }
    for (other = (E_00352E60 *)D_L01_001E001C; (u8 *)other < D_L01_001E0020; other++) {
        if (other->xAA == 0x1BAF || other->xAA == 0x1BBE || other->xAA == 0x1E8D) {
            helpers[helper_count] = (u8 *)other;
            other->x98 = 0;
            other->x34 = (other->x34 | 0x41) & 0xEFFF;
            func_L01_004AA7E8((u8 *)other, 1);
            helper_count++;
            if (helper_count >= 8) {
                break;
            }
        }
    }
    if (*(s32 *)(pvars + 0x240) != 0 && D_001D545C == 1) {
        *(s32 *)(pvars + 0x478) = D_001D545C;
    } else {
        *(s32 *)(pvars + 0x478) = 0;
    }
    *(s32 *)(pvars + 0x3E8) = 0;
    func_L01_00459218(moby, nav_block, 12, path_slot);
    *(u128_00352E60 *)(pvars + 0x2F0) = *(u128_00352E60 *)(moby + 0x10);
    *(u128_00352E60 *)(pvars + 0x310) = *(u128_00352E60 *)(moby + 0x10);
    *(f32 *)(pvars + 0x308) = func_L01_00443A18(0.0f, 15.0f) * 0.01745329238474369f;
    pvars[0x170] = 0x10;
    pvars[0x1A8] = 4;
    *(f32 *)(pvars + 0x190) = 0.5f;
    *(f32 *)(pvars + 0x194) = 0.5f;
    *(f32 *)(pvars + 0x19C) = 0.15f;
    pvars[0x1D7] = 1;
    if (func_00382468(2)) {
        pvars[0x176] = 7;
        pvars[0x1D3] = 0x11;
        pvars[0x1D2] = 0xB;
    } else {
        pvars[0x176] = 8;
        pvars[0x1D3] = 0x13;
        pvars[0x1D2] = 0xA;
    }
    state->f17C = 0.3f;
    state->f180 = 0.020000001415610313f;
    state->f184 = 0.010000000707805157f;
    state->f188 = 0.014000000432133675f;
    state->f18C = 0.000800000037997961f;
    state->b1DA = 4;
    state->b1DB = 0xFF;
    state->b1D8 = 0;
    state->b1D9 = 0;
    state->b1A9 = 1;
    state->f1A0 = m->x18 - 10.0f;
    if (D_001D545C == 12) {
        state->h1AA = 0x280B;
    }
    b = 0.5f;
    a = 1.0f;
    *(f32 *)(pvars + 0x78) = b;
    *(f32 *)(pvars + 0x7C) = a;
    *(f32 *)(pvars + 0x70) = 0.4f;
    *(f32 *)(pvars + 0x74) = 0.25f;
    *(f32 *)(pvars + 0x80) = 1.3962633609771729f;
    *(f32 *)(pvars + 0xA0) = 0.3490658402442932f;
    *(f32 *)(pvars + 0x9C) = 0.002f;
    func_L01_0045BD78(moby, 0.004800000227987766f, 0.08000000566244125f, 0.005026548635214567f, 0.12566371262073517f);
    pvars[0x58] = 0x14;
    pvars[0x5A] = 0xE;
    if (*(s16 *)(pvars + 0x34) == 0) {
        *(f32 *)(pvars + 0x30) = a;
        *(s16 *)(pvars + 0x34) = 1;
    }
    *(f32 *)(pvars + 0x40) = b;
    pvars[0x38] = 0;
    pvars[0x39] = 1;
    pvars[0x3E] = 1;
    pvars[0x5E] = 0;
    pvars[0x5F] = 0;
    *(s32 *)(pvars + 0x2E0) = 0;
    *(s16 *)(pvars + 0x2E4) = 0;
    *(s16 *)(pvars + 0x2E6) = 0;
    *(s32 *)(pvars + 0x2E8) = 0;
    *(s32 *)(pvars + 0x330) = 0;
    if (*(s32 *)(pvars + 0x47C) != 0) {
        pvars[0x3F] = 0;
        pvars[0x64] = 0;
    }
    if (*(f32 *)(pvars + 0x2DC) < *(f32 *)(pvars + 0x2D4)) {
        *(f32 *)(pvars + 0x2DC) = *(f32 *)(pvars + 0x2D4) + *(f32 *)(pvars + 0x2D4);
    }
    if (*(s32 *)(pvars + 0x240) != 0) {
        moby[0x62] = 0;
    }
    if (D_001D545C == 1) {
        s32 h = *(s16 *)(moby + 0xB2);
        if (h == 10) {
            moby[0x62] = 0;
        } else if (h == 12 || h == 14 || h == 16 || h == 0x255 || h == 0x256) {
            moby[0x62] = 0;
        }
    }
    if (*(s32 *)(pvars + 0x240) > 0) {
        t = func_L01_0043B548(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x240) = -1;
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        pvars[0x24E] = 0x11;
        pvars[0x24F] = 5;
        t->f0(moby);
    } else if (*(s16 *)(pvars + 0x346) != 0 || *(s32 *)(pvars + 0x47C) != 0) {
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        func_L01_004450F0(moby, 0x12, 7);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
        *(s16 *)(pvars + 0x2E6) = 0xF;
    } else if (*(s16 *)(pvars + 0x344) != 0) {
        func_L01_004450F0(moby, 0x12, 7);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
    } else if (*(s32 *)(pvars + 0x334) != -1) {
        func_L01_004450F0(moby, 1, 0);
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, func_00382498(0, 10), 0);
        }
    } else {
        func_L01_004450F0(moby, 4, 1);
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, func_00382498(0, 10), 0);
        }
        if (*(s32 *)(pvars + 0x340) != 0) {
            s32 x = func_00382498(0, 7);
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, x << 1, 0);
            }
            func_L01_004450F0(moby, 2, -1);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_00352E60 */

/* localdecomp:start func_L01_003534C0 */



extern s32 D_001D545C;
extern s32 D_L01_001D67AC;
extern s32 D_L01_001D67B4;
extern s32 D_L01_001D67C0;
extern void func_L01_00459C50(s32 id);
extern void func_L01_004443E8(M_352978 *m, s32 a, s32 b);

/* Run when a One-Eyed Tyhrranoid dies: reports the kill for weapon experience (unless pvars
   +0x47C is set) and counts the kills that unlock skill points on levels 4, 12 and 18. */
void func_L01_003534C0(M_352978 *moby) {
    V_352978 *pvars = moby->pVar;

    if (pvars->w1148 == 0) {
        func_L01_004443E8(moby, 0, 3);
    }
    if (D_001D545C == 4 && pvars->target != 0 &&
        (pvars->target->h170 == 6238 || pvars->target->h170 == 4545)) {
        if (++D_L01_001D67AC >= 25) {
            func_L01_00459C50(6);
        }
    } else if (D_001D545C == 12 && pvars->target != 0 && pvars->b71 == 9) {
        if (++D_L01_001D67B4 >= 20) {
            func_L01_00459C50(15);
        }
    } else if (D_001D545C == 18 && pvars->target != 0 &&
               (pvars->target->h170 == 6238 || pvars->target->h170 == 4545)) {
        if (++D_L01_001D67C0 >= 20) {
            func_L01_00459C50(21);
        }
    }
}
/* localdecomp:end func_L01_003534C0 */

/* localdecomp:start func_L01_003535F0 */
extern void func_003C7C38(S_351E18m *m);
extern void func_0038CAD0(void *);
extern void func_0038CB00(void *);
extern void func_L01_00451DF8(u8 *, void *, s32, s32, f32);

/* End-of-frame housekeeping: ticks the two timers at pvars +0x2E0 and +0x2E4, clears the
   collision of the remembered helper mobys, advances the frame count at moby +0x96 and drives
   the joint layer at pvars +0x250. */
void func_L01_003535F0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);
    u8 **helpers;
    s32 i;

    func_0038CAD0(pvars + 736);
    helpers = (u8 **)(pvars + 1008);
    func_0038CB00(pvars + 740);
    for (i = 0; i < 8; i++) {
        if (helpers[i] != 0) {
            *(s32 *)(helpers[i] + 152) = 0;
            ((void (*)(u8 *))func_003C7C38)(helpers[i]);
        }
    }
    if (*(u16 *)(moby + 150) < 0xFFFF) {
        *(u16 *)(moby + 150) += 1;
    }
    func_L01_00451DF8(moby, pvars + 592, 2, 1, 2.5f);
}
/* localdecomp:end func_L01_003535F0 */

/* localdecomp:start func_L01_003536A0 */


extern u16 *D_L01_0021DE20[];
extern u8 *D_L01_001E001C;
extern s32 D_L01_001E0058;

extern void func_L01_00456230(M_00352B58 *, s32);

/* Alerts the moby's group: marks it triggered, then walks the group's moby list and sets the
   alert flag in the pvars of every member of its own class and of classes 0x16E4 and 0x16E5. */
void func_L01_003536A0(M_00352B58 *moby) {
    u16 *entry;
    M_00352B58 *member;

    if (moby->x21 == 255) {
        return;
    }
    func_L01_00456230(moby, 1);
    entry = D_L01_0021DE20[moby->x21];
    while (moby->x21 != 255 && moby->x21 <= D_L01_001E0058 && entry != 0
           && ((s16)entry[-1] >= 0 || entry == D_L01_0021DE20[moby->x21])) {
        member = (M_00352B58 *)(D_L01_001E001C + ((*entry & 0x7FFF) << 8));
        if (member == 0) {
            return;
        }
        if (member->xAA == moby->xAA) {
            member->x68->x2E8 = 1;
        } else if (member->xAA == 5861) {
            member->x68->x2F8 = 1;
        } else if (member->xAA == 5860) {
            member->x68->x2F8 = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003536A0 */

/* localdecomp:start func_L01_003537A0 */

extern Cls_00352C58 *func_L01_0043B548(s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_L01_004AA7E8(u8 *, s32);
extern void func_003C2880(u8 *);

/* Takes the One-Eyed Tyhrranoid out of play. With pvars +0x240 set it calls the class 0x19E1
   interface (and its second entry too when the flag argument is set); with pvars +0x47C set it
   only hides the moby in state 18; otherwise it removes it. */
void func_L01_003537A0(u8 *moby, s32 second_call) {
    u8 *pvars = *(u8 **)(moby + 104);
    if (*(s32 *)(pvars + 576) != 0) {
        Cls_00352C58 *vtable = func_L01_0043B548(6625, 108);
        vtable->f0(moby);
        if (second_call != 0) {
            vtable->f4(moby);
        }
    } else if (*(s32 *)(pvars + 1148) != 0) {
        if (moby[67] != 0) {
            func_003C3A10(moby, 0, 0, 0);
        }
        func_L01_004450F0(moby, 18, 7);
        *(s32 *)(moby + 152) = 0;
        *(u16 *)(moby + 52) = (*(u16 *)(moby + 52) | 0x41) & 0xEFFF;
        func_L01_004AA7E8(moby, 1);
    } else {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L01_003537A0 */

/* localdecomp:start func_L01_00353880 */
extern void func_L01_003537A0_00353880(u8 *a0, s32 a1);
/* Death-list callback: removes the One-Eyed Tyhrranoid with func_L01_003537A0, including the
   second interface call. */
void func_L01_00353880(s32 moby) {
    ((s32 * (*)())func_L01_003537A0_00353880)(moby, 1);
}
/* localdecomp:end func_L01_00353880 */

/* localdecomp:start func_L01_003538A0 */
typedef struct {
    u8 pad0[0x20];
    u8 x20;
    u8 pad21[0xAA - 0x21];
    s16 xAA;
} M_003538A0;
extern s32 D_L01_001E0058_003538A0;
__asm__(".extern D_L01_001E0058_003538A0, 16");
extern u8 *D_L01_001E001C_003538A0;
__asm__(".extern D_L01_001E001C_003538A0, 16");

/* Returns the first One-Eyed Tyhrranoid in state 18 (hidden) of moby group id, or 0 when there
   is none. */
M_003538A0 *func_L01_003538A0(s32 id) {
    u16 *entry;
    M_003538A0 *member;

    entry = D_L01_0021DE20[id];
    if ((id & 0xFF) != 0xFF && id <= D_L01_001E0058_003538A0 && entry != 0) {
        do {
            member = (M_003538A0 *)(D_L01_001E001C_003538A0 + ((*entry & 0x7FFF) << 8));
            if (member == 0) {
                break;
            }
            if (member->xAA == 0x16BD && member->x20 == 0x12) {
                return member;
            }
            entry++;
            if ((id & 0xFF) == 0xFF || id > D_L01_001E0058_003538A0 || entry == 0) {
                break;
            }
        } while ((s16)entry[-1] >= 0 || entry == D_L01_0021DE20[id]);
    }
    return 0;
}
/* localdecomp:end func_L01_003538A0 */

/* localdecomp:start func_L01_00353970 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_353970;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } C_353970;
typedef struct Q_353970 { char p0[0x24]; C_353970 *f24; char p28[4]; f32 f2c; char p30[4]; u16 f34; char p36[0x32]; struct P_353970 *f68; char p6c[0x2c]; s32 f98; } Q_353970;
typedef struct { char p0[0x10]; W4_353970 f10; char p1[0xa0]; W4_353970 fC0; char p2[0x20]; W4_353970 fF0; } R_353970;
typedef struct P_353970 { char p0[0xF8]; s32 f0F8; s32 f0FC; s32 f100; char p1[0x14]; f32 f118; char p2[0x2C]; s32 f148; char p3[0x1FC]; s32 f348; f32 f34C; } P_353970;
extern f32 D_L01_001DD4C0; __asm__(".extern D_L01_001DD4C0, 4");
extern f32 D_L01_001DD4B0; __asm__(".extern D_L01_001DD4B0, 4");
extern f32 D_L01_001DD4B4; __asm__(".extern D_L01_001DD4B4, 4");
extern void func_0038D308(void *a, void *b);
extern void func_0038CE20(f32 f, void *a, void *b);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C3938(void *o, s32 a, s32 b);

/* Puts a One-Eyed Tyhrranoid at position facing yaw and sends it leaping out of source: it is
   shown small, given forward and upward speed, and put in state 19 with animation 9. */
void func_L01_00353970(Q_353970 *moby, W4_353970 *position, s32 source, f32 yaw) {
    W4_353970 rotation;
    P_353970 *pvars;
    qzero(&rotation);
    pvars = moby->f68;
    rotation.z = yaw;
    ((R_353970 *)moby)->f10 = *position;
    ((R_353970 *)moby)->fF0 = rotation;
    func_0038D308((char *)moby + 0xC0, &rotation);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->f34C = D_L01_001DD4C0;
    moby->f2c = moby->f24->f24 * D_L01_001DD4C0 * *(f32 *)((char *)pvars + 0x5D4);
    pvars->f348 = source;
    func_0038CE20(D_L01_001DD4B0, (char *)pvars + 0x110, (char *)moby + 0xC0);
    pvars->f118 = D_L01_001DD4B4;
    pvars->f148 = -1;
    pvars->f100 = 0;
    pvars->f0F8 = 0;
    pvars->f0FC = 0;
    qzero((char *)pvars + 0xC0);
    func_L01_004450F0(moby, 0x13, 6);
    func_003C3938(moby, 9, 0);
}
/* localdecomp:end func_L01_00353970 */

/* localdecomp:start func_L01_00353A78 */
/* Clears the moby pointer at pvars +0x348. */
void func_L01_00353A78(u8 *moby) {
    *(int *)(*(u8 **)(moby + 104) + 840) = 0;
}
/* localdecomp:end func_L01_00353A78 */

/* localdecomp:start func_L01_00353A88 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) W4_353A88;
typedef struct { char p0[0x10]; s32 f10; char p1[0x10]; f32 f24; char p2[0x1c]; u16 f44; } C_353A88;
typedef struct Q_353A88 { char p0[0x24]; C_353A88 *f24; char p28[4]; f32 f2c; char p30[4]; u16 f34; char p36[0x32]; struct P_353A88 *f68; char p6c[0x2c]; s32 f98; } Q_353A88;
typedef struct { char p0[0x10]; W4_353A88 f10; char p1[0xa0]; W4_353A88 fC0; char p2[0x20]; W4_353A88 fF0; } R_353A88;
typedef struct P_353A88 { char p0[0xF8]; s32 f0F8; s32 f0FC; f32 f100; char p1[0x14]; f32 f118; char p2[0x2C]; s32 f148; char p3[0x1FC]; s32 f348; f32 f34C; } P_353A88;
extern f32 D_L01_001DD4C8; __asm__(".extern D_L01_001DD4C8, 4");
extern f32 D_L01_001DD4B8; __asm__(".extern D_L01_001DD4B8, 4");
extern f32 D_L01_001DD4BC; __asm__(".extern D_L01_001DD4BC, 4");
extern void func_0038D308(void *a, void *b);
extern void func_0038CE20(f32 f, void *a, void *b);
extern f32 func_L01_00443A18(f32, f32);
extern void func_L01_004450F0(u8 *, s32, s32);
extern void func_003C3938(void *o, s32 a, s32 b);

/* Puts a One-Eyed Tyhrranoid at position facing yaw and starts a leap with a slightly random
   upward speed (state 19, animation 9). */
void func_L01_00353A88(Q_353A88 *moby, W4_353A88 *position, f32 yaw) {
    W4_353A88 rotation;
    P_353A88 *pvars;
    f32 zero = 0.0f;
    qzero(&rotation);
    pvars = moby->f68;
    rotation.z = yaw;
    ((R_353A88 *)moby)->f10 = *position;
    ((R_353A88 *)moby)->fF0 = rotation;
    func_0038D308((char *)moby + 0xC0, &rotation);
    moby->f34 = (moby->f34 & 0xFFBE);
    moby->f34 |= moby->f24->f44 & 0x1000;
    moby->f98 = moby->f24->f10;
    pvars->f34C = D_L01_001DD4C8;
    moby->f2c = moby->f24->f24 * D_L01_001DD4C8 * *(f32 *)((char *)pvars + 0x5D4);
    pvars->f348 = 0;
    func_0038CE20(D_L01_001DD4B8, (char *)pvars + 0x110, (char *)moby + 0xC0);
    pvars->f118 = D_L01_001DD4BC + func_L01_00443A18(zero, 0.03f);
    pvars->f148 = -1;
    pvars->f100 = zero;
    pvars->f0F8 = 0;
    pvars->f0FC = 0;
    qzero((char *)pvars + 0xC0);
    func_L01_004450F0((u8 *)moby, 0x13, 6);
    func_003C3938(moby, 9, 0);
}
/* localdecomp:end func_L01_00353A88 */

/* localdecomp:start func_L01_00353BA8 */
extern void func_003C3A10(u8 *a0, s32 a1, s32 a2, s32 a3);
/* Copies the settings in the source's pvars (ranges, path and group indices, and more) into the
   moby's pvars, picks the flag at +0x344 or +0x346 from the moby at pvars +0x248, and restarts
   animation 0. */
void func_L01_00353BA8(u8 *moby, u8 *source) {
    u8 *source_vars = *(u8 **)(source + 104);
    u8 *pvars = *(u8 **)(moby + 104);
    u8 *linked_vars = *(u8 **)(*(u8 **)(pvars + 584) + 104);
    s32 mode;
    *(s32 *)(pvars + 720) = *(s32 *)(source_vars + 0);
    if (*(f32 *)(source_vars + 4) > 0.0f) {
        *(f32 *)(pvars + 724) = *(f32 *)(source_vars + 4);
    }
    *(s32 *)(pvars + 728) = *(s32 *)(source_vars + 8);
    if (*(f32 *)(source_vars + 12) > 0.0f) {
        *(f32 *)(pvars + 732) = *(f32 *)(source_vars + 12);
    }
    *(s32 *)(pvars + 824) = *(s32 *)(source_vars + 16);
    *(s32 *)(pvars + 828) = *(s32 *)(source_vars + 24);
    *(s32 *)(pvars + 832) = *(s32 *)(source_vars + 28);
    *(s32 *)(pvars + 1508) = *(s32 *)(source_vars + 136);
    *(s16 *)(pvars + 838) = 0;
    *(s16 *)(pvars + 836) = 0;
    mode = *(s32 *)(linked_vars + 120);
    if (mode != 0) {
        if (mode == 2) {
            *(s16 *)(pvars + 838) = 1;
        } else {
            *(s16 *)(pvars + 836) = 1;
        }
    }
    if (moby[67] != 0) {
        func_003C3A10(moby, 0, 0, 0);
    }
}
/* localdecomp:end func_L01_00353BA8 */

/* localdecomp:start func_L01_00353C68 */
/* Returns 0.4. */
f32 func_L01_00353C68(void) {
    return 0.4f;
}
/* localdecomp:end func_L01_00353C68 */

/* localdecomp:start func_L01_00353C80 */
extern void func_L01_003537A0_00353C80(u8 *a0, s32 a1);
extern void func_L01_00353C80(void *p);
extern void func_L01_00353C80(void *);

 
/* Removes the One-Eyed Tyhrranoid with func_L01_003537A0, without the second interface call. */
void func_L01_00353C80(void *moby) {
    ((void (*)(void *, s32))func_L01_003537A0_00353C80)(moby, 0);
}
/* localdecomp:end func_L01_00353C80 */

/* localdecomp:start func_L01_00353CA0 */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V353CA0;

extern s32 func_00382498(s32, s32);
extern void func_003C3A10(u8 *, s32, s32, s32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern void func_L01_004450F0_00353CA0(u8 *, s32, s32);
extern void func_L01_00409598_00353CA0(void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);

/* Warps a One-Eyed Tyhrranoid to position: restores its collision and animation, drops it to the
   ground, enters state 24 or 2 and plays the warp effect. */
void func_L01_00353CA0(u8 *moby, V353CA0 *target) {
    u8 *class_data;
    V353CA0 *position = (V353CA0 *)(moby + 0x10);
    V353CA0 copy = *target;

    *position = copy;
    *(u16 *)(moby + 0x34) &= 0xFFBC;
    class_data = *(u8 **)(moby + 0x24);
    *(u16 *)(moby + 0x34) |= *(u16 *)(class_data + 0x44) & 0x1000;
    *(s32 *)(moby + 0x98) = *(s32 *)(class_data + 0x10);
    if (moby[0x43] != 0) {
        func_003C3A10(moby, 0, func_00382498(0, 10), 0);
    }
    *(f32 *)(moby + 0x18) = func_003C3D30(position, 0, 0, 0.5f);
    if (moby[0x95] == 9) {
        func_L01_004450F0_00353CA0(moby, 0x18, -1);
    } else {
        func_L01_004450F0_00353CA0(moby, 2, 1);
    }
    moby[0x31] = 0;
    *(u16 *)(moby + 0x34) |= 1;
    func_L01_00409598_00353CA0(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0x80FF40, 0x108F10);
}
/* localdecomp:end func_L01_00353CA0 */

/* localdecomp:start func_L01_00353DC8 */
extern f32 func_L01_0040E548(void *a, void *b);

/* Returns 1 when target is the Tyhrra-Guise (class 0x173B) within 5 units of the moby and
   playing animation 18. */
s32 func_L01_00353DC8(u8 *moby, u8 *target) {
    s32 sees = 0;
    if (target != 0 && moby != 0 && *(s16 *)(target + 170) == 5947) {
        if (((f32 (*)(u8 *moby, u8 *target))func_L01_0040E548)(target + 16, moby + 16) < 25.0f) {
            sees = target[67] == 18;
        }
    }
    return sees;
}
/* localdecomp:end func_L01_00353DC8 */

LINKER_REMNANT("asm/levels", func_L01_00353E50);

/* localdecomp:start func_L01_00353E58 */
__asm__(".extern D_L01_001DD5F0, 8");
__asm__(".extern D_L01_001DD610, 8");
extern int D_L01_001DD5F0[2];
extern int D_L01_001DD610[2];

/* Returns one of two data blocks by selector and writes its length in bytes (0x1C for selector
   1, 0xC for 2) to size. Returns 0 for any other selector. */
void *func_L01_00353E58(int a0, int selector, int *size) {
    switch (selector) {
    case 1:
        *size = 0x1C;
        return D_L01_001DD5F0;
    case 2:
        *size = 0xC;
        return D_L01_001DD610;
    }
    return 0;
}
/* localdecomp:end func_L01_00353E58 */
