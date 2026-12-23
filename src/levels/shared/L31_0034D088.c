#include "common.h"

/* localdecomp:start func_L31_0034D088 */
#include "vu0.h"

typedef struct {
    u8 pad0[0xD0];
    s32 iD0;
    s32 iD4;
    u8 padD8[0xF4 - 0xD8];
    s32 iF4;
    s32 iF8;
    s32 iFC;
} S_0034D088a;

typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1C[0x68 - 0x1C];
    S_0034D088a *p68;
} S_0034D088o;

typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    void *pDC;
} S_0034D088h;

typedef struct {
    u8 pad0[0x84];
    f32 f84;
    f32 f88;
} S_0034D088k;

typedef struct {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 i28;
    s32 i2C;
} S_0034D088g;

extern s32 func_L01_004561B8(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_L03_0034B148(s32, s32, f32);
extern void func_L30_0034CCD0(void *, f32 *, f32 *, f32 *, f32 *);
extern s32 func_00382498(s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void *func_L31_003AC0B0(f32 *, f32 *, s32, f32, s32, f32, f32, f32, s32, void *);
extern void func_L31_003AC210(void *, s32, f32, s32, s32, s32, f32, f32, f32);
extern s32 func_0038CAD0(void *);
extern void func_003A4F28(s32);
extern void func_L31_0034B580(void *);

extern s32 D_L31_001DD244;
extern f32 D_L31_001DD1C8;
extern f32 D_L31_001DD1C4;
extern f32 D_L31_001DD1C0;
extern f32 D_L31_001DD318;
extern f32 D_L31_001DD1F4;
extern s32 D_L31_001DD1CC;
extern s32 D_L31_001DD1B4;
extern f32 D_L31_001DD1BC;
extern f32 D_L31_001DD1B8;
extern f32 D_L31_001DD1D0;
extern f32 D_L31_001DD1D4;
extern s32 D_L31_001DD1DC;
extern s32 D_L31_001DD1E0;
extern s32 D_L31_001DD1E4;
extern f32 D_L31_001DD1E8;
extern f32 D_L31_001DD1EC;
extern f32 D_L31_001DD1F0;
__asm__(".extern D_L31_001DD244, 4");
__asm__(".extern D_L31_001DD1C8, 4");
__asm__(".extern D_L31_001DD1C4, 4");
__asm__(".extern D_L31_001DD1C0, 4");
__asm__(".extern D_L31_001DD318, 4");
__asm__(".extern D_L31_001DD1F4, 4");
__asm__(".extern D_L31_001DD1CC, 4");
__asm__(".extern D_L31_001DD1B4, 4");
__asm__(".extern D_L31_001DD1BC, 4");
__asm__(".extern D_L31_001DD1B8, 4");
__asm__(".extern D_L31_001DD1D0, 4");
__asm__(".extern D_L31_001DD1D4, 4");
__asm__(".extern D_L31_001DD1DC, 4");
__asm__(".extern D_L31_001DD1E0, 4");
__asm__(".extern D_L31_001DD1E4, 4");
__asm__(".extern D_L31_001DD1E8, 4");
__asm__(".extern D_L31_001DD1EC, 4");
__asm__(".extern D_L31_001DD1F0, 4");
extern S_0034D088g D_L31_001E2440;
extern u8 D_001A30B0[];
extern S_0034D088k D_001A4BE0;
typedef struct {
    u8 pad0[0x80];
} S_0034D088c;

extern S_0034D088c *D_L31_001DF880;

/* The boss's rain attack: over a fixed time it drops projectiles from the top of the arena into
   up to eight randomly ordered columns, more of them as the attack goes on, while a sound plays.
   When the timer ends it moves on to the next path. */
void func_L31_0034D088(S_0034D088o *moby) {
    S_0034D088a *vars = moby->p68;
    f32 ramp;
    f32 center_x;
    f32 column_offset;
    f32 left, right, near_edge, top;
    f32 pos[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s32 skip;
    s32 column;
    void *projectile;
    S_0034D088h *sound;

    if (func_L01_004561B8(moby)) {
        vars->iD0 = 0;
        vars->iD4 = D_L31_001DD244;
        vars->iF4 = 0;
        D_L31_001E2440.f20 = 0.5f;
        D_L31_001E2440.i28 = vars->iD4;
        D_L31_001E2440.i2C = 0;
        moby->f18 = D_001A4BE0.f88 + D_L31_001DD1C8;
        if (vars->iFC == -1 || (sound = (S_0034D088h *)&D_001A30B0[vars->iFC * 0x80])->pDC != moby || !sound->bD0) {
            vars->iFC = func_003A52A0(4, 4, moby);
        }
    }
    ramp = func_L03_0034B148(vars->iD4, D_L31_001DD244, 0.0f);
    func_L30_0034CCD0(&D_L31_001DF880[vars->iF8], &left, &right, &near_edge, &top);
    center_x = (left + right) * 0.5f;
    if (vars->iD0 < (s32)(ramp * 8.0f)) {
        skip = func_00382498(0, 7 - vars->iD0);
        column = 0;
        vars->iD0++;
        while (((vars->iF4 >> column) & 1) || skip != 0) {
            skip -= !((vars->iF4 >> column) & 1);
            column++;
        }
        column_offset = func_003C4088(-D_L31_001DD1C4, D_L31_001DD1C4, (column + 0.5f) * 0.125f);
        qzero(velocity);
        pos[1] = D_001A4BE0.f84;
        pos[2] = top + D_L31_001DD1C0;
        pos[0] = center_x + D_L31_001DD318 + column_offset;
        vars->iF4 |= 1 << column;
        projectile = func_L31_003AC0B0(pos, velocity, D_L31_001DD1CC, D_L31_001DD1BC, D_L31_001DD1B4, D_L31_001DD1B8, D_L31_001DD1D0,
                              func_003824E0(-D_L31_001DD1F4, D_L31_001DD1F4), 0, moby);
        if (projectile) {
            func_L31_003AC210(projectile, 0, D_L31_001DD1D4, D_L31_001DD1DC, D_L31_001DD1E0, D_L31_001DD1E4, D_L31_001DD1E8,
                              D_L31_001DD1EC, D_L31_001DD1F0);
        }
    }
    if (func_0038CAD0(&vars->iD4)) {
        vars->iD0 = 0;
        if (vars->iFC != -1 && (sound = (S_0034D088h *)&D_001A30B0[vars->iFC * 0x80])->pDC == moby && sound->bD0) {
            func_003A4F28(vars->iFC);
        }
        vars->iFC = -1;
        func_L31_0034B580(moby);
    }
}
/* localdecomp:end func_L31_0034D088 */
