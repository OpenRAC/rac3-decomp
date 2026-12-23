#include "common.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct { s32 pad[0x14 / 4]; s32 i14; s32 i18; } S_003B5060;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; S_003B5060 *p68; } O_003B5060;
typedef struct { u8 pad[0x70]; u128_t v70; } E_003B5060;

typedef struct { f32 x, y, z, w; } V4_003B5710;

/* localdecomp:start func_L02_003B4A98 */
typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[4]; f32 f2C; } S_003BE830;
extern s32 D_L02_001DE4C0;
extern u8 D_L02_001E1280[];
extern f32 D_L02_001DDF14;
__asm__(".extern D_L02_001DDF14, 4");
extern f32 D_L02_001DDF18;
__asm__(".extern D_L02_001DDF18, 4");
extern f32 D_L02_001DDF1C;
__asm__(".extern D_L02_001DDF1C, 4");
extern f32 D_L02_001DDF20;
__asm__(".extern D_L02_001DDF20, 4");
extern s32 D_L02_001DDF24;
__asm__(".extern D_L02_001DDF24, 4");
extern s32 D_L02_001DDF28;
__asm__(".extern D_L02_001DDF28, 4");
extern s32 D_L02_001DDF2C;
__asm__(".extern D_L02_001DDF2C, 4");
extern f32 D_L02_001DDF30;
__asm__(".extern D_L02_001DDF30, 4");
extern f32 D_L02_001DDF34;
__asm__(".extern D_L02_001DDF34, 4");
extern s32 D_L02_001DDF38;
__asm__(".extern D_L02_001DDF38, 4");
extern s32 D_L02_001DDF3C;
__asm__(".extern D_L02_001DDF3C, 4");
extern f32 D_L02_001DDF40;
__asm__(".extern D_L02_001DDF40, 4");
extern f32 D_L02_001DDF44;
__asm__(".extern D_L02_001DDF44, 4");
extern s32 D_L02_001DDF48;
__asm__(".extern D_L02_001DDF48, 4");
extern s32 D_L02_001DDF4C;
__asm__(".extern D_L02_001DDF4C, 4");
extern s32 D_L02_001DDF50;
__asm__(".extern D_L02_001DDF50, 4");
extern void func_0038D000(void *, void *, void *);
extern s32 func_00382468(s32);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_L01_0046C470(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0046C2E8(void *, s32, s32, s32, s32, s32, s32, s32, f32);


/* Ring sprites of the PAL build: the ring brightness runs on (t * 5 + 2) / 6, the 50 Hz time
   of the NTSC-U (0xFF - t) / 255. The helpers are the original's: inline and macro scopes put the
   ring loop over haifa's 100-insn region limit (notes count), so sched1 keeps every block on its
   own (no interblock motion) and loop.c leaves 255 in the loop (the alpha flip stays a branch). */
static inline s32 pal_time(s32 t) { return (t * 5 + 2) / 6; }
/* Returns ring j's color blend (0 to 0.5), pulsing with the frame counter D_L02_001DE4C0. */
static inline f32 pulse(s32 j) {
    s32 phase = (D_L02_001DE4C0 + j * 20) & 0xFF;
    {
        s32 remaining = 212 - pal_time(phase);
        {
            f32 wave = 0.5f - (f32)remaining / 212.0f;
            return fabs_asm(wave);
        }
    }
}
/* Returns ring j's sprite size, scaled by the moby's scale relative to its class. */
static inline f32 ring_scale(S_003BE830 *moby, s32 j) {
    f32 base = D_L02_001DDF40 + (f32)j * D_L02_001DDF44;
    {
        f32 moby_scale = moby->f2C / *(f32 *)(moby->p24 + 0x24);
        return base * moby_scale;
    }
}
#define LERPCOL(a, b, t) ({ s32 _a = (a), _b = (b); f32 _t = (t); func_0038DBD8(_a, _b, _t); })
#define SPRITE(p, c, al, x, y, s) ({ s32 _c = (c), _al = (al); f32 _s = (s); func_L01_0046C2E8(p, _c, _al, x, y, 2, 0, 0, _s); })
/* Adds the step b to a. */
static inline void vstep(vu0_v4 *position, vu0_v4 *step) { vec_add_ab(position, position, step); }
/* Returns ring j's alpha byte from the frame counter: doubled for rings 2 and 3, inverted for
   odd rings. */
static inline s32 ring_alpha(s32 j) {
    s32 alpha = (u8)D_L02_001DE4C0;
    if (j & 2) alpha = alpha << 1;
    if (j & 1) alpha = 255 - alpha;
    return alpha & 0xFF;
}

/* Draws the object's glow: now and then sends out drifting particles from a point in front of
   it, then draws four pulsing ring sprites stepped away from the camera. */
void func_L02_003B4A98(S_003BE830 *moby) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 jitter;
    vu0_v4 ring_pos;
    vu0_v4 ring_step;
    s32 i;
    s32 j;

    func_0038D000(&pos, &D_L02_001DDF50, (u8 *)moby + 0xC0);
    vec_add_ab(&pos, &pos, (u8 *)moby + 0x10);
    if (func_00382468(4) == 0) {
        func_L01_00443B88(&vel, D_L02_001DDF14 * 0.020000001f, D_L02_001DDF18 * 0.020000001f);
        func_L01_0046C470(&pos, &vel, D_L02_001DDF28, D_L02_001DDF30, D_L02_001DDF24, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            func_L01_00443B88(&jitter, D_L02_001DDF1C * 0.020000001f, D_L02_001DDF20 * 0.020000001f);
            vec_add_ab(&vel, &vel, &jitter);
            func_L01_0046C470(&pos, &vel, D_L02_001DDF2C, D_L02_001DDF34, D_L02_001DDF24, func_00382468(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&ring_pos, D_L02_001E1280, &pos);
    func_0038CF68(&ring_pos, &ring_pos, -0.300000012f);
    func_0038CF68(&ring_step, &ring_pos, 0.100000001f);
    vec_add_ab(&ring_pos, &ring_pos, &pos);
    for (j = 0; j < 4; j++) {
        s32 color = LERPCOL(D_L02_001DDF38, D_L02_001DDF3C, pulse(j));
        SPRITE(&ring_pos, color, ring_alpha(j), D_L02_001DDF4C, D_L02_001DDF48, ring_scale(moby, j));
        vstep(&ring_pos, &ring_step);
    }
}
/* localdecomp:end func_L02_003B4A98 */

/* localdecomp:start func_L02_003B4D68 */
extern u8 D_001A4BE0[];
extern u8 D_001D5469;
extern s32 D_L02_001DE2DC;
#include "structs/phoenix_class.h"
extern void func_003C7C38(void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038A238(s32);
extern void func_L02_004C2D20(s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_003A2B68(s32, s32);
extern void func_003A1798(void);
/* Starts this object's sequence when the hero reaches it: fades to black, teleports him next to
   it, sets up the scripted camera behind him, starts his animation and puts the moby in state 2
   with a 50-frame timer. */
void func_L02_003B4D68(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 hero_pos[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    u8 *hero;
    *(s32 *)(moby + 0x98) = 0;
    func_003C7C38(moby);
    hero_pos[0] = func_0038D098(*(f32 *)(vars + 0x2C)) * 2.5f;
    hero_pos[1] = func_0038D0B0(*(f32 *)(vars + 0x2C)) * 2.5f;
    hero_pos[2] = 0.0f;
    vec_add_ab(hero_pos, hero_pos, vars + 0x20);
    qzero(hero_angles);
    hero_angles[2] = func_0038DAB8(*(f32 *)(vars + 0x2C), 3.1415927f);
    func_0038A238(8);
    hero = D_001A4BE0;
    if (hero[0x25E4] == 3) {
        func_L02_004C2D20(0);
    }
    func_L01_004F50C8(hero_pos, hero_angles, 0x74, 0);
    func_003A52A0(0, 0, moby);
    camera_pos[0] = func_0038D098(*(f32 *)(vars + 0x2C)) * 1.25f;
    camera_pos[1] = func_0038D0B0(*(f32 *)(vars + 0x2C)) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + func_0038D098(func_0038DAB8(*(f32 *)(vars + 0x2C), 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + func_0038D0B0(func_0038DAB8(*(f32 *)(vars + 0x2C), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, vars + 0x20);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = func_0038DB00(*(f32 *)(vars + 0x2C), 1.5707964f);
    func_L01_003EB438(0, camera_pos, camera_angles, 1, 0, 0);
    func_L01_003EB350(0, camera_pos);
    func_L01_003EB3C0(0, camera_angles);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(hero + 0x80);
    *(u128_t *)(moby + 0xF0) = *(u128_t *)(hero + 0x90);
    if (moby[0x43] != 1) {
        func_003C3A10(moby, 1, 0, 0);
    }
    func_L01_0050FB40(0x66, 0, 0.0f);
    if (D_001D5469 != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    hero[0x25F0] = 1;
    D_L02_001DE2DC = 1;
    moby[0x20] = 2;
    *(s32 *)(vars + 0x7C) = 0x32;
    if (D_001CCFD0.i6C == 0) {
        if (D_001CCFD0.i24 == -1 && D_001CCFD0.i94 == 0) {
            func_003A2B68(0xEB8, 0);
        }
    }
    if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
        func_003A1798();
    }
}
/* localdecomp:end func_L02_003B4D68 */

/* localdecomp:start func_L02_003B5060 */
#include "vu0.h"

extern u8 D_001A4BE0[];
extern E_003B5060 *D_L02_001DEA80;
extern f32 func_L01_004395E0(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
/* Moves the scripted camera during the object's sequence, by the animation progress: between the
   two cuboids named in its pvars, or, if either is missing, in a 40-degree arc 5 units from the
   hero. */
void func_L02_003B5060(O_003B5060 *moby) {
    S_003B5060 *vars = moby->p68;
    f32 camera_pos[4];
    f32 camera_angles[4];
    f32 from_angles[4];
    f32 to_angles[4];
    f32 progress;
    f32 anim_frame;
    if (moby->f42 == 1) {
        anim_frame = func_L01_004395E0(moby);
    } else {
        anim_frame = 170.0f;
    }
    progress = anim_frame / 170.0f;
    if (vars->i14 == -1 || vars->i18 == -1) {
        u8 *hero = D_001A4BE0;
        f32 bearing = func_0038DAB8(progress * 0.6981317f - 0.34906584f, *(f32 *)(hero + 0x98));
        camera_pos[0] = func_0038D098(bearing) * 5.0f;
        camera_pos[1] = func_0038D0B0(bearing) * 5.0f;
        camera_pos[2] = 0.0f;
        vec_add_ba(camera_pos, camera_pos, hero + 0x80);
        camera_pos[2] = camera_pos[2] + 1.0f;
        qzero(camera_angles);
        camera_angles[2] = func_0038DAB8(bearing, 3.14159f);
        camera_angles[1] = progress * -0.17f;
    } else {
        func_0038CDF8(camera_pos, (f32 *)((u8 *)D_L02_001DEA80 + (vars->i14 << 7) + 0x30), (f32 *)((u8 *)D_L02_001DEA80 + (vars->i18 << 7) + 0x30), progress);
        *(u128_t *)from_angles = D_L02_001DEA80[vars->i14].v70;
        *(u128_t *)to_angles = D_L02_001DEA80[vars->i18].v70;
        camera_angles[2] = func_0038DAB8(func_0038DB00(to_angles[2], from_angles[2]) * progress, from_angles[2]);
        camera_angles[1] = func_0038DAB8(func_0038DB00(to_angles[1], from_angles[1]) * progress, from_angles[1]);
        camera_angles[0] = func_0038DAB8(func_0038DB00(to_angles[0], from_angles[0]) * progress, from_angles[0]);
    }
    func_L01_003EB350(0, camera_pos);
    func_L01_003EB3C0(0, camera_angles);
}
/* localdecomp:end func_L02_003B5060 */

/* localdecomp:start func_L02_003B5268 */
typedef struct {
    u8 pad0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 padA0[0x1DC - 0xA0];
    s16 f1DC;
    u8 pad1DE[0xC08 - 0x1DE];
    u32 fC08;
} Hero_3C4A08;

extern u8 D_001A4BE0[];
extern s32 D_001D545C_sda;
__asm__(".extern D_001D545C_sda, 4");
extern f32 D_L02_001DDF10;
__asm__(".extern D_L02_001DDF10, 4");
extern s32 D_L02_001DE2DC;
__asm__(".extern D_L02_001DE2DC, 4");
extern u8 D_00142790[];
__asm__(".extern D_00142790, 16");
extern f32 D_L02_001E8060[];
__asm__(".extern D_L02_001E8060, 16");
extern s32 D_L02_001DE6B8;
__asm__(".extern D_L02_001DE6B8, 16");
extern u8 D_001A4C60[];
extern u16 D_001A7E18[];

extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern f32 func_00382538(void);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern void func_L02_003B4D68(u8 *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L02_003B4A98(S_003BE830 *);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern void func_003A1798(void);
extern void func_L02_003B5060(O_003B5060 *);
extern s32 func_00382468(s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L02_003B5710(f32 *, s32);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_0039EF28(void);
extern s32 func_0039EC28(s32, s32);
extern void func_L01_0041A5B0(s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2880(void *);

/* Update of the class 0x1D4D object: on setup drops it to the ground; state 1 spins and glows
   until the hero comes near; state 2 plays the sequence, then hides the object, hands control
   back, shows a message and sets a saved flag. Level 3 uses a simpler path. */
void func_L02_003B5268(u8 *moby) {
    u8 *vars;
    u8 *save_data;
    vu0_v4 probe_low;
    vu0_v4 probe_high;
    s32 i;

    vars = *(u8 **)(moby + 0x68);
    if (vars != 0) {
        if (D_001D545C_sda != 3) {
            if (moby[0x20] == 0) {
                if (D_00142790[0] != 0) {
                    func_003C2880(moby);
                    return;
                }
                *(vu0_v4 *)(vars + 0x20) = *(vu0_v4 *)(moby + 0x10);
                *(f32 *)(vars + 0x2C) = *(f32 *)(moby + 0xF8);
                probe_low = *(vu0_v4 *)(moby + 0x10);
                probe_high = *(vu0_v4 *)(moby + 0x10);
                probe_high.z += 1.0f;
                probe_low.z -= 1.0f;
                if (func_003D3CB0(&probe_high, &probe_low, 2, moby, 0) != 0) {
                    *(f32 *)(moby + 0x18) = D_L02_001E8060[2] + 0.5f;
                }
                *(f32 *)(moby + 0xF0) = func_00382538();
                *(f32 *)(moby + 0xF4) = func_00382538();
                *(f32 *)(moby + 0xF8) = func_00382538();
                *(f32 *)(moby + 0xFC) = func_00382538();
                *(f32 *)(vars + 8) = *(f32 *)(moby + 0x18);
                func_L01_004450F0(moby, 1, -1);
            } else if (moby[0x20] == 1) {
                if (func_0038CF00(D_001A4C60, moby + 0x10) <= D_L02_001DDF10) {
                    func_L02_003B4D68(moby);
                }
            }
            if (moby[0x20] == 1) {
                *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.041887905f);
                *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 0.013962635f);
                *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.0069813174f);
                *(f32 *)(moby + 0xFC) = func_0038DAB8(*(f32 *)(moby + 0xFC), 0.03141593f);
                func_L02_003B4A98((S_003BE830 *)moby);
                func_L01_0044EAE0(moby, vars, vars + 4, 0.25f, 0.02792527f, *(f32 *)(vars + 8));
                *(u16 *)(moby + 0x96) = 0;
            } else if (moby[0x20] == 2) {
                if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
                    func_003A1798();
                }
                D_L02_001DE6B8 = 1;
                ((Hero_3C4A08 *)D_001A4BE0)->f1DC = 3;
                func_L02_003B5060((O_003B5060 *)moby);
                *(vu0_v4 *)(moby + 0x10) = ((Hero_3C4A08 *)D_001A4BE0)->f80;
                *(vu0_v4 *)(moby + 0xF0) = ((Hero_3C4A08 *)D_001A4BE0)->f90;
                if (moby[0x42] == 1) {
                    if (func_00382468(10) == 0) {
                        func_L02_003B4A98((S_003BE830 *)moby);
                    }
                    if (moby[0x60] & 2) {
                        if (moby[0x43] != 0) {
                            func_003C3A10(moby, 0, 0, 0);
                        }
                        moby[0x31] = 0;
                        *(u16 *)(moby + 0x34) |= 1;
                        for (i = 3; i >= 0; i--) {
                            func_L02_003B4A98((S_003BE830 *)moby);
                        }
                    }
                }
                if (((Hero_3C4A08 *)D_001A4BE0)->fC08 & 2) {
                    func_L01_0050FB40(0, 0, 25.0f);
                }
                if (moby[0x42] == 0) {
                    if (func_0038CAD0(vars + 0x7C) != 0) {
                        D_L02_001DE2DC = 0;
                        func_L01_004F50C8(&((Hero_3C4A08 *)D_001A4BE0)->f80, &((Hero_3C4A08 *)D_001A4BE0)->f90, 0, 0);
                        func_L01_003EB5E0(0, 0);
                        func_003A52A0(0, 0, moby);
                        func_L02_003B5710((f32 *)(moby + 0x10), 10);
                        func_L01_00451F60(0x12A7, 417, 0);
                        D_00142790[0] = 1;
                        func_0039EF28();
                        func_0039EC28(0, -1);
                        save_data = (u8 *)D_001A7E18;
                        if (*(u16 *)(save_data + 0xC540) == 0) {
                            func_L01_0041A5B0(0x1070, 0xDF);
                        }
                        *(s32 *)(moby + 0x98) = 0;
                        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                        func_L01_004AA7E8(moby, 1);
                        func_003C2880(moby);
                    }
                }
            }
        } else if (moby[0x20] == 0) {
            moby[0x20] = 1;
            if (D_00142790[0] == 0) {
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                func_L01_004AA7E8(moby, 1);
            } else {
                *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 1.5707964f);
                *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.35f;
                *(u16 *)(moby + 0x34) &= 0xFFBE;
                *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L02_003B5268 */

/* localdecomp:start func_L02_003B5710 */
#include "vu0.h"
extern u8 D_L02_001E1280[];
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046B458(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);


/* Throws a burst of count pairs of sparkle particles from just in front of pos (toward the
   camera), fanned within 60 degrees of the camera direction and rising. Also jitters pos itself
   by up to 0.15 units an axis. */
void func_L02_003B5710(f32 *pos, s32 count) {
    f32 velocity[4], origin[4];
    V4_003B5710 to_camera;
    V4_003B5710 up_axis;
    f32 camera_offset[4];
    f32 size, zero, angle, frame_step;
    s32 spin_sign;
    s32 i;
    u8 *particle;

    vec_sub_ab(&to_camera, D_L02_001E1280, pos);
    func_0038CF68(camera_offset, &to_camera, 0.3f);
    to_camera.z = 0;
    up_axis.x = 0;
    up_axis.y = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    frame_step = 0.020000001f;
    zero = to_camera.z;
    for (; i < count; i++) {
        size = func_003824E0(0.5f, 2.0f);
        spin_sign = func_00382468(2);
        if (!spin_sign) spin_sign--;
        angle = func_003824E0(-1.0471976f, 1.0471976f);
        func_0038D890(velocity, &to_camera, &up_axis, angle);
        func_0038CF68(velocity, velocity, func_003824E0(0.05f, 3.0f) * frame_step);
        velocity[2] = func_003824E0(1.0f, 5.0f) * frame_step;
        vec_add_ab(origin, pos, camera_offset);
        pos[0] += func_L01_00443A18(zero, 0.15f);
        pos[1] += func_L01_00443A18(zero, 0.15f);
        pos[2] += func_L01_00443A18(zero, 0.15f);
        particle = func_L01_0046B458(origin, size * 0.1f, 0x32, size, 0.0028800003f, 0xDD10FFFF, 0, spin_sign, velocity, 0);
        if (particle) particle[9] = 0x74;
        particle = func_L01_0046B458(origin, size * 0.07f, 0x32, size * 0.7f, 0.0028800003f, 0xDD10FFFF, 1, -spin_sign, velocity, 0);
        if (particle) particle[9] = 0x74;
    }
    }
}
/* localdecomp:end func_L02_003B5710 */
