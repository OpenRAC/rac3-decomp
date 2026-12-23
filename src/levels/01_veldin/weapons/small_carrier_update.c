#include "common.h"

typedef struct { char p0[0x18]; float f18; char p1[4]; unsigned char b20; char p2[0x47]; char *p68; char p3[0x29]; unsigned char b95; } A;

/* localdecomp:start func_L01_003BCDF8 */
#include "vu0.h"
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 b20; u8 p21[0x22]; u8 b43; u8 p44[0x1C]; u8 b60; u8 p61[7]; u8 *vars;
    u8 p6C[0x29]; u8 b95; u8 p96[2]; s32 w98; u8 p9C[0x34]; f32 fD0; f32 fD4; u8 pD8[0x1C]; f32 fF4;
    f32 fF8;
} M_3BCDF8;
typedef struct {
    u8 p0[0x30]; f32 f30; u8 p34[0x32]; s16 h66; u8 p68[0xBC]; u8 v124[4]; u8 p128[0x38]; u8 v160[0xC0];
    f32 f220; f32 f224; f32 f228; u8 p22C[8]; s16 h234; u8 p236[0x9E]; f32 f2D4; u8 p2D8[0x40]; f32 f318;
    u8 p31C[4]; s32 w320; u8 p324[8]; s16 h32C; u8 p32E[2]; f32 f330; f32 f334; f32 f338; u8 p33C[0]; s16 h33C; s16 h33E;
} V_3BCDF8;
typedef struct { u8 p0[0x80]; } E_3BCDF8;
extern E_3BCDF8 D_001A30B0_003BCDF8[];
extern u8 *D_L01_0021F6C0_003BCDF8[];
__asm__(".extern D_L01_001DEA20, 8");
extern s32 D_L01_001DEA20[2];
extern int func_L01_003BD7D8(A *);
extern void func_L01_003BDC88(A *, int);
extern void func_L01_003BDF10();
extern void func_L01_003BDF98();
extern void func_L01_003BE2B0();
extern void func_L01_0040D338(void *, s32, void *, f32);
extern s32 func_L01_004561B8(void *);
extern s32 func_L01_004561E0(void *);
extern s32 func_L01_00454370(void *, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00445130(void *, s32, s32);
extern void func_L01_0045AA30(void *, void *);
extern void func_L01_00448890(void *, f32, f32, f32, f32, void *, s32);
extern void func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_003A4F28(s32);
extern void func_003C2F58(void *, s32, void *);
extern void func_003C4360(void *, f32, f32, f32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DB00(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_0038CB00(void *);
/* Update for a smaller path-bound carrier (probably a Tyhrranoid vehicle): drives along its
   path, turns towards the target and fires bursts, and on death throws debris and releases its
   passengers. */
void func_L01_003BCDF8(M_3BCDF8 *moby) {
    V_3BCDF8 *pvars = (V_3BCDF8 *)moby->vars;
    s32 substate;
    s32 knockback;
    s32 engine_sound, fire_stop_sound, fire_start_sound, death_fire_sound, death_engine_sound;
    f32 f20, f21, f12;
    u8 *path;
    u8 *end_point;
    u8 *sound_slot;
    vu0_v4 sp90, spA0, spB0, spC0;

    if (func_L01_003BD7D8((A *)moby)) {
        func_L01_003BDC88((A *)moby, 1);
        return;
    }
    engine_sound = pvars->h33C;
    if (engine_sound == -1 || *(void **)((sound_slot = (u8 *)&D_001A30B0_003BCDF8[engine_sound]) + 0xDC) != moby || *(u8 *)(sound_slot + 0xD0) == 0) {
        pvars->h33C = func_003A52A0(1, 4, moby);
    }
    substate = moby->b95;
    switch (substate) {
    case 0:
        if (moby->b20 != 8) {
            if (func_L01_004561E0(moby) != 0 || moby->b20 == 3) {
                func_L01_004450F0(moby, 2, -1);
            }
            if (pvars->h234 == 1) {
                func_L01_004450F0(moby, 1, 1);
            }
        }
        break;
    case 1:
        if (moby->b20 != 8) {
            func_L01_004561E0(moby);
            if (pvars->h234 == substate) {
                func_L01_00445130(moby, 4, -1);
            } else {
                fire_stop_sound = pvars->h33E;
                if (fire_stop_sound != -1) {
                    sound_slot = (u8 *)&D_001A30B0_003BCDF8[fire_stop_sound];
                    if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                        func_003A4F28(fire_stop_sound);
                    }
                    pvars->h33E = -1;
                }
                func_L01_004450F0(moby, 1, 0);
            }
        }
        break;
    default:
        break;
    }
    switch (moby->b20) {
    case 2:
        if (moby->b43 != 1) {
            func_003C3A10(moby, 1, 0, 8);
        }
        if (pvars->w320 != -1) {
            sp90.x = func_0038D098(func_0038D160(pvars->f220 - moby->pos.x, pvars->f224 - moby->pos.y));
            sp90.y = func_0038D0B0(func_0038D160(pvars->f220 - moby->pos.x, pvars->f224 - moby->pos.y));
            sp90.z = 0;
            *(vu0_q *)&spA0 = *(vu0_q *)(D_L01_0021F6C0_003BCDF8[pvars->w320] + 0x10);
            vec_sub_ab(&spA0, &spA0, &moby->pos);
            f12 = func_0038CEA8(&spA0);
            func_003C4360(&pvars->f330, f12, pvars->f338 * 0.00040000002f, pvars->f338 * 0.00040000002f, pvars->f334 * 0.020000002f);
            func_0038CF68(&spA0, &spA0, pvars->f330);
            func_L01_0045AA30(moby, &spA0);
        }
        if (moby->b60 & 2) {
            func_L01_004450F0(moby, 3, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            if (moby->b43 != 0) {
                func_003C3A10(moby, 0, 0, 8);
            }
            pvars->h32C = 5;
            fire_start_sound = pvars->h33E;
            if (fire_start_sound == -1 || *(void **)((sound_slot = (u8 *)&D_001A30B0_003BCDF8[fire_start_sound]) + 0xDC) != moby || *(u8 *)(sound_slot + 0xD0) == 0) {
                pvars->h33E = func_003A52A0(0, 4, moby);
            }
        }
        if (pvars->w320 != -1) {
            sp90.x = func_0038D098(func_0038D160(pvars->f220 - moby->pos.x, pvars->f224 - moby->pos.y));
            sp90.y = func_0038D0B0(func_0038D160(pvars->f220 - moby->pos.x, pvars->f224 - moby->pos.y));
            sp90.z = 0;
            f20 = moby->fD0 * sp90.x + moby->fD4 * sp90.y;
            f21 = sp90.z;
            path = D_L01_0021F6C0_003BCDF8[pvars->w320];
            end_point = path + 0x10;
            if (!(f21 < f20)) {
                end_point = end_point + (*(s32 *)path - 1) * 16;
            }
            *(vu0_q *)&spA0 = *(vu0_q *)end_point;
            vec_sub_ab(&spA0, &spA0, &moby->pos);
            {
                f32 q = f20 / func_0038CEA8(&sp90);
                if (!(f21 < f20)) q = -q;
                func_003C4360(&pvars->f330, q, pvars->f338 * 0.00040000002f, pvars->f338 * 0.00040000002f, pvars->f334 * 0.020000002f);
            }
            func_0038CF68(&spA0, &spA0, pvars->f330);
            func_L01_0045AA30(moby, &spA0);
        }
        func_L01_00448890(&moby->fF8, pvars->f318, 0.040000003f, 0.040000003f, 2.0000002f, &pvars->v124, 0);
        func_003C2F58(moby, 0, &sp90);
        f12 = func_0038DB00(func_0038D160(func_0038CF38(&pvars->f220, &sp90), sp90.z - pvars->f228), moby->fF4);
        if (1.5707964f < f12) {
            f12 = 1.5707964f;
        } else if (f12 < 0.0f) {
            f12 = 0.0f;
        }
        pvars->f2D4 = f12;
        if (func_0038CB00(&pvars->h32C)) {
            func_003C2F58(moby, 0xC, &spA0);
            func_003C2F58(moby, 0xB, &spB0);
            vec_sub_ab(&spC0, &spB0, &spA0);
            func_0038CF68(&spC0, &spC0, 0.70000005f);
            func_L01_003BE2B0(moby, 0);
            pvars->h32C = 5;
        }
        break;
    case 8:
        if (func_L01_004561B8(moby)) {
            if (pvars->h66 < 3) {
                pvars->h66++;
            }
        }
        knockback = func_L01_00454370(moby, pvars->v160);
        death_fire_sound = pvars->h33E;
        if (death_fire_sound != -1) {
            sound_slot = (u8 *)&D_001A30B0_003BCDF8[death_fire_sound];
            if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                func_003A4F28(death_fire_sound);
            }
            pvars->h33E = -1;
        }
        if ((knockback & 1) || pvars->f30 <= 0.0f) {
            death_engine_sound = pvars->h33C;
            if (death_engine_sound != -1) {
                sound_slot = (u8 *)&D_001A30B0_003BCDF8[death_engine_sound];
                if (*(void **)(sound_slot + 0xDC) == moby && *(u8 *)(sound_slot + 0xD0) != 0) {
                    func_003A4F28(death_engine_sound);
                }
            }
            pvars->h33C = -1;
            func_003A52A0(2, 0, moby);
            moby->w98 = 0;
            func_L01_003BDF10(moby);
            func_L01_003303B8((u8 *)&moby->pos, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            func_L01_003BDC88((A *)moby, 1);
            return;
        }
        if (knockback & 2) {
            func_L01_004450F0(moby, 1, 0);
        }
        break;
    default:
        break;
    }
    if (moby->b95 != 0) {
        func_L01_0040D338(moby, pvars->h66, D_L01_001DEA20, 1.0f);
    }
    func_L01_003BDF98(moby);
}
/* localdecomp:end func_L01_003BCDF8 */

/* localdecomp:start func_L01_003BD608 */
typedef struct { u8 p0[0x43]; u8 b43; u8 p44[0x54]; s32 f98; u8 p9C[0xE]; s16 hAA; } R_BD608;
typedef struct { u8 p0[0x324]; s32 f324; s32 f328; } P_BD608;
extern u8 *D_L01_001E001C_a;
__asm__(".extern D_L01_001E001C_a, 16");
extern u8 *D_L01_001E001C_b;
__asm__(".extern D_L01_001E001C_b, 16");
extern s32 D_001E0058_sda;
__asm__(".extern D_001E0058_sda, 4");
extern s16 *D_L01_0021DE20[];
extern void func_00444D90(void *, s32, s32, s32);
extern void func_L01_0044FD88(void *, void *, s32, s32);
/* Seats the carrier's passengers: keeps the pilot on joint 1 and the group members of classes
   0x16BD and 0x16E4 on joints 2 up, setting their animation and switching off their collision. */
void func_L01_003BD608(void *carrier, P_BD608 *pvars) {
    R_BD608 *passenger;
    s16 *member;
    s32 seat;
    if (pvars->f324 != -1) {
        passenger = (R_BD608 *)(D_L01_001E001C_a + (pvars->f324 << 8));
        if (passenger->b43 != 5) func_00444D90(passenger, 5, 0, 6);
        func_L01_0044FD88(carrier, passenger, 1, 0);
        passenger->f98 = 0;
    }
    if (pvars->f328 != -1) {
        seat = 0;
        member = D_L01_0021DE20[pvars->f328];
        while ((pvars->f328 & 0xFF) != 0xFF && pvars->f328 <= D_001E0058_sda && member != 0 && (member[-1] >= 0 || member == D_L01_0021DE20[pvars->f328])) {
            passenger = (R_BD608 *)(D_L01_001E001C_b + ((*(u16 *)member & 0x7FFF) << 8));
            if (passenger == 0) break;
            switch (passenger->hAA) {
            case 0x16BD:
                if (passenger->b43 != 0) func_00444D90(passenger, 0, 0, 6);
                break;
            case 0x16E4:
                if (passenger->b43 != 5) func_00444D90(passenger, 5, 0, 6);
                break;
            }
            if (passenger->hAA == 0x16BD || passenger->hAA == 0x16E4) {
                func_L01_0044FD88(carrier, passenger, seat + 2, 0);
                seat++;
                passenger->f98 = 0;
            }
            member++;
        }
    }
}
/* localdecomp:end func_L01_003BD608 */

/* localdecomp:start func_L01_003BD7D8 */
typedef struct { char p0[0x18]; float f18; } B;
typedef struct S {
    char p0[0x30]; float f30; char p1[0xa]; unsigned char b3e; char p2[0x20]; unsigned char b5f; char p3[6]; short h66;
    char p4[0xf8]; char r160[0x190]; int w2f0; float f2f4; int w2f8; float f2fc; char p6[0x20]; int w320;
} S;
extern B *D_L01_0021F6C0[];
extern int func_L01_003BD9A8(void *);
extern int func_L01_00452FB0(A *, void *, int, int, int);
extern void func_L01_003BD608(void *, P_BD608 *);
extern void func_L01_003BDC88(A *, int);
extern void func_L01_00456BD0(A *, int);
extern void func_L01_00456C98(A *, int, int, int, int, int, int, int, int, int, float, float, float);
/* Per-frame upkeep of the smaller carrier: initializes it, takes hits, seats passengers while it
   has health, follows its path's height, joins the enemy roster and searches for a target.
   Returns 1 only when initialisation asks the update to stop. */
int func_L01_003BD7D8(A *moby) {
    S *pvars = (S *)moby->p68;
    if (moby->b20 == 0 && func_L01_003BD9A8(moby)) return 1;
    if (func_L01_00452FB0(moby, pvars->r160, 0, 0, 0)) {
        if (pvars->h66 < 3) pvars->h66++;
    }
    if (0.0f < pvars->f30) func_L01_003BD608(moby, pvars);
    if (pvars->b3e == 2) func_L01_003BDC88(moby, 1);
    if (pvars->b5f) func_L01_00456BD0(moby, 5); else func_L01_00456BD0(moby, 3);
    if (pvars->w320 != -1) moby->f18 = D_L01_0021F6C0[pvars->w320]->f18;
    if (pvars->b5f) {
        if (moby->b95 == 0) func_L01_00456C98(moby, pvars->w2f0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2f4, 10.0f, 1.0f);
        else func_L01_00456C98(moby, pvars->w2f8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2fc, 10.0f, 1.0f);
    } else {
        func_L01_00456C98(moby, pvars->w2f8, 0, 0, 0, 0, 1, 0, 0, 0, pvars->f2fc, 10.0f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L01_003BD7D8 */

/* localdecomp:start func_L01_003BD9A8 */
#include "vu0.h"
typedef struct { u8 p0[0x24]; f32 f24; } C_BD9A8;
typedef struct {
    u8 p0[0x10]; vu0_v4 pos; u8 p20[4]; C_BD9A8 *p24; u8 p28[4]; f32 f2C;
    u8 p30[0x13]; u8 b43; u8 p44[0x24]; u8 *p68; u8 p6C[0x10]; s16 h7C;
    u8 p7E[0x72]; vu0_v4 rot;
} M_BD9A8;
typedef struct {
    u8 p0[0x30]; f32 f30; s16 h34; u8 p36[2]; u8 b38; u8 b39; u8 p3A[4]; u8 b3E; u8 b3F; f32 f40;
    u8 p44[0x14]; u8 b58; u8 p59; u8 b5A; u8 p5B[3]; u8 b5E; u8 b5F; u8 p60[4]; u8 b64;
    u8 p65[0xB]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80; u8 p84[0x18]; f32 f9C; f32 fA0;
    u8 pA4[4]; s32 wA8; u8 pAC[0xC4]; u8 b170; u8 b171; u8 b172; u8 p173[0x1D];
    f32 f190; f32 f194; u8 p198[4]; f32 f19C; u8 p1A0[8]; u8 b1A8; u8 p1A9[0x2E];
    u8 b1D7; u8 b1D8; u8 b1D9; u8 b1DA; u8 b1DB; u8 p1DC[0x64]; s32 w240; u8 p244[0xA];
    u8 b24E; u8 b24F; u8 p250[0xB0]; f32 f300; u8 p304[0xC]; vu0_v4 v310; s32 w320;
    u8 p324[8]; s16 h32C; s16 h32E; s32 w330; f32 f334; f32 f338;
} P_BD9A8;
typedef struct { void (*f0)(void *); } V_BD9A8;
extern f32 func_00382538(void);
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038D160(f32, f32);
extern void *func_L01_0043B548(s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
/* Initializes the smaller carrier: walker settings from its pvars, hit reaction and health, and,
   if it has a path, places it on the first point turned across the path. Returns 0. */
int func_L01_003BD9A8(void *arg) {
    M_BD9A8 *moby = arg;
    P_BD9A8 *pvars = (P_BD9A8 *)moby->p68;
    moby->f2C = moby->p24->f24;
    pvars->f300 = func_00382538();
    moby->h7C = 0x1F;
    pvars->f190 = 0.5f;
    pvars->b1D7 = 1;
    pvars->b171 = 2;
    pvars->b1A8 = 0xFF;
    pvars->b172 = 2;
    pvars->b1D8 = 2;
    pvars->b1D9 = 2;
    pvars->b1DA = 0;
    pvars->f194 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->b170 = 8;
    pvars->f19C = 0.15f;
    pvars->b1DB = 0xFF;
    pvars->f70 = 0.9f;
    pvars->f74 = 0.05f;
    pvars->f78 = 0.5f;
    pvars->f80 = 0.7853982f;
    pvars->fA0 = 0.34906584f;
    pvars->wA8 |= 4;
    pvars->f9C = 0.00392f;
    func_L01_0045BD78(moby, pvars->f338 * 0.00040000002f, pvars->f334 * 0.020000001f,
                      pvars->f338 * 0.017453292f * 0.00040000002f, pvars->f334 * 0.017453292f * 0.020000001f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->h34 == 0) {
        pvars->h34 = 4;
        pvars->f30 = 4.0f;
    }
    pvars->f40 = 0.75f;
    pvars->b38 = 2;
    pvars->b39 = 1;
    pvars->b3E = 1;
    pvars->b3F = 0;
    pvars->b64 = 0;
    if (pvars->w320 != -1) {
        vu0_v4 *path = (vu0_v4 *)D_L01_0021F6C0[pvars->w320];
        vu0_v4 up;
        vu0_v4 along;
        vu0_v4 across;
        moby->pos = path[1];
        *(vu0_q *)&up = 0;
        up.z = 1.0f;
        if (pvars->h32E == 0) vec_sub_ba(&along, &path[*(s32 *)path], &path[1]);
        else vec_sub_ab(&along, &path[1], &path[*(s32 *)path]);
        func_0038CE90(&across, &along, &up);
        moby->rot.z = func_0038D160(across.x, across.y);
        pvars->v310 = moby->rot;
    }
    pvars->b5E = 0;
    pvars->b5F = 0;
    pvars->h32C = 0;
    pvars->w330 = 0;
    if (pvars->w240 > 0) {
        V_BD9A8 *iface = func_L01_0043B548(0x19E1, 0x6C);
        pvars->w240 = -1;
        if (moby->b43 != 1) func_003C3A10(moby, 1, 0, 0);
        pvars->b24E = 7;
        pvars->b24F = 2;
        iface->f0(moby);
    } else {
        func_L01_004450F0(moby, 1, 0);
    }
    return 0;
}
/* localdecomp:end func_L01_003BD9A8 */

/* localdecomp:start func_L01_003BDC88 */
typedef struct { void (*f0)(void *); void (*f4)(void *); s32 p8, pC; void (*f10)(void *); } V_BDC88;
typedef struct { char p0[0x240]; s32 f240; char p1[0xE0]; s32 f324; s32 f328; } O_BDC88;
extern u8 *D_L01_001E001C;
__asm__(".extern D_L01_001E001C, 16");
extern s16 *D_L01_0021DE20[];
extern u8 *D_001E001C_sda;
__asm__(".extern D_001E001C_sda, 4");
extern s32 D_001E0058_sda;
__asm__(".extern D_001E0058_sda, 4");
extern void *func_L01_0043B548(s32, s32);
extern s32 func_L01_0043B930(s32);
extern s32 func_L01_0043B960(s32);
extern void func_L01_00439300(void *);
/* Releases the carrier with its pilot and group: through the class 0x19E1 interface when pvars
   +0x240 is set, otherwise by removing each moby. A non-zero flag calls the interface's second
   hook for the carrier. */
void func_L01_003BDC88(A *moby, int flag) {
    O_BDC88 *pvars = (O_BDC88 *)moby->p68;
    V_BDC88 *iface;
    s16 *member;
    if (pvars->f240) {
        iface = func_L01_0043B548(0x19E1, 0x6C);
        if (pvars->f324 != -1) {
            iface->f10(D_L01_001E001C + (pvars->f324 << 8));
            pvars->f324 = -1;
        }
        if (pvars->f328 != -1) {
            if (func_L01_0043B960(pvars->f328)) {
                while (!func_L01_0043B930(pvars->f328)) {
                    iface->f10(D_L01_001E001C + ((*D_L01_0021DE20[pvars->f328] & 0x7FFF) << 8));
                }
                pvars->f328 = -1;
            } else {
                member = D_L01_0021DE20[pvars->f328];
                while ((pvars->f328 & 0xFF) != 0xFF && pvars->f328 <= D_001E0058_sda && member && (member[-1] >= 0 || member == D_L01_0021DE20[pvars->f328])) {
                    u8 *rider = D_L01_001E001C + ((*(u16 *)member & 0x7FFF) << 8);
                    if (!rider) break;
                    iface->f10(rider);
                    member++;
                }
                pvars->f328 = -1;
            }
        }
        iface->f0(moby);
        if (flag) iface->f4(moby);
    } else {
        if (pvars->f324 != -1) func_L01_00439300(D_001E001C_sda + (pvars->f324 << 8));
        if (pvars->f328 != -1) {
            member = D_L01_0021DE20[pvars->f328];
            while ((pvars->f328 & 0xFF) != 0xFF && pvars->f328 <= D_001E0058_sda && member && (member[-1] >= 0 || member == D_L01_0021DE20[pvars->f328])) {
                u8 *rider = D_L01_001E001C + ((*(u16 *)member & 0x7FFF) << 8);
                if (!rider) break;
                func_L01_00439300(rider);
                member++;
            }
        }
        func_L01_00439300(moby);
    }
}
/* localdecomp:end func_L01_003BDC88 */
