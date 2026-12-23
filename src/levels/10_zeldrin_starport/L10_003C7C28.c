#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L10_003C7C28 */
__asm__(".extern D_L10_001DE91C, 4");
extern f32 D_L10_001DE91C;
extern u8 D_001A30B0[];
extern u8 D_L10_001D66B0[8];
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern f32 func_0038DB48(f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 *func_L01_00452460(void *, s32, s32);
extern void func_003C2880(void *);

/* Update for a spinning breakable: keeps a looping sound and turns about its second axis with
   increasing angle. On damage it stops the sound, throws debris, leaves a class 0x1EC9 moby in
   its place and removes itself. */
void func_L10_003C7C28(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 sound_slot;
    u8 *slot;

    {
        s32 k = pvars[0];
        if (k == -1 || *(u8 **)((slot = D_001A30B0 + (k << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
            pvars[0] = func_003A52A0(1, 4, moby);
        }
    }
    *(f32 *)(moby + 0xF4) = func_0038DB48(*(f32 *)(moby + 0xF4) + D_L10_001DE91C);
    if (func_L01_00447490(moby, -1, 0) != 0) {
        sound_slot = pvars[0];
        if (sound_slot != -1) {
            slot = D_001A30B0 + (sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
        }
        pvars[0] = -1;
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, D_L10_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        *(s32 *)(moby + 0xF0) = 0;
        *(s32 *)(moby + 0xF8) = 0;
        func_L01_00452460(moby, 0x1EC9, 0);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C7C28 */

/* localdecomp:start func_L10_003C7DA0 */
__asm__(".extern D_L10_001DE920, 4");
extern f32 D_L10_001DE920;

/* Update for a spinning breakable: keeps a looping sound and turns about its second axis with
   decreasing angle. On damage it stops the sound, throws debris, leaves a class 0x1ECA moby in
   its place and removes itself. */
void func_L10_003C7DA0(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    s32 sound_slot;
    u8 *slot;

    {
        s32 k = pvars[0];
        if (k == -1 || *(u8 **)((slot = D_001A30B0 + (k << 7)) + 0xDC) != moby || slot[0xD0] == 0) {
            pvars[0] = func_003A52A0(1, 4, moby);
        }
    }
    *(f32 *)(moby + 0xF4) = func_0038DB48(*(f32 *)(moby + 0xF4) - D_L10_001DE920);
    if (func_L01_00447490(moby, -1, 0) != 0) {
        sound_slot = pvars[0];
        if (sound_slot != -1) {
            slot = D_001A30B0 + (sound_slot << 7);
            if (*(u8 **)(slot + 0xDC) == moby && slot[0xD0] != 0) {
                func_003A4F28(sound_slot);
            }
        }
        pvars[0] = -1;
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 0x1F, D_L10_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        *(s32 *)(moby + 0xF0) = 0;
        *(s32 *)(moby + 0xF8) = 0;
        func_L01_00452460(moby, 0x1ECA, 0);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C7DA0 */

/* localdecomp:start func_L10_003C7F18 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C7F18;
__asm__(".extern D_L10_001DE924, 4");
__asm__(".extern D_L10_001DE928, 4");
__asm__(".extern D_L10_001DE92C, 4");
extern f32 D_L10_001DE924;
extern f32 D_L10_001DE928;
extern f32 D_L10_001DE92C;
extern f32 func_003824E0(f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_00382580(void *, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00470668(void *, void *, s32, f32);

/* Throws two glare particles from the moby along the direction at pvars+0, turned by a random
   angle of up to 45 degrees about the moby's second axis and jittered. */
void func_L10_003C7F18(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C7F18 direction;
    V4_3C7F18 origin;
    V4_3C7F18 velocity;
    s32 i;
    f32 angle;

    angle = func_003824E0(0.7853982f, -0.7853982f);
    func_0038D890(&direction, pvars, moby + 0xD0, angle);
    origin = *(V4_3C7F18 *)(moby + 0x10);
    for (i = 0; i < 2; i++) {
        func_00382580(&velocity, D_L10_001DE924, D_L10_001DE924);
        vec_add_ab(&velocity, &velocity, &direction);
        func_0038CE20(&velocity, &velocity, func_003824E0(D_L10_001DE928 * 0.75f, D_L10_001DE928 * 1.25f) * 0.020000001f);
        func_L01_00470668(&origin, &velocity, 0x32, D_L10_001DE92C * 0.00040000002f);
    }
}
/* localdecomp:end func_L10_003C7F18 */

/* localdecomp:start func_L10_003C8048 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C8048;
__asm__(".extern D_L10_001DE930, 4");
__asm__(".extern D_L10_001DE934, 4");
__asm__(".extern D_L10_001DE938, 4");
extern f32 D_L10_001DE930;
extern s32 D_L10_001DE934;
extern s32 D_L10_001DE938;
extern u8 D_001A4C60[];
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L01_00451E78(void *, s32, f32);
extern s32 func_00382468(s32);
extern void func_L10_003C7F18(u8 *);
extern f32 func_0038DB48(f32);

/* Update for a short-lived spinning object: picks a spark direction facing the hero's side, then
   tumbles about its second axis with increasing angle, slowing as its 200 to 400 frame life (at
   60 Hz) runs out and throwing sparks early on. Drops bolts when the time is up. */
void func_L10_003C8048(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C8048 to_hero;
    s32 duration;
    f32 remaining;

    switch (moby[0x20]) {
    case 0:
        vec_sub_ba(&to_hero, D_001A4C60, moby + 0x10);
        if (func_0038CE68(&to_hero, moby + 0xE0) > 0.0f) {
            *(V4_3C8048 *)pvars = *(V4_3C8048 *)(moby + 0xE0);
        } else {
            func_0038CE20(pvars, moby + 0xE0, -1.0f);
        }
        duration = func_00382498(200, 400);
        *(s32 *)(pvars + 0x14) = 0;
        *(s32 *)(pvars + 0x1C) = duration;
        *(s32 *)(pvars + 0x10) = (duration * 5 + 2) / 6;
        *(f32 *)(pvars + 0x18) = func_003824E0(0.68f, 0.72000003f);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_0038CAD0(pvars + 0x10) != 0) {
            func_L01_00451E78(moby, 1, 0.0f);
            func_L01_004450F0(moby, 2, -1);
        }
        if (func_0038CAD0(pvars + 0x14) != 0) {
            remaining = (f32)*(s32 *)(pvars + 0x10) / (f32)((*(s32 *)(pvars + 0x1C) * 5 + 2) / 6);
            if (*(f32 *)(pvars + 0x18) < remaining && func_00382468(D_L10_001DE938) == 0) {
                *(s32 *)(pvars + 0x14) = (D_L10_001DE934 * 5 + 2) / 6;
                func_L10_003C7F18(moby);
            }
            *(f32 *)(moby + 0xF4) = func_0038DB48(*(f32 *)(moby + 0xF4) + D_L10_001DE930 * remaining);
        }
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C8048 */

/* localdecomp:start func_L10_003C8238 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C8238;
__asm__(".extern D_L10_001DE93C, 4");
__asm__(".extern D_L10_001DE940, 4");
__asm__(".extern D_L10_001DE944, 4");
extern f32 D_L10_001DE93C;
extern s32 D_L10_001DE940;
extern s32 D_L10_001DE944;

/* Update for a short-lived spinning object: picks a spark direction facing the hero's side, then
   tumbles about its second axis with decreasing angle, slowing as its 200 to 400 frame life (at
   60 Hz) runs out and throwing sparks early on. Drops bolts when the time is up. */
void func_L10_003C8238(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_3C8238 to_hero;
    s32 duration;
    f32 remaining;

    switch (moby[0x20]) {
    case 0:
        vec_sub_ba(&to_hero, D_001A4C60, moby + 0x10);
        if (func_0038CE68(&to_hero, moby + 0xE0) > 0.0f) {
            *(V4_3C8238 *)pvars = *(V4_3C8238 *)(moby + 0xE0);
        } else {
            func_0038CE20(pvars, moby + 0xE0, -1.0f);
        }
        duration = func_00382498(200, 400);
        *(s32 *)(pvars + 0x14) = 0;
        *(s32 *)(pvars + 0x1C) = duration;
        *(s32 *)(pvars + 0x10) = (duration * 5 + 2) / 6;
        *(f32 *)(pvars + 0x18) = func_003824E0(0.68f, 0.72000003f);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        if (func_0038CAD0(pvars + 0x10) != 0) {
            func_L01_00451E78(moby, 1, 0.0f);
            func_L01_004450F0(moby, 2, -1);
        }
        if (func_0038CAD0(pvars + 0x14) != 0) {
            remaining = (f32)*(s32 *)(pvars + 0x10) / (f32)((*(s32 *)(pvars + 0x1C) * 5 + 2) / 6);
            if (*(f32 *)(pvars + 0x18) < remaining && func_00382468(D_L10_001DE944) == 0) {
                *(s32 *)(pvars + 0x14) = (D_L10_001DE940 * 5 + 2) / 6;
                func_L10_003C7F18(moby);
            }
            *(f32 *)(moby + 0xF4) = func_0038DB48(*(f32 *)(moby + 0xF4) - D_L10_001DE93C * remaining);
        }
        break;
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L10_003C8238 */

/* localdecomp:start func_L10_003C8428 */
#include "vu0.h"
typedef int u128_t_3C8428 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3C8428;
__asm__(".extern D_L10_001DE948, 4");
__asm__(".extern D_L10_001DE94C, 4");
__asm__(".extern D_L10_001DE950, 4");
__asm__(".extern D_L10_001DE954, 4");
extern f32 D_L10_001DE948;
extern f32 D_L10_001DE94C;
extern f32 D_L10_001DE950;
extern f32 D_L10_001DE954;
extern void func_0038D000(void *, void *, void *);
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

/* Update for a breakable prop: on damage it throws debris, sprays particles from a point on it,
   sets off a small explosion, drops bolts and removes itself. */
void func_L10_003C8428(u8 *moby) {
    V4_3C8428 offset;
    V4_3C8428 temp;
    u128_t_3C8428 zero;

    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_003A52A0(0, 0, moby);
        func_L01_00451FE0(moby, 7, D_L10_001D66B0, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        zero = 0;
        *(u128_t_3C8428 *)&temp = zero;
        temp.x = D_L10_001DE948;
        temp.y = D_L10_001DE94C;
        temp.z = D_L10_001DE950;
        offset = temp;
        func_0038CE20(&offset, &offset, 6.016847f);
        *(u128_t_3C8428 *)&temp = zero;
        temp.z = -0.14000002f;
        func_L02_003E2E38(moby, &offset, 0.1f, &temp, 0x14, 0, 0, 0.18000001f, *(f32 *)(moby + 0x2C) * 9.02527f, 20.0f, 1.0f);
        func_0038CE20(&offset, &offset, *(f32 *)(moby + 0x2C));
        func_0038D000(&offset, &offset, moby + 0xC0);
        vec_add_ab(&offset, &offset, moby + 0x10);
        func_L01_003303B8(&offset, 0, 0, 0, 0, 2, 5, 0, D_L10_001DE954 * 6.016847f * *(f32 *)(moby + 0x2C), 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0x1000000, 0, 0xFFA939, 0xFFD092, 0, 0, 0, 0, 0x7FFFA939, 0x28FFD092, 0, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L10_003C8428 */

/* localdecomp:start func_L10_003C8698 */
typedef struct { u8 pad[0x30]; s32 f30; s32 f34; } S_3C8698;
extern s32 D_L10_001D6694;
extern S_3C8698 D_L10_001E5F00;
extern f32 func_0038DAB8(f32, f32);

/* In game mode 2 (probably a cutscene), turns the moby during frames 276 to 300 of cutscene 2.
   In other modes it clears the moby's hidden bits and restores its mode bit and collision from
   its class. */
void func_L10_003C8698(u8 *moby) {
    s32 mode = D_L10_001D6694;
    u8 *moby_class;

    if (mode == 2) {
        if (D_L10_001E5F00.f30 == mode && (u32)(D_L10_001E5F00.f34 - 0x114) < 0x19) {
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.12566371f);
        }
    } else {
        moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= 0xFFBE;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
    }
}
/* localdecomp:end func_L10_003C8698 */
