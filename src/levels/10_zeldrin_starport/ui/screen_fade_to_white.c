#include "common.h"

/* The game's HUD rounding: a screen coordinate times the screen scale, rounded, with the dead
 * compare of the video mode that retail keeps (docs/wiki/Matching-Patterns.md, "Dead compare
 * loads before a rounding expression"). */
extern s32 D_L10_001E0420;
extern f32 D_L10_001E0424;

static __inline__ s32 scale_3B5690(f32 v) {
    f32 z0 = 0.0f, z1 = 0.0f;
    return (s32)((f32)(s32)v * D_L10_001E0424 + 0.5f + (D_L10_001E0420 == 1 ? z0 : z1));
}

/* localdecomp:start func_L10_003B4350 */
extern s32 D_L10_001DEC48;
extern u32 *D_L10_001E02E8;
extern u8 D_00141990[];
extern void func_003A92F0(s32);
extern s32 func_0012C908(s32);
extern void func_003A9108(void);
extern void func_003A91D0(void);
extern void func_003A9150(void);
extern void func_003922B8(void);
extern void func_00392350(s32);
extern void func_003923D0(void);
extern void func_003A9440(s32, unsigned long);
extern void func_L01_004AADE8(s32, s32, void *, s32);
extern void func_003A4288(void);

/* Takes over the frame loop to fade the screen to white over fade_frames frames, then holds
   solid white for hold_frames frames. A level sound starts on the second frame of the fade. */
void func_L10_003B4350(s32 fade_frames, s32 hold_frames) {
    s32 i;
    s32 frame;
    s32 remaining;

    frame = 0;
    func_003A92F0(1);
    i = fade_frames - 1;
    func_0012C908(0);
    D_L10_001DEC48 = D_L10_001DEC48 + 1;
    func_003A9108();
    while (i >= 0) {
        frame++;
        func_003922B8();
        func_00392350(1);
        func_003923D0();
        func_003A9440(0x42, 0x8000000044UL);
        remaining = (i << 7) / (i + 1);
        func_003A9440(1, ((long)(0x80 - remaining) << 24) | 0xFFFFFF);
        D_L10_001E02E8[0] = 0x30000014;
        D_L10_001E02E8[1] = (u32)D_00141990;
        D_L10_001E02E8[2] = 0;
        D_L10_001E02E8[3] = 0x50000014;
        D_L10_001E02E8 = D_L10_001E02E8 + 4;
        func_003A92F0(1);
        func_0012C908(0);
        D_L10_001DEC48 = D_L10_001DEC48 + 1;
        func_003A91D0();
        func_003A9150();
        if (frame == 2) {
            func_L01_004AADE8(0x17, 0x110, 0, 0);
        }
        func_003A4288();
        i--;
    }
    i = hold_frames - 1;
    while (i >= 0) {
        i--;
        func_003922B8();
        func_00392350(1);
        func_003923D0();
        func_003A9440(0x42, 0x8000000044UL);
        func_003A9440(1, 0x80FFFFFFUL);
        D_L10_001E02E8[0] = 0x30000014;
        D_L10_001E02E8[1] = (u32)D_00141990;
        D_L10_001E02E8[2] = 0;
        D_L10_001E02E8[3] = 0x50000014;
        D_L10_001E02E8 = D_L10_001E02E8 + 4;
        func_003A92F0(1);
        func_0012C908(0);
        D_L10_001DEC48 = D_L10_001DEC48 + 1;
        func_003A91D0();
        func_003A9150();
    }
    func_003A92F0(1);
    func_0012C908(0);
    D_L10_001DEC48 = D_L10_001DEC48 + 1;
    func_003A9108();
    func_003922B8();
    func_00392350(1);
}
/* localdecomp:end func_L10_003B4350 */

/* localdecomp:start func_L10_003B4600 */
extern void func_0038A238(s32);
extern void func_L01_0042B068(s32, s32);
extern void func_003864C0(s32);
extern f32 D_L10_001DEC50;
extern u8 D_L10_001DECE4;
extern u8 D_L10_001DECE5;
extern u8 D_L10_001DECE6;
extern f32 D_L10_001DECE8;
extern f32 D_L10_001DECEC;
extern f32 D_L10_001DECF0;
extern f32 D_L10_001DECF4;

