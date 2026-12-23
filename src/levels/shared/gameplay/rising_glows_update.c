#include "common.h"

/* localdecomp:start func_L11_0033CFB0 */
#include "vu0.h"
typedef struct {
    f32 f00;
    f32 f04;
    u8 pad08[8];
    f32 f10[4];
    f32 f20[4];
    f32 f30[4];
} P_0033CFB0;

extern void func_003C5180(void *, void *, s32);
extern void func_L01_004515D8(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_003824E0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern s32 func_003A52A0(s32, s32, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L11_0033D310(void *);
extern void func_L11_0033D510_0033CFB0(void *);
extern void func_L01_00404808(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern u8 D_L11_001E84E0[];
extern f32 D_L11_001DBBA8;
extern s32 D_001D545C;
extern u8 D_001A4C60[];
extern u8 D_001A4EC0[];
extern f32 D_L11_001DCFA8[2], D_L11_001DCFB0[2];
extern f32 D_L11_001DCFC0;
extern s32 D_L11_001DCFB8[2];
__asm__(".extern D_L11_001DCFB8, 8");

/* Update of a level object with four traveling glows. State 0 snaps it to the ground and gives
   each glow a random speed and distance; state 1 writes pvars +0 to D_L11_001DBBA8 when the hero
   is within 3 units, and draws the glows and particles while the hero's up vector is turned away
   from the object's. The color at +0x78 pulses while the object is drawn. */
void func_L11_0033CFB0(u8 *moby) {
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 unused20;
    vu0_v4 unused30;
    vu0_v4 above;
    vu0_v4 below;
    vu0_v4 v60;
    vu0_v4 v70;
    vu0_v4 u80;
    vu0_v4 u90;
    P_0033CFB0 *pvars;
    s32 i;
    f32 pulse;
    u8 *hero;
    u8 state;

    state = moby[0x20];
    pvars = *(P_0033CFB0 **)(moby + 0x68);
    switch (state) {
    case 0:
        *(u16 *)(moby + 0x34) |= 0x100;
        func_003C5180(moby + 0x10, &v0, 0);
        func_L01_004515D8(moby + 0xC0, &v0, &v1);
        func_0038CF68(&above, moby + 0xE0, 0.5f);
        func_0038CF68(&below, moby + 0xE0, -4.0f);
        vec_add_ba(&above, &above, moby + 0x10);
        vec_add_ba(&below, &below, moby + 0x10);
        if (func_003D3CB0(&above, &below, 2, moby, 0) != 0) {
            *(vu0_q *)(moby + 0x10) = *(vu0_q *)D_L11_001E84E0;
            func_0038CF68(&below, moby + 0xE0, -0.1f);
            vec_add_ba(moby + 0x10, &below, moby + 0x10);
            func_003C5180(moby + 0x10, &v60, 0);
            func_L01_004515D8(moby + 0xC0, &v60, &v70);
        }
        func_L01_004450F0(moby, 1, -1);
        *(s16 *)(moby + 0x32) = 0xFF;
        for (i = 0; i < 4; i++) {
            pvars->f20[i] = (f32)i * 0.25f;
            pvars->f30[i] = func_003824E0(D_L11_001DCFA8[0], D_L11_001DCFA8[1]) * 0.020000001f;
            pvars->f10[i] = func_003824E0(D_L11_001DCFB0[0], D_L11_001DCFB0[1]);
        }
        break;
    case 1:
        if (D_001D545C == 0xB) {
            func_003C5180(moby + 0x10, &v0, 0);
            func_L01_004515D8(moby + 0xC0, &v0, &v1);
        }
        if (func_0038CF00(D_001A4C60, moby + 0x10) < 3.0f) {
            D_L11_001DBBA8 = pvars->f00;
        }
        hero = D_001A4C60 - 0x80;
        if (*(s32 *)(hero + 0x25C4) == 0x86) {
            if (*(s32 *)(hero + 0x1B8) == state) {
                func_003A52A0(0, 0, moby);
            }
        }
        if (func_0038CE68(moby + 0xE0, D_001A4EC0) < -0.6f) {
            func_L11_0033D310(moby);
            func_L01_00404808(func_L11_0033D510_0033CFB0, moby);
        }
        break;
    }
    if (moby[0x31] != 0) {
        pulse = func_0038DAB8(pvars->f04, D_L11_001DCFC0 * 0.017453292f * 0.020000001f);
        pvars->f04 = pulse;
        pulse = func_0038D0B0(pulse);
        pulse = pulse * pulse;
        pulse = pulse * pulse;
        *(s32 *)(moby + 0x78) = func_0038DBD8(D_L11_001DCFB8[0], D_L11_001DCFB8[1], pulse * pulse);
    }
}
/* localdecomp:end func_L11_0033CFB0 */

/* localdecomp:start func_L11_0033D310 */
#include "vu0.h"
typedef struct { u8 p0[0x10]; vu0_v4 pos; u8 p20[0x48]; u8 *f68; } S_0033D310;
extern s32 func_00382468(s32);
extern void func_0038D000(void *, void *, void *);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern f32 D_L11_001DCFA8[2], D_L11_001DCFB0[2], D_L11_001DCFC8[2], D_L11_001DCFD0[2], D_L11_001DCFE8[2];
extern s32 D_L11_001DCFE0[2];
__asm__(".extern D_L11_001DCFE0, 8");
extern s32 D_L11_001DCFD8, D_L11_001DCFDC, D_L11_001DCFF0;

/* Advances the four glows' phases, giving each a new speed and distance when it wraps, and now
   and then spawns a drifting particle from a random point of a circle around the moby, moving
   along its up axis. */
void func_L11_0033D310(void *moby_ptr) {
    S_0033D310 *moby = moby_ptr;
    vu0_v4 pos;
    vu0_v4 velocity;
    f32 *phase;
    s32 i;
    s32 life;
    s32 colour;
    f32 angle;
    f32 radius;
    f32 size;

    phase = (f32 *)(moby->f68 + 0x30);
    for (i = 3; i >= 0; i--) {
        phase[-4] += phase[0];
        if (1.0f <= phase[-4]) {
            phase[-4] = 0.0f;
            phase[0] = func_003824E0(D_L11_001DCFA8[0], D_L11_001DCFA8[1]) * 0.020000001f;
            phase[-8] = func_003824E0(D_L11_001DCFB0[0], D_L11_001DCFB0[1]);
        }
        phase++;
    }
    if (func_00382468(D_L11_001DCFF0) == 0) {
        return;
    }
    qzero(&velocity);
    velocity.z = func_003824E0(D_L11_001DCFC8[0], D_L11_001DCFC8[1]) * 0.020000001f;
    func_0038D000(&velocity, &velocity, (u8 *)moby + 0xC0);
    angle = func_00382538();
    radius = func_003824E0(D_L11_001DCFE8[0], D_L11_001DCFE8[1]);
    pos.x = func_0038D098(angle) * radius;
    pos.y = func_0038D0B0(angle) * radius;
    pos.z = 0.0f;
    func_0038D000(&pos, &pos, (u8 *)moby + 0xC0);
    vec_add_ba(&pos, &pos, &moby->pos);
    life = (func_00382498(D_L11_001DCFE0[0], D_L11_001DCFE0[1]) * 5 + 2) / 6;
    size = func_003824E0(D_L11_001DCFD0[0], D_L11_001DCFD0[1]);
    colour = func_00382468(2) ? D_L11_001DCFD8 : D_L11_001DCFDC;
    func_L01_0046C470(&pos, &velocity, colour, size, life, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
}
/* localdecomp:end func_L11_0033D310 */

/* localdecomp:start func_L11_0033D510 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    f32 x10[4];
    f32 x20[4];
} D_0033D510;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 x10;
    u8 pad20[0x68 - 0x20];
    D_0033D510 *x68;
    u8 pad6C[0xC0 - 0x6C];
    u8 xC0[0x40];
} O_0033D510;

extern f32 D_L11_001DCFF8;
extern f32 D_L11_001DCFFC;
extern s32 D_L11_001DD000;
extern f32 D_L11_001DD004;
__asm__(".extern D_L11_001DCFF8, 4");
__asm__(".extern D_L11_001DD000, 4");
__asm__(".extern D_L11_001DD004, 4");

extern void func_L11_003E5030(void);
extern void func_0038D000(void *, void *, void *);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L11_003E5058(vu0_v4 *, s32, s32, f32, f32, f32);

/* Draw callback that draws the four glows at their current distance along the moby's up axis,
   growing with their phase and fading in over the first tenth of it, then out. */
void func_L11_0033D510(O_0033D510 *moby) {
    D_0033D510 *pvars = moby->x68;
    f32 *phase;
    s32 i;
    vu0_v4 pos;
    vu0_v4 local;
    f32 size;
    f32 phase_value;
    f32 alpha;

    func_L11_003E5030();
    phase = pvars->x20;
    for (i = 3; i >= 0; i--, phase++) {
        *(vu0_q *)&local = 0;
        local.z = phase[0] * phase[-4];
        pos = local;
        func_0038D000(&pos, &pos, moby->xC0);
        vec_add_ab(&pos, &pos, &moby->x10);
        size = func_003C4088(D_L11_001DCFF8, D_L11_001DCFFC, *phase);
        phase_value = *phase;
        if (phase_value < 0.1f) {
            alpha = (f32)D_L11_001DD000 * phase_value * 10.0f;
        } else {
            alpha = (f32)D_L11_001DD000 * (1.0f - phase_value);
        }
        func_L11_003E5058(&pos, (s32)alpha, 0, size, D_L11_001DD004, 0.08f);
    }
}
/* localdecomp:end func_L11_0033D510 */
