#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L03_003C5460 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { u8 pad[0x24]; s32 i24; u8 pad28[0x6C - 0x28]; s32 i6C; u8 pad70[6]; s16 h76; u8 pad78[0x94 - 0x78]; s32 i94; s16 h98; u8 pad9A[4]; s16 h9E; } G_003C72A0;
extern u8 D_001A4BE0[];
extern u8 D_001D5469;
extern s32 D_L03_001DF2DC;
extern G_003C72A0 D_001CCFD0;
extern void func_003C7C38(void *);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_0038A238(s32);
extern void func_L01_004ED658(s32);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_003A2B68(s32, s32);
extern void func_003A1798(void);
/* Starts picking up the collectible: stands the hero 2.5 units in front of its home point facing
   it, sets up a scripted camera to one side, moves the moby to the hero, starts its sequence 1
   and the hero's animation 0x66, and switches the moby to state 2 with a 50-frame timer. */
void func_L03_003C5460(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 hero_spot[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    u8 *hero;
    *(s32 *)(moby + 0x98) = 0;
    func_003C7C38(moby);
    hero_spot[0] = func_0038D098(*(f32 *)(pvars + 0x2C)) * 2.5f;
    hero_spot[1] = func_0038D0B0(*(f32 *)(pvars + 0x2C)) * 2.5f;
    hero_spot[2] = 0.0f;
    vec_add_ab(hero_spot, hero_spot, pvars + 0x20);
    qzero(hero_angles);
    hero_angles[2] = func_0038DAB8(*(f32 *)(pvars + 0x2C), 3.1415927f);
    func_0038A238(8);
    hero = D_001A4BE0;
    if (hero[0x25E4] == 3) {
        func_L01_004ED658(0);
    }
    func_L01_004F50C8(hero_spot, hero_angles, 0x74, 0);
    func_003A52A0(0, 0, moby);
    camera_pos[0] = func_0038D098(*(f32 *)(pvars + 0x2C)) * 1.25f;
    camera_pos[1] = func_0038D0B0(*(f32 *)(pvars + 0x2C)) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + func_0038D098(func_0038DAB8(*(f32 *)(pvars + 0x2C), 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + func_0038D0B0(func_0038DAB8(*(f32 *)(pvars + 0x2C), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, pvars + 0x20);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = func_0038DB00(*(f32 *)(pvars + 0x2C), 1.3962633609771729f);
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
    D_L03_001DF2DC = 1;
    moby[0x20] = 2;
    *(s32 *)(pvars + 0x7C) = 0x32;
    if (D_001CCFD0.i6C == 0) {
        if (D_001CCFD0.i24 == -1 && D_001CCFD0.i94 == 0) {
            func_003A2B68(0xEB8, 0);
        }
    }
    if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 0x1B58) {
        func_003A1798();
    }
}
/* localdecomp:end func_L03_003C5460 */

/* localdecomp:start func_L03_003C5760 */
typedef struct { s32 pad[0x14 / 4]; s32 i14; s32 i18; } S_003C5760;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; S_003C5760 *p68; } O_003C5760;
typedef struct { u8 pad[0x70]; u128_t v70; } E_003C5760;
extern E_003C5760 *D_L03_001DFA80;
extern f32 func_L01_004395E0(void *);
extern void func_0038CDF8(f32 *, f32 *, f32 *, f32);
extern void func_L01_003EB350(s32, void *);
extern void func_L01_003EB3C0(s32, void *);
/* Moves the scripted camera during the pickup, driven by the moby's animation frame out of 170:
   it blends between the two cuboids named in pvars +0x14 and +0x18, or, when either is -1,
   swings in an arc of radius 5 round the hero. */
void func_L03_003C5760(O_003C5760 *moby) {
    S_003C5760 *pvars = moby->p68;
    f32 camera_pos[4];
    f32 camera_angles[4];
    f32 start_angles[4];
    f32 end_angles[4];
    f32 progress;
    f32 frame;
    if (moby->f42 == 1) {
        frame = func_L01_004395E0(moby);
    } else {
        frame = 170.0f;
    }
    progress = frame / 170.0f;
    if (pvars->i14 == -1 || pvars->i18 == -1) {
        u8 *h = D_001A4BE0;
        f32 yaw = func_0038DAB8(progress * 0.5235988f - 0.43633232f, *(f32 *)(h + 0x98));
        camera_pos[0] = func_0038D098(yaw) * 5.0f;
        camera_pos[1] = func_0038D0B0(yaw) * 5.0f;
        camera_pos[2] = 0.0f;
        vec_add_ba(camera_pos, camera_pos, h + 0x80);
        camera_pos[2] = camera_pos[2] + 1.0f;
        qzero(camera_angles);
        camera_angles[2] = func_0038DAB8(yaw, 3.14159f);
        camera_angles[1] = progress * -0.17f;
    } else {
        func_0038CDF8(camera_pos, (f32 *)((u8 *)D_L03_001DFA80 + (pvars->i14 << 7) + 0x30), (f32 *)((u8 *)D_L03_001DFA80 + (pvars->i18 << 7) + 0x30), progress);
        *(u128_t *)start_angles = D_L03_001DFA80[pvars->i14].v70;
        *(u128_t *)end_angles = D_L03_001DFA80[pvars->i18].v70;
        camera_angles[2] = func_0038DAB8(func_0038DB00(end_angles[2], start_angles[2]) * progress, start_angles[2]);
        camera_angles[1] = func_0038DAB8(func_0038DB00(end_angles[1], start_angles[1]) * progress, start_angles[1]);
        camera_angles[0] = func_0038DAB8(func_0038DB00(end_angles[0], start_angles[0]) * progress, start_angles[0]);
    }
    func_L01_003EB350(0, camera_pos);
    func_L01_003EB3C0(0, camera_angles);
}
/* localdecomp:end func_L03_003C5760 */

/* localdecomp:start func_L03_003C5968 */
extern s32 D_001D545C_sda;
extern f32 D_L03_001DEDB0;
__asm__(".extern D_L03_001DEDB0, 4");
extern s32 D_L03_001DF2DC;
extern s32 D_L03_001DF6B8;
__asm__(".extern D_L03_001DF6B8, 16");
extern f32 D_L03_001E9228[];
extern u8 D_00142796[];
extern u8 D_001A4C60[];
extern u8 D_001A4BE0[];
extern u16 D_001A7E18[];
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern f32 func_00382538(void);
extern void func_L01_004450F0(void *, s32, s32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038DAB8(f32, f32);
extern void func_L03_003C5190(void *);
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);
extern void func_003A1798(void);
extern s32 func_00382468(s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern s32 func_0038CAD0(void *);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_003EB5E0(s32, s32);
extern void func_L03_003C5E10(void *, s32);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_0039EF28(void);
extern s32 func_0039EC28(s32, s32);
extern void func_L01_0041A5B0(s32, s32);
extern void func_L01_004AA7E8(void *, s32);
extern void func_003C2880(void *);

/* Updates one of a set of spinning, bobbing collectibles that are also put on show on the
   Starship Phoenix (level 3), probably trophies; D_00142796 records that this one was taken. In
   a level it starts the pickup (func_L03_003C5460) when the hero is near, then holds itself to
   the hero, shows message 0x12AD and deletes itself; on the Phoenix it only appears once taken. */
void func_L03_003C5968(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u128_t probe[2];
    s32 i;
    u16 flags;

    if (pvars == 0) {
        return;
    }
    if (D_001D545C_sda != 3) {
        if (moby[0x20] == 0) {
            if (D_00142796[0] != 0) {
                func_003C2880(moby);
                return;
            }
            *(u128_t *)(pvars + 0x20) = *(u128_t *)(moby + 0x10);
            *(f32 *)(pvars + 0x2C) = *(f32 *)(moby + 0xF8);
            probe[0] = *(u128_t *)(moby + 0x10);
            probe[1] = probe[0];
            ((f32 *)&probe[1])[2] = ((f32 *)&probe[1])[2] + 1.0f;
            ((f32 *)&probe[0])[2] = ((f32 *)&probe[0])[2] - 1.0f;
            if (func_003D3CB0(&probe[1], &probe[0], 2, moby, 0) != 0) {
                *(f32 *)(moby + 0x18) = D_L03_001E9228[0] + 0.5f;
            }
            *(f32 *)(moby + 0xF0) = func_00382538();
            *(f32 *)(moby + 0xF4) = func_00382538();
            *(f32 *)(moby + 0xF8) = func_00382538();
            *(f32 *)(moby + 0xFC) = func_00382538();
            *(f32 *)(pvars + 8) = *(f32 *)(moby + 0x18);
            func_L01_004450F0(moby, 1, -1);
        } else if (moby[0x20] == 1) {
            if (func_0038CF00(D_001A4C60, moby + 0x10) <= D_L03_001DEDB0) {
                func_L03_003C5460(moby);
            }
        }
        if (moby[0x20] == 1) {
            *(f32 *)(moby + 0xF0) = func_0038DAB8(*(f32 *)(moby + 0xF0), 0.041887905f);
            *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 0.013962635f);
            *(f32 *)(moby + 0xF8) = func_0038DAB8(*(f32 *)(moby + 0xF8), 0.0069813174f);
            *(f32 *)(moby + 0xFC) = func_0038DAB8(*(f32 *)(moby + 0xFC), 0.03141593f);
            func_L03_003C5190(moby);
            func_L01_0044EAE0(moby, pvars, pvars + 4, 0.25f, 0.02792527f, *(f32 *)(pvars + 8));
            *(s16 *)(moby + 0x96) = 0;
        } else if (moby[0x20] == 2) {
            u8 *a = (u8 *)&D_001CCFD0;
            u8 *h1;
            u8 *h2;
            if (*(s16 *)(a + 0x76) == 0) {
                if (*(s16 *)(a + 0x9E) == 3 && *(s16 *)(a + 0x98) < 0x1B58) {
                    func_003A1798();
                }
            }
            D_L03_001DF6B8 = 1;
            h1 = D_001A4BE0;
            *(s16 *)(h1 + 0x1DC) = 3;
            func_L03_003C5760((O_003C5760 *)moby);
            *(u128_t *)(moby + 0x10) = *(u128_t *)(h1 + 0x80);
            *(u128_t *)(moby + 0xF0) = *(u128_t *)(h1 + 0x90);
            if (moby[0x42] == 1) {
                if (func_00382468(10) == 0) {
                    func_L03_003C5190(moby);
                }
                if (moby[0x60] & 2) {
                    if (moby[0x43] != 0) {
                        func_003C3A10(moby, 0, 0, 0);
                    }
                    moby[0x31] = 0;
                    *(u16 *)(moby + 0x34) |= 1;
                    for (i = 3; i >= 0; i--) {
                        func_L03_003C5190(moby);
                    }
                }
            }
            h2 = D_001A4BE0;
            if (*(s32 *)(h2 + 0xC08) & 2) {
                func_L01_0050FB40(0, 0, 25.0f);
            }
            if (moby[0x42] == 0) {
                if (func_0038CAD0(pvars + 0x7C) != 0) {
                    D_L03_001DF2DC = 0;
                    func_L01_004F50C8(h2 + 0x80, h2 + 0x90, 0, 0);
                    func_L01_003EB5E0(0, 0);
                    func_003A52A0(0, 0, moby);
                    func_L03_003C5E10(moby + 0x10, 10);
                    func_L01_00451F60(0x12AD, 0x1A1, 0);
                    D_00142796[0] = 1;
                    func_0039EF28();
                    func_0039EC28(0, -1);
                    if (D_001A7E18[(0x8000 + 0x4540) / 2] == 0) {
                        func_L01_0041A5B0(0x1070, 0xDF);
                    }
                    *(s32 *)(moby + 0x98) = 0;
                    *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                    func_L01_004AA7E8(moby, 1);
                    func_003C2880(moby);
                }
            }
        }
    } else {
        if (moby[0x20] == 0) {
        moby[0x20] = 1;
        if (D_00142796[0] == 0) {
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            *(s32 *)(moby + 0x98) = 0;
            func_L01_004AA7E8(moby, 1);
        } else {
            u8 *o;
            *(f32 *)(moby + 0xF4) = func_0038DAB8(*(f32 *)(moby + 0xF4), 1.5707964f);
            *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.35f;
            flags = *(u16 *)(moby + 0x34) & 0xFFBE;
            o = *(u8 **)(moby + 0x24);
            *(u16 *)(moby + 0x34) = flags;
            *(u16 *)(moby + 0x34) = flags | (*(u16 *)(o + 0x44) & 0x1000);
            *(s32 *)(moby + 0x98) = *(s32 *)(o + 0x10);
        }
        }
    }
}
/* localdecomp:end func_L03_003C5968 */