/* Prepares a transition: starts a fade to black, requests level chunk 2, sets the value at
   D_L10_001DEC50 to 1.5 (probably a delay before the checkpoint save) and stores a near-black,
   very distant fog setting that the alarm moby applies later. */
void func_L10_003B4600(void) {
    func_0038A238(5);
    func_L01_0042B068(2, 0);
    D_L10_001DEC50 = 1.5f;
    D_L10_001DECE4 = 1;
    D_L10_001DECE5 = 1;
    D_L10_001DECE6 = 1;
    D_L10_001DECE8 = 262144.0f;
    D_L10_001DECEC = 524288.0f;
    D_L10_001DECF0 = 255.0f;
    D_L10_001DECF4 = 249.0f;
    func_003864C0(0);
}
/* localdecomp:end func_L10_003B4600 */

/* localdecomp:start func_L10_003B4698 */
typedef int Q_3B4698 __attribute__((mode(TI)));

typedef struct C_3B4698 {
    u8 pad0[0x10];
    s32 w10;
    u8 pad14[0x30];
    u16 h44;
} C_3B4698;

typedef struct M_3B4698 M_3B4698;
struct M_3B4698 {
    u8 pad0[0x10];
    Q_3B4698 pos;
    u8 state;
    u8 pad21[3];
    C_3B4698 *pclass;
    u8 pad28[8];
    u8 b30;
    u8 b31;
    u8 pad32[2];
    u16 h34;
    u8 pad36[0x2E];
    void (*update)(M_3B4698 *);
    u8 *pvar;
    u8 pad6C[0x29];
    u8 b95;
    u8 pad96[2];
    s32 w98;
    u8 pad9C[0xE];
    s16 oclass;
    u8 padAC[0x44];
    Q_3B4698 rot;
};

typedef struct V_3B4698 {
    s32 w00;
    s32 w04;
    s32 w08;
    s32 w0C;
    s32 w10;
    s16 h14;
    s16 h16;
    s32 w18;
    s32 w1C;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2C;
    s32 a30[7];
    s32 w4C;
    s32 a50[5];
    s32 w64;
    s32 w68;
    s32 w6C;
    s32 w70;
    s32 w74;
    s32 w78;
    s32 w7C;
    s32 w80;
    s32 w84;
} V_3B4698;

typedef struct P_3B4698 {
    u8 pad0[0x30];
    Q_3B4698 pos;
    u8 pad40[0x30];
    Q_3B4698 rot;
} P_3B4698;

typedef struct S_3B4698 {
    u8 pad0[0x24];
    s32 w24;
    u8 pad28[0x20];
    s16 h48;
    u8 pad4A[4];
    s16 h4E;
    u8 pad50[0x1C];
    s32 w6C;
    u8 pad70[6];
    s16 h76;
    u8 pad78[0x1C];
    s32 w94;
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} S_3B4698;

typedef struct H_3B4698 {
    u8 pad0[0x35C];
    M_3B4698 *f35C;
    u8 pad360[0x2260];
    s32 w25C0;
} H_3B4698;

typedef struct G_3B4698 {
    u8 pad0[0x98];
    s32 w98;
    s32 w9C;
} G_3B4698;

extern u8 D_001BBC40[];
extern s32 D_001D545C;
extern u8 D_001426E0[];
extern s32 D_L10_001D6694;
extern s32 D_L10_001E5F30[];
extern s32 D_L10_001F2040[];
extern s32 D_L10_002CF830[];
extern s32 D_L10_001E1520;
extern M_3B4698 *D_L10_001DF29C;
extern M_3B4698 *D_L10_001DF2A0;
extern P_3B4698 *D_L10_001DF380;
extern S_3B4698 D_001CCFD0;
extern H_3B4698 D_001A4BE0;
extern G_3B4698 D_00142BA0;
extern u8 D_001A4C60[];
extern u8 *D_001D52FC;
extern u32 D_001A8588[];
extern u32 D_001A8594[];
extern s32 D_L10_001E0860[];
__asm__(".extern D_L10_001DE740, 4");
__asm__(".extern D_L10_001DE744, 4");
__asm__(".extern D_L10_001DE74C, 4");
extern s32 D_L10_001DE740;
extern s32 D_L10_001DE744;
extern s32 D_L10_001DE748;
extern s32 D_L10_001DE74C;
extern f32 D_L10_001DEC50;

