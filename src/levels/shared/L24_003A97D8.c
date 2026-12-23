#include "common.h"

/* localdecomp:start func_L24_003A97D8 */
typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 *ghosts[4];
    /* 0x14 */ s32 ghost_start[4];
    /* 0x24 */ f32 ghost_tint[4];
    /* 0x34 */ s32 spawn_timer;
    /* 0x38 */ s32 total;
    /* 0x3C */ s32 frames_left;
    /* 0x40 */ f32 progress;
    /* 0x44 */ s32 active;
    /* 0x48 */ s32 unk48;
    /* 0x4C */ u8 colour[4];
} V_003A97D8;

extern void func_003C6FB0(s32, s32 *, s32 *, s32 *);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L03_0034B248_003A97D8(void *, void *);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_003C2880(void *);
extern void func_L24_003A9E20(u8 *);
extern void func_L24_003A9A48(u8 *);
extern u8 *func_L24_003AA3C0(u8 *);
extern void func_L24_003AA000(u8 *);
extern const s32 D_L24_001DE430_003A97D8;
__asm__(".extern D_L24_001DE430_003A97D8, 4");
extern const s32 D_L24_001DE440;
__asm__(".extern D_L24_001DE440, 4");
extern const f32 D_L24_001DE444_003A97D8;
__asm__(".extern D_L24_001DE444_003A97D8, 4");
extern s32 D_L24_001DF0C0;
extern u8 D_L24_001E1750[] __attribute__((section(".sdata")));

/* Update function of a dissolving effect moby: over a countdown it tints and fades itself, keeps
   up to four drifting copies of itself alive and draws particles and streaks. After the
   countdown it waits for the copies to end, then removes itself. */
void func_L24_003A97D8(u8 *moby) {
    V_003A97D8 *pvars = *(V_003A97D8 **)(moby + 0x68);
    s32 rgb[3];
    s32 i;
    s32 spawned;
    f32 remaining;
    s32 own_colour;
    s32 end_colour;

    if (pvars->active == 0) {
        return;
    }
    switch (moby[0x20]) {
    case 0:
        func_L24_003A9E20(moby);
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        pvars->progress = 1.0f - (f32)pvars->frames_left / (f32)pvars->total;
        func_003C6FB0(pvars->unk0, &rgb[0], &rgb[1], &rgb[2]);
        end_colour = D_L24_001DE430_003A97D8;
        own_colour = (rgb[2] << 16) | (rgb[1] << 8) | rgb[0];
        *(s32 *)pvars->colour = own_colour;
        *(s32 *)pvars->colour = func_0038DBD8(own_colour, end_colour, pvars->progress);
        remaining = 1.0f - pvars->progress;
        moby[0x23] = D_L24_001DE444_003A97D8 * remaining * remaining;
        func_L01_0043B9E8(moby, pvars->colour[0], pvars->colour[1], pvars->colour[2]);
        if (func_0038CAD0(&pvars->spawn_timer)) {
            pvars->spawn_timer = D_L24_001DE440;
            spawned = 0;
            for (i = 0; i < 4 && !spawned; i++) {
                if (pvars->ghosts[i] == 0) {
                    spawned = 1;
                    if ((pvars->ghosts[i] = func_L24_003AA3C0(moby)) != 0) {
                        pvars->ghost_start[i] = D_L24_001DF0C0;
                        pvars->ghost_tint[i] = func_003824E0(0.0f, 1.0f);
                    }
                }
            }
        }
        if (func_0038CAD0(&pvars->frames_left)) {
            func_L01_004450F0(moby, 2, -1);
        }
        func_L03_0034B248_003A97D8(D_L24_001E1750, moby);
        func_L01_00404A10(func_L24_003AA000, moby);
        break;
    case 2: {
        u8 **p = pvars->ghosts;
        s32 n;
        s32 all_gone = 1;
        for (n = 3; n >= 0; n--) {
            if (*p++ != 0) {
                all_gone = 0;
            }
        }
        if (all_gone) {
            func_003C2880(moby);
            return;
        }
        break;
    }
    }
    func_L24_003A9A48(moby);
}
/* localdecomp:end func_L24_003A97D8 */

/* localdecomp:start func_L24_003A9A48 */
extern s32 D_L24_001DF0C0;
extern s32 D_L24_001DE438;
extern f32 D_L24_001DE444;
extern s32 D_L24_001DE430;
extern s32 D_L24_001DE434;
extern f32 D_L24_001DE460;
__asm__(".extern D_L24_001DE438, 4");
__asm__(".extern D_L24_001DE444, 4");
__asm__(".extern D_L24_001DE430, 4");
__asm__(".extern D_L24_001DE434, 4");
__asm__(".extern D_L24_001DE460, 4");
extern void func_003C2880(void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern void func_0038D308(void *, void *);
extern void func_0038CE20(void *, void *, f32);

typedef struct {
    u8 pad0[4];
    u8 *ghosts[4];
    s32 ghost_start[4];
    f32 ghost_tint[4];
    u8 pad34[0xC];
    f32 progress;
    u8 pad44[8];
    s32 colour;
} S_003A9A48;

/* Ages the dissolve effect's ghost copies: removes those past their lifetime and fades, recolors
   and stretches the rest, alternating between stretching the first and the third matrix axis. */
void func_L24_003A9A48(u8 *moby)
{
    S_003A9A48 *pvars = *(S_003A9A48 **)(moby + 0x68);
    s32 i;
    f32 age;
    u32 colour;

    for (i = 0; i < 4; i++) {
        if (pvars->ghosts[i] != 0) {
            age = (f32)(D_L24_001DF0C0 - pvars->ghost_start[i]) / (f32)D_L24_001DE438;
            if (age > 1.0f) {
                func_003C2880(pvars->ghosts[i]);
                pvars->ghosts[i] = 0;
            } else {
                pvars->ghosts[i][0x23] = D_L24_001DE444 * (1.0f - pvars->progress) * (1.0f - age);
                colour = func_0038DBD8(D_L24_001DE430, D_L24_001DE434, pvars->ghost_tint[i]);
                colour = func_0038DBD8(pvars->colour, colour, pvars->progress * age);
                func_L01_0043B9E8(pvars->ghosts[i], colour & 0xFF, (colour & 0xFF00) >> 8, (colour >> 16) & 0xFF);
                func_0038D308(pvars->ghosts[i] + 0xC0, moby + 0xF0);
                if (!(i & 1)) {
                    func_0038CE20(pvars->ghosts[i] + 0xC0, pvars->ghosts[i] + 0xC0, 1.0f - pvars->progress * age);
                    func_0038CE20(pvars->ghosts[i] + 0xE0, pvars->ghosts[i] + 0xE0, pvars->progress * D_L24_001DE460 * age + 1.0f);
                } else {
                    func_0038CE20(pvars->ghosts[i] + 0xE0, pvars->ghosts[i] + 0xE0, 1.0f - pvars->progress * age);
                    func_0038CE20(pvars->ghosts[i] + 0xC0, pvars->ghosts[i] + 0xC0, pvars->progress * D_L24_001DE460 * age + 1.0f);
                }
            }
        }
    }
}
/* localdecomp:end func_L24_003A9A48 */

/* localdecomp:start func_L24_003A9C10 */
#include "vu0.h"
extern f32 D_L24_001DE464;
extern f32 D_L24_001DE468;
extern f32 D_L24_001DE46C;
extern f32 D_L24_001DE470;
extern f32 D_L24_001DE474;
extern s32 D_L24_001DE478;
extern f32 D_L24_001DE47C_003A9C10;
extern f32 D_L24_001DE480;
__asm__(".extern D_L24_001DE464, 4");
__asm__(".extern D_L24_001DE468, 4");
__asm__(".extern D_L24_001DE46C, 4");
__asm__(".extern D_L24_001DE470, 4");
__asm__(".extern D_L24_001DE474, 4");
__asm__(".extern D_L24_001DE478, 4");
__asm__(".extern D_L24_001DE47C_003A9C10, 4");
__asm__(".extern D_L24_001DE480, 4");
typedef struct { s32 f0, f4; s8 f8; u8 pad9; s16 fA; f32 fC, f10, f14, f18, f1C; } Output_3A9C10;
typedef struct { u8 *f0; s32 f4; s16 f8; u16 fA; u16 fC; u16 fE; } Input_3A9C10;
/* Particle update callback of the dissolve effect's emitter: places a new particle around the
   moby at random, drifts it sideways, and sets its size and color from the particle's age. */
void func_L24_003A9C10(Output_3A9C10 *particle, Input_3A9C10 *state) {
    extern f32 func_003824E0(f32, f32);
    extern f32 func_L03_0034B148(s32, s32, f32);
    extern f32 func_003C4088(f32, f32, f32);
    extern s32 func_0038DBD8(s32, s32, f32);
    u8 *moby;
    u16 hw;
    f32 size, e, k, h, x;
    s32 col;
    s32 on;

    if (state == 0) {
        return;
    }
    moby = state->f0;
    on = state->f4;
    if (moby == 0 || on == 0) {
        return;
    }
    {
        size = *(f32 *)(moby + 0xC) * 0.0009765625f;
        if (state->fA & 1) {
            *(vu0_q *)&particle->f10 = *(vu0_q *)(moby + 0x10);
            particle->f10 += func_003824E0(-D_L24_001DE464 * size, D_L24_001DE464 * size);
            particle->f18 += func_003824E0(0.0f, D_L24_001DE468 * size);
        }
        hw = state->fC;
        if (hw & 1) {
            particle->f10 = particle->f10 + (D_L24_001DE46C + D_L24_001DE470 * (f32)(hw & 0xFF) * 0.00390625f);
        } else {
            particle->f10 = particle->f10 - (D_L24_001DE46C + D_L24_001DE470 * (f32)(hw & 0xFF) * 0.00390625f);
        }
        e = (f32)(state->fE & 0xFF);
        h = e + (e + D_L24_001DE474 * (f32)state->f8 * (f32)(state->fE >> 8) * 0.00390625f);
        particle->f8 = (s32)func_003C4088(e, h, func_L03_0034B148(particle->fA, state->f8, 0.0f)) % 256;
        col = D_L24_001DE478 & 0xFFFFFF;
        x = func_L03_0034B148(particle->fA, state->f8, 0.0f);
        particle->f4 = func_0038DBD8(D_L24_001DE478, col, x);
        if (state->fA & 1) {
            particle->fC = func_003824E0(D_L24_001DE480, D_L24_001DE47C_003A9C10);
        }
    }
}
/* localdecomp:end func_L24_003A9C10 */

/* localdecomp:start func_L24_003A9E20 */
extern s32 D_L24_001DE43C;
extern f32 D_L24_001DE448;
__asm__(".extern D_L24_001DE43C, 4");
__asm__(".extern D_L24_001DE448, 4");
extern u8 D_L24_001E1750[] __attribute__((section(".sdata")));
extern u8 D_L24_001E1770[] __attribute__((section(".sdata")));
extern s32 D_L24_001E1790;
extern f32 func_003824E0(f32, f32);
extern void func_L03_0034B218(u8 *, s32, s32, f32, s32, void *);
extern void func_L24_00358FE8(u8 *);
extern void func_L24_003A9C10();

typedef struct {
    u8 pad0[4];
    s32 ghosts[4];
    u8 pad14[0x50 - 0x14];
    f32 streak_pos[12];
} V_003A9E20;

/* Initializes the dissolve effect: registers its particle emitter the first time, picks 12
   random positions from 0 to 1 for the streaks, each kept at least D_L24_001DE448 from the one
   before, prepares the quad settings and clears the ghost slots. */
void func_L24_003A9E20(u8 *moby) {
    V_003A9E20 *pvars = *(V_003A9E20 **)(moby + 0x68);
    s32 i;

    if (D_L24_001DE43C == 0) {
        D_L24_001DE43C = 1;
        func_L03_0034B218(D_L24_001E1750, 100, 50, 2.2f, 4, func_L24_003A9C10);
    }
    pvars->streak_pos[0] = func_003824E0(0.0f, 1.0f);
    for (i = 1; i < 12; i++) {
        pvars->streak_pos[i] = (1.0f - (D_L24_001DE448 < pvars->streak_pos[i - 1] ? D_L24_001DE448 : pvars->streak_pos[i - 1])) - (D_L24_001DE448 < 1.0f - pvars->streak_pos[i - 1] ? D_L24_001DE448 : 1.0f - pvars->streak_pos[i - 1]);
        pvars->streak_pos[i] = func_003824E0(0.0f, pvars->streak_pos[i]);
        if (pvars->streak_pos[i - 1] - (D_L24_001DE448 < pvars->streak_pos[i - 1] ? D_L24_001DE448 : pvars->streak_pos[i - 1]) < pvars->streak_pos[i]) {
            pvars->streak_pos[i] += (D_L24_001DE448 < pvars->streak_pos[i - 1] ? D_L24_001DE448 : pvars->streak_pos[i - 1]) + (D_L24_001DE448 < 1.0f - pvars->streak_pos[i - 1] ? D_L24_001DE448 : 1.0f - pvars->streak_pos[i - 1]);
        }
    }
    func_L24_00358FE8(D_L24_001E1770);
    D_L24_001E1790 = 0x65;
    for (i = 3; i >= 0; i--) {
        pvars->ghosts[i] = 0;
    }
}
/* localdecomp:end func_L24_003A9E20 */

/* localdecomp:start func_L24_003AA000 */
typedef struct { f32 x, y, z, w; } V_003AA000;
typedef struct {
    /* 0x00 */ V_003AA000 v[4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ u8 pad50[0x40];
} Q_003AA000;

extern Q_003AA000 D_L24_002832E0;
extern u8 D_L24_001E1770[] __attribute__((section(".sdata")));
__asm__(".extern D_L24_001DE44C, 4");
__asm__(".extern D_L24_001DE450, 4");
__asm__(".extern D_L24_001DE454, 4");
__asm__(".extern D_L24_001DE458, 4");
__asm__(".extern D_L24_001DE45C, 4");
__asm__(".extern D_L24_001DE464, 4");
extern f32 D_L24_001DE44C;
extern f32 D_L24_001DE450;
extern f32 D_L24_001DE454;
extern f32 D_L24_001DE458;
extern f32 D_L24_001DE45C;
extern f32 D_L24_001DE464;
extern f32 func_0038DB48(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L24_00358F70(f32 *m, s32 a1, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void func_L24_00359020(void *, void *);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback of the dissolve effect: draws up to 12 vertical streak quads that rise from the
   moby as the effect progresses, each at its own random sideways position. */
void func_L24_003AA000(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 k;
    f32 window_start, window_end, window_t, height, streak_x, streak_z, half_width, progress;
    f32 *offset;
    V_003AA000 *vp;
    u32 grey = 0x808080;

    for (i = 0; i < 12; i++) {
        window_start = (1.0f - D_L24_001DE458) * (f32)i * 0.125f;
        window_end = window_start + D_L24_001DE458;
        progress = *(f32 *)(pvars + 0x40);
        if (window_end < progress || progress < window_start) {
            continue;
        }
        offset = (f32 *)(pvars + 0x50);
        offset += i;
        window_t = (progress - window_start) / (window_end - window_start);
        height = D_L24_001DE450 + func_0038D0B0(func_0038DB48(*offset * 3.1415927f)) * (D_L24_001DE44C - D_L24_001DE450);
        half_width = D_L24_001DE464 * *(f32 *)(moby + 0xC);
        streak_x = func_003C4088(*(f32 *)(moby + 0x10) + half_width * -0.0009765f, *(f32 *)(moby + 0x10) + half_width * 0.0009765f, *offset);
        streak_z = func_003C4088(*(f32 *)(moby + 0x18) - D_L24_001DE454 * 0.5f * height,
                          *(f32 *)(moby + 0x18) + height + D_L24_001DE454 * 0.5f * height, window_t);
        for (k = 0; k < 4; k++) {
            vp = &D_L24_002832E0.v[k];
            vp->y = *(f32 *)(moby + 0x14);
            vp->w = 1.0f;
        }

        D_L24_002832E0.v[0].x = streak_x - D_L24_001DE45C * 0.5f;
        D_L24_002832E0.v[1].x = streak_x + D_L24_001DE45C * 0.5f;
        D_L24_002832E0.v[2].x = streak_x - D_L24_001DE45C * 0.5f;
        D_L24_002832E0.v[3].x = streak_x + D_L24_001DE45C * 0.5f;
        D_L24_002832E0.v[0].z = streak_z + D_L24_001DE454 * 0.5f * height;
        if (*(f32 *)(moby + 0x18) + height < D_L24_002832E0.v[0].z) {
            D_L24_002832E0.v[0].z = *(f32 *)(moby + 0x18) + height;
        } else if (D_L24_002832E0.v[0].z < *(f32 *)(moby + 0x18)) {
            D_L24_002832E0.v[0].z = *(f32 *)(moby + 0x18);
        }
        D_L24_002832E0.v[1].z = streak_z + D_L24_001DE454 * 0.5f * height;
        if (*(f32 *)(moby + 0x18) + height < D_L24_002832E0.v[1].z) {
            D_L24_002832E0.v[1].z = *(f32 *)(moby + 0x18) + height;
        } else if (D_L24_002832E0.v[1].z < *(f32 *)(moby + 0x18)) {
            D_L24_002832E0.v[1].z = *(f32 *)(moby + 0x18);
        }
        D_L24_002832E0.v[2].z = streak_z - D_L24_001DE454 * 0.5f * height;
        if (*(f32 *)(moby + 0x18) + height < D_L24_002832E0.v[2].z) {
            D_L24_002832E0.v[2].z = *(f32 *)(moby + 0x18) + height;
        } else if (D_L24_002832E0.v[2].z < *(f32 *)(moby + 0x18)) {
            D_L24_002832E0.v[2].z = *(f32 *)(moby + 0x18);
        }
        D_L24_002832E0.v[3].z = streak_z - D_L24_001DE454 * 0.5f * height;
        if (*(f32 *)(moby + 0x18) + height < D_L24_002832E0.v[3].z) {
            D_L24_002832E0.v[3].z = *(f32 *)(moby + 0x18) + height;
        } else if (D_L24_002832E0.v[3].z < *(f32 *)(moby + 0x18)) {
            D_L24_002832E0.v[3].z = *(f32 *)(moby + 0x18);
        }
        for (k = 3; k >= 0; k--) {
            D_L24_002832E0.col[k] = 0x80808080;
        }
        D_L24_002832E0.col[0] = grey;
        D_L24_002832E0.col[1] = grey;
        ((void (*)(f32 *, f32, f32, f32, f32, f32, s32))func_L24_00358F70)((f32 *)&D_L24_002832E0, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1);
        func_L24_00359020(D_L24_001E1770, &D_L24_002832E0);
        func_003D2DA0(&D_L24_002832E0, 0, 0);
    }
}
/* localdecomp:end func_L24_003AA000 */