extern void func_0039EF28(void);
extern void func_L01_004F50C8(void *, void *, s32, s32);
extern void func_L01_0042B068(s32, s32);
extern void func_003C2880(void *);
extern s32 func_L10_004F76E8(void);
extern void func_L01_00511A40(void *, s32, f32);
extern void func_L01_004B0EE0(void);
extern s32 func_L01_004BA800(void);
extern void func_L01_004A3610(void *, void *);
extern void func_L01_00451F60(s32, s32, s32);
extern void func_003A1930(s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_003A2B68(s32, s32);
extern void func_003A1798(void);
extern s32 func_L10_004399A0(s32, s32);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00456230(void *, s32);
extern s32 func_L01_00452658(s32, s32);
extern void func_0038A238(s32);
extern void func_L01_0043B510(s32);
extern void func_L01_0041A5B0(s32, s32);
extern void func_L05_00451150(void *, s32);
extern s32 func_L01_0044C108(void *);
extern void func_L05_0035A568(void *, s32);
extern void func_L10_003B8ED0(void *, s32);
extern void func_L06_0034FCC8(void *, s32);
extern void *func_003E6C08(void);
extern s32 func_L10_004F8E78(void *, s32);
extern s32 func_0038CB00(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern s32 func_L01_004561B8(void *);
extern void func_003A1C28(void);
extern s32 func_0013C170(void);
extern void func_L01_004EDE10(void);
extern void func_L01_003B1DB8(void *);
extern void func_L10_003B5B48(void *);
extern void func_L10_003B4600(void);
extern void func_L10_003B4350(s32, s32);
extern void func_L10_003B57A8(void);

/* Update for the moby that runs the level's chunk transitions and timed escape: handles the
   terminal prompts and teleports, music and voice lines, and the countdown with its beeps,
   restoring nearby enemies when it starts. When the countdown runs out the screen goes white and
   the hero dies. */
void func_L10_003B4698(M_3B4698 *moby) {
    V_3B4698 *pvars = (V_3B4698 *)moby->pvar;
    M_3B4698 *other;
    s32 voice_line;
    s32 seconds;
    s32 frames_left;
    void *hud;

    if (D_001BBC40[pvars->w1C + D_001D545C * 16] & 0x80) {
        D_001426E0[2] = 1;
        func_0039EF28();
    }
    if (D_001BBC40[pvars->w20 + D_001D545C * 16] & 0x80) {
        D_001426E0[0x20] = 1;
        func_0039EF28();
        D_001426E0[0x7A] = 1;
        func_0039EF28();
    }
    switch (moby->state) {
    case 0:
        if ((D_001BBC40[pvars->w1C + D_001D545C * 16] & 0x80) && !(D_001BBC40[pvars->w20 + D_001D545C * 16] & 0x80)) {
            func_L01_004F50C8(&D_L10_001DF380[pvars->w10].pos, &D_L10_001DF380[pvars->w10].rot, 0, 1);
            if (D_L10_001F2040[0] != 1) {
                func_L01_0042B068(1, 0);
            }
        }
        moby->b95 = 0;
        if (D_001BBC40[pvars->w20 + D_001D545C * 16] & 0x80) {
            for (other = D_L10_001DF29C; other < D_L10_001DF2A0; other++) {
                if (other->oclass == 0x1C47) {
                    func_003C2880(other);
                }
            }
        }
        moby->b30 = 0xFF;
        moby->state = 1;
        break;
    case 1:
        if (D_L10_001F2040[0] == 1) {
            if (D_L10_001D6694 == 2) {
                D_L10_001DF29C[pvars->w28].h34 |= 2;
                if (D_L10_001E5F30[0] == 2) {
                    M_3B4698 *a = &D_L10_001DF29C[pvars->w28];
                    u8 *av;
                    a->b31 = 1;
                    a->h34 &= ~1;
                    av = a->pvar;
                    *(Q_3B4698 *)((u8 *)a + 0x10) = *(Q_3B4698 *)(av + 0x70);
                    *(Q_3B4698 *)((u8 *)a + 0xF0) = *(Q_3B4698 *)(av + 0x80);
                    func_L01_004F50C8(&D_L10_001DF380[pvars->w10].pos, &D_L10_001DF380[pvars->w10].rot, 0x74, 1);
                } else {
                    D_L10_001DF29C[pvars->w28].h34 |= 1;
                    D_L10_001DF29C[pvars->w28].b31 = 0;
                    D_L10_001DF29C[pvars->w28].h34 &= ~2;
                }
            } else {
                if (D_001A4BE0.f35C == &D_L10_001DF29C[pvars->w28]) {
                    if (func_L10_004F76E8() != 0x74 && !(D_001BBC40[pvars->w1C + D_001D545C * 16] & 0x80)) {
                        func_L01_00511A40(&D_L10_001DF29C[pvars->w28].pos, 0, 1.5707964f);
                    }
                }
                D_L10_001DF29C[pvars->w28].h34 &= ~1;
                D_L10_001DF29C[pvars->w28].b31 = 1;
            }
            if (D_L10_001D6694 == 6) {
                if ((D_001BBC40[pvars->w1C + D_001D545C * 16] & 0x80) && !(D_001BBC40[pvars->w20 + D_001D545C * 16] & 0x80)) {
                    func_L01_004B0EE0();
                }
            }
        }
        if (func_L01_004BA800() == 0 && D_L10_001D6694 != 6) {
            if (D_L10_001DEC50 <= 0.01f) {
                if (D_L10_001E1520 == 1) {
                    func_L01_004A3610(&D_L10_001DF380[pvars->w04].pos, &D_L10_001DF380[pvars->w04].rot);
                    func_L01_00451F60(0x25A, 0x4B, 0);
                } else if (D_L10_001E1520 == 2) {
                    func_L01_004A3610(&D_L10_001DF380[pvars->w84].pos, &D_L10_001DF380[pvars->w84].rot);
                    func_L01_00451F60(0x25A, 0x4B, 0);
                }
                D_L10_001E1520 = 0;
            }
            if (D_L10_001F2040[0] == 0) {
                if (D_001CCFD0.h48 != pvars->w74) {
                    D_001CCFD0.h4E = 5;
                    func_003A1930(pvars->w74, 1, 0x400);
                }
            } else if (D_L10_001F2040[0] == 1) {
                if (D_001BBC40[pvars->w1C + D_001D545C * 16] & 0x80) {
                    if (D_001CCFD0.h48 != pvars->w7C) {
                        D_001CCFD0.h4E = 5;
                        func_003A1930(pvars->w7C, 0, 0x400);
                    }
                } else {
                    if (D_001CCFD0.h48 != pvars->w78) {
                        D_001CCFD0.h4E = 5;
                        func_003A1930(pvars->w78, 1, 0x400);
                    }
                }
            }
            func_0038CAD0(&D_L10_001DE744);
            if (moby->b95 == 0) {
                if (D_001CCFD0.w6C == 0 && D_001CCFD0.w24 == -1 && D_001CCFD0.w94 == 0) {
                    voice_line = -1;
                    if (!(D_001BBC40[pvars->w80 + D_001D545C * 16] & 0x80)) {
                        if (func_00382380(D_001A4C60, pvars->w6C, 0)) {
                            voice_line = pvars->w64;
                            pvars->w6C = -1;
                        } else if (func_00382380(D_001A4C60, pvars->w70, 0)) {
                            voice_line = pvars->w68;
                            pvars->w70 = -1;
                        }
                    }
                    if (voice_line == -1 && D_L10_001DE744 == 0 && D_L10_001F2040[0] == 0) {
                        if (D_L10_001DE74C < 8) {
                            if (D_L10_001DE74C == 0) {
                                voice_line = pvars->w4C;
                            } else {
                                voice_line = pvars->a30[D_L10_001DE74C - 1];
                            }
                        } else {
                            voice_line = pvars->a50[D_L10_001DE74C - 8];
                        }
                        if (++D_L10_001DE74C >= 13) {
                            D_L10_001DE74C = 0;
                        }
                        D_L10_001DE744 = D_L10_001DE740;
                    }
                    if (voice_line != -1) {
                        func_003A2B68((voice_line & 0x3FFF) + 2000, 0);
                        moby->b95 = 1;
                    }
                }
            } else if (moby->b95 == 1) {
                if (D_001CCFD0.h76 == 0 && D_001CCFD0.h9E == 3 && D_001CCFD0.h98 < 7000) {
                    func_003A1798();
                    moby->b95 = 0;
                }
            }
            if (!(D_001BBC40[pvars->w1C + D_001D545C * 16] & 0x80)) {
                if (func_L10_004399A0(D_001A4BE0.w25C0, pvars->w00)) {
                    if (D_00142BA0.w98 & 0x4000000) {
                        func_L01_00452560(0, 4, 0x855, 1, 0, 0, 0);
                        if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                            if (D_L10_002CF830[0] == 4) {
                                if (D_00142BA0.w9C >= 0) {
                                    func_L10_003B4600();
                                    {
                                        M_3B4698 *o = &D_L10_001DF29C[pvars->w18];
                                        func_L01_00456230(o, 1);
                                        o->b30 = 0xFF;
                                        o->h34 &= ~2;
                                        o->update(o);
                                    }
                                } else {
                                    func_L01_004F50C8(&D_L10_001DF380[pvars->w04].pos, &D_L10_001DF380[pvars->w04].rot, 0, 1);
                                    func_L01_00452658(0, 4);
                                    if (D_L10_001F2040[0] != 1) {
                                        func_0038A238(8);
                                        D_L10_001DEC50 = 1.0f;
                                        func_L01_0042B068(1, 0);
                                        D_L10_001E1520 = 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (func_L10_004399A0(D_001A4BE0.w25C0, pvars->w08)) {
                if (D_001BBC40[pvars->w1C + D_001D545C * 16] & 0x80) {
                    D_001426E0[0x20] = 1;
                    func_0039EF28();
                    D_001426E0[0x7A] = 1;
                    func_0039EF28();
                    func_L01_0043B510(pvars->w20);
                    func_L10_003B4600();
                    {
                        M_3B4698 *o = &D_L10_001DF29C[pvars->w2C];
                        func_L01_00456230(o, 1);
                        o->b30 = 0xFF;
                        o->h34 &= ~2;
                        o->update(o);
                    }
                } else {
                    func_L01_00452560(0, 4, 0x855, 1, 0, 0, 0);
                    if (*(s32 *)(D_001D52FC + 0x1A4) & 0x10) {
                        if (D_L10_002CF830[0] == 4) {
                            func_L01_004F50C8(&D_L10_001DF380[pvars->w0C].pos, &D_L10_001DF380[pvars->w0C].rot, 0, 1);
                            func_L01_00452658(0, 4);
                            if (D_L10_001F2040[0] != 0) {
                                func_0038A238(8);
                                D_L10_001DEC50 = 1.0f;
                                func_L01_0042B068(0, 0);
                                D_L10_001E1520 = 2;
                            }
                        }
                    }
                }
            }
            if (!(D_001BBC40[pvars->w1C + D_001D545C * 16] & 0x80)) {
                break;
            }
            if (D_001BBC40[pvars->w20 + D_001D545C * 16] & 0x80) {
                break;
            }
            if (pvars->h16 == 0) {
                if (!(D_001A8588[0] & (1 << D_001D545C))) {
                    func_L01_0041A5B0(0xCF7, 0x9E);
                }
                /* The limit is in seconds; the timer counts 50 frames a second. */
                pvars->h16 = (f32)pvars->h14 * 50.0f;
                func_L05_00451150(&D_L10_001DF29C[pvars->w24], 0x1647);
                {
                    M_3B4698 *r = &D_L10_001DF29C[pvars->w28];
                    u8 *rv;
                    pvars->w24 = -1;
                    rv = r->pvar;
                    rv[0x9F] = 1;
                    *(Q_3B4698 *)((u8 *)r + 0x10) = D_L10_001DF380[*(s32 *)(rv + 0x90)].pos;
                    *(Q_3B4698 *)((u8 *)r + 0xF0) = D_L10_001DF380[*(s32 *)(rv + 0x90)].rot;
                    r->state = 5;
                    *(s32 *)(rv + 8) = 0;
                }
                for (other = D_L10_001DF29C; other < D_L10_001DF2A0; other++) {
                    if (other->oclass == 0x1625 && func_L01_0044C108(&other->pos)) {
                        u8 *pa = other->pvar;
                        if (*(s32 *)(pa + 0x3C8)) {
                            *(s32 *)(pa + 0x3C8) = 0;
                            other->h34 &= ~2;
                            other->h34 &= ~4;
                            if (*(s32 *)(pa + 0x3A4) == -1) {
                                other->h34 &= ~0x41;
                                other->h34 |= other->pclass->h44 & 0x1000;
                                other->w98 = other->pclass->w10;
                                (*(M_3B4698 **)(pa + 0x3EC))->h34 &= ~0x41;
                                (*(M_3B4698 **)(pa + 0x3EC))->h34 |= (*(M_3B4698 **)(pa + 0x3EC))->pclass->h44 & 0x1000;
                                (*(M_3B4698 **)(pa + 0x3EC))->w98 = (*(M_3B4698 **)(pa + 0x3EC))->pclass->w10;
                                (*(M_3B4698 **)(pa + 0x3EC))->h34 &= ~2;
                                (*(M_3B4698 **)(pa + 0x3EC))->h34 &= ~4;
                            }
                        } else if (moby && moby->state != 0xFE && moby->state != 0xFD) {
                            func_L05_0035A568(other, 1);
                            func_003C2880(other);
                        }
                    } else if (other->oclass == 0x1612 && func_L01_0044C108(&other->pos)) {
                        u8 *pb = other->pvar;
                        if (*(s32 *)(pb + 0x33C)) {
                            *(s32 *)(pb + 0x33C) = 0;
                            other->state = 1;
                            other->b95 = 0;
                            other->h34 &= ~0x41;
                            other->h34 |= other->pclass->h44 & 0x1000;
                            other->w98 = other->pclass->w10;
                            (*(M_3B4698 **)(pb + 0x2DC))->h34 &= ~0x41;
                            (*(M_3B4698 **)(pb + 0x2DC))->h34 |= (*(M_3B4698 **)(pb + 0x2DC))->pclass->h44 & 0x1000;
                            (*(M_3B4698 **)(pb + 0x2DC))->w98 = (*(M_3B4698 **)(pb + 0x2DC))->pclass->w10;
                        } else if (moby && moby->state != 0xFE && moby->state != 0xFD) {
                            func_L10_003B8ED0(other, 1);
                            func_003C2880(other);
                        }
                    } else if (other->oclass == 0x1619 && func_L01_0044C108(&other->pos)) {
                        u8 *pc = other->pvar;
                        if (*(s32 *)(pc + 0x958)) {
                            *(s32 *)(pc + 0x958) = 0;
                            other->state = 1;
                            other->b95 = 0;
                            other->h34 &= ~0x41;
                            other->h34 |= other->pclass->h44 & 0x1000;
                            other->w98 = other->pclass->w10;
                        } else if (moby && moby->state != 0xFE && moby->state != 0xFD) {
                            func_L06_0034FCC8(other, 1);
                            func_003C2880(other);
                        }
                    } else if (other->oclass == 0xB && func_L01_0044C108(&other->pos)) {
                        if (*(void **)(other->pvar + 0xC)) {
                            func_003C2880(*(void **)(other->pvar + 0xC));
                        }
                        func_003C2880(other);
                    }
                }
            }
            D_L10_001DE748 = pvars->h16;
            if (D_L10_001E0860[1] != 0) {
                hud = D_L10_001E0860;
            } else {
                hud = func_003E6C08();
            }
            func_L10_004F8E78(hud, (s32)func_L10_003B57A8);
            if (func_0038CB00(&pvars->h16)) {
                func_L01_004450F0(moby, 2, -1);
                break;
            }
            frames_left = pvars->h16;
            seconds = (frames_left + 1) / 50;
            if (frames_left / 50 != seconds) {
                switch (seconds) {
                case 10:
                    if (!(D_001A8594[0] & (1 << D_001D545C))) {
                        func_L01_0041A5B0(0xCF8, 0x9F);
                    }
                case 6:
                case 7:
                case 8:
                case 9:
                case 20:
                case 30:
                case 40:
                case 50:
                    func_L01_004AAC98(2, 0x110, moby, 0x1C88);
                    break;
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                    func_L01_004AAC98(7 - seconds, 0x110, moby, 0x1C88);
                    break;
                }
            }
        } else if (D_L10_001D6694 == 2) {
            switch (D_L10_001E5F30[0]) {
            case 5:
                func_L01_003B1DB8(moby);
                break;
            case 6:
                func_L10_003B5B48(moby);
                break;
            }
        }
        break;
    case 2:
        if (func_L01_004561B8(moby)) {
            for (other = D_L10_001DF29C; other < D_L10_001DF2A0; other++) {
                if (other->oclass == 0x1C88) {
                    func_L01_00456230(other, 1);
                }
            }
            func_003A1C28();
            func_0013C170();
            func_L10_003B4350(12, 100);
            func_L01_004EDE10();
        }
        break;
    }
}
/* localdecomp:end func_L10_003B4698 */

/* localdecomp:start func_L10_003B5690 */
extern s32 func_00396968(void *, s32);
extern void func_00396E50(s32, s32, s32, s32, s32, s32 *);

/* Draws HUD icon 0xED1C + digit (the countdown's digit glyphs) stretched between two rows and
   two columns, in one color. The rows are scaled for the video mode. */
void func_L10_003B5690(u8 *digit, s32 color, f32 top, f32 bottom, f32 left, f32 right) {
    s32 colors[4];
    f32 height = bottom - top;
    f32 width = right - left;

    colors[0] = color;
    colors[1] = color;
    colors[2] = color;
    colors[3] = color;
    func_00396E50(func_00396968(digit + 0xED1C, 0), (s32)left, scale_3B5690(top), (s32)width,
                  scale_3B5690(height), colors);
}
/* localdecomp:end func_L10_003B5690 */

/* localdecomp:start func_L10_003B57A8 */
__asm__(".extern D_L10_001DE748, 4");
extern s32 D_L10_001DE748;
extern void func_0038C3B0(s32, s32, s32, s32, s32, s32);
extern void func_L01_00436020(s32, s32, f32, f32, f32, f32);
extern void func_L10_003B5690(u8 *, s32, f32, f32, f32, f32);

/* Draws the countdown from the frame count at D_L10_001DE748 as seconds and hundredths (capped
   at 99 seconds), two digits each side of a two-dot separator, on a dark box. The digits swell
   briefly just after the seconds change. */
void func_L10_003B57A8(void) {
    s32 frames_left = D_L10_001DE748;
    s32 seconds;
    s32 hundredths;
    f32 pulse;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    f32 w;
    f32 widening;
    s32 seconds_ones;
    s32 seconds_tens;
    s32 hundredths_tens;
    s32 hundredths_ones;

    seconds = frames_left / 50;
    hundredths = (frames_left - seconds * 50) * 100;
    hundredths = hundredths / 50;
    if (seconds >= 100) {
        seconds = 99;
    }
    pulse = 0.0f;
    if (hundredths > 80) {
        pulse = (f32)(hundredths - 80) / 20.0f;
    }
    seconds_ones = seconds % 10;
    seconds_tens = seconds / 10 % 10;
    hundredths_tens = hundredths / 10 % 10;
    hundredths_ones = hundredths % 10;
    func_0038C3B0(scale_3B5690(71.0f), scale_3B5690(105.0f), 200, 307, 30, 0);
    func_L01_00436020(0x60, 0x462299DE, (f32)scale_3B5690(71.0f), (f32)scale_3B5690(105.0f), 200.0f, 307.0f);
    left = 251.0f;
    right = 255.0f;
    func_L10_003B5690((u8 *)0, 0x802020D0, 82.0f, 86.0f, left, right);
    func_L10_003B5690((u8 *)0, 0x802020D0, 92.0f, 96.0f, left, right);
    widening = pulse + pulse;
    right = 250.0f - pulse;
    top = 75.0f - pulse * 3.0f;
    bottom = pulse * 3.0f + 103.0f;
    left = (right - 22.0f) - widening;
    func_L10_003B5690((u8 *)seconds_ones, 0x802020D0, top, bottom, left, right);
    right = (left - 2.0f) - pulse;
    func_L10_003B5690((u8 *)seconds_tens, 0x802020D0, top, bottom, (right - 22.0f) - widening, right);
    left = pulse + 258.0f;
    right = (left + 22.0f) + widening;
    func_L10_003B5690((u8 *)hundredths_tens, 0x802020D0, top, bottom, left, right);
    left = (right + 2.0f) + pulse;
    func_L10_003B5690((u8 *)hundredths_ones, 0x802020D0, top, bottom, left, (left + 22.0f) + widening);
}
/* localdecomp:end func_L10_003B57A8 */
