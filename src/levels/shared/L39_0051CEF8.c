#include "common.h"

/* localdecomp:start func_L39_0051CEF8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051CEF8;

typedef struct {
    u8 pad0[0xAA];
    s16 type;
} T_0051CEF8;

typedef struct {
    u8 pad0[0x7C];
    f32 f7C;
    s32 f80;
    s32 f84;
    u8 pad88[0x8];
    s32 f90;
    u8 pad94[0x8];
    s32 f9C;
} P_0051CEF8;

typedef struct {
    u8 pad0[0x10];
    V4_0051CEF8 pos;
    u8 b20;
    u8 pad21[0x10];
    u8 b31;
    u8 pad32[0x11];
    u8 b43;
    u8 pad44[0x4];
    f32 f48;
    u8 pad4C[0x14];
    u8 b60;
    u8 pad61[0x7];
    P_0051CEF8 *pv;
    u8 pad6C[0x3];
    u8 b6F;
    u8 pad70[0x38];
    u8 bA8;
    u8 padA9[0x47];
    V4_0051CEF8 vF0;
} M_0051CEF8;

typedef struct {
    u8 pad0[0x240];
    M_0051CEF8 *f240;
    u8 pad244[0x10];
    s32 f254;
    u8 pad258[0x23];
    u8 b27B;
} C_0051CEF8;

typedef struct {
    u8 pad0[0x1A4];
    s32 f1A4;
    u8 pad1A8[0x2C];
    s32 f1D4;
} G_0051CEF8;

typedef struct {
    u8 pad0[0x20];
    u8 v20[0x80];
    V4_0051CEF8 vA0;
    V4_0051CEF8 vB0;
    u8 padC0[0x60];
    V4_0051CEF8 v120;
    u8 pad130[0xE84];
    f32 fFB4;
    u8 padFB8[0xA52];
    u8 b1A0A;
    u8 pad1A0B[0x9];
    u8 b1A14;
    u8 pad1A15[0xA43];
    s32 f2458;
    u8 pad245C[0x70];
    u32 f24CC;
    s32 f24D0;
    u8 pad24D4[0x5C];
    C_0051CEF8 *f2530;
    G_0051CEF8 *f2534;
    u8 pad2538[0x10];
    s32 f2548;
    u8 pad254C[0x27E4];
    V4_0051CEF8 v4D30;
} Pl_0051CEF8;

typedef struct O_0051CEF8 O_0051CEF8;
typedef struct {
    u8 pad0[0x1C];
    s32 (*f1C)(O_0051CEF8 *, s32);
} VT_0051CEF8;
struct O_0051CEF8 {
    u32 f0;
    u8 pad4[0x10];
    VT_0051CEF8 *vt;
};

typedef struct {
    u8 pad0[0x20];
    T_0051CEF8 *f20;
} H_0051CEF8;

typedef struct {
    u32 f0;
} I_0051CEF8;

typedef struct {
    u8 pad0[0x2D8];
    I_0051CEF8 *f2D8;
    u8 pad2DC[0x34];
    f32 f310;
} R_0051CEF8;

typedef struct {
    V4_0051CEF8 a;
    V4_0051CEF8 b;
} Q_0051CEF8;

extern Pl_0051CEF8 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 D_L39_0024DE80[];
extern T_0051CEF8 *D_L39_0025F758 __attribute__((section(".data")));
extern f32 D_L39_0024A860;
__asm__(".extern D_L39_0024A860, 4");
extern f32 D_L39_0024A864;
__asm__(".extern D_L39_0024A864, 4");
extern f32 D_L39_0024A868;
__asm__(".extern D_L39_0024A868, 4");
extern f32 D_L39_0024A86C;
__asm__(".extern D_L39_0024A86C, 4");
extern f32 D_L39_0024A870;
__asm__(".extern D_L39_0024A870, 4");
extern f32 D_L39_0024A874;
__asm__(".extern D_L39_0024A874, 4");
extern f32 D_L39_0024A878;
__asm__(".extern D_L39_0024A878, 4");

extern void func_L39_0051DD30(void *, s32, s32);
extern void *func_L01_00447490(void *, s32, s32);
extern O_0051CEF8 *func_L39_0061CEA0(void *);
extern void func_L01_004471A8(void *, f32);
extern s32 func_0038CAD0(void *);
extern void func_L39_00620AF8(void *, s32, s32, s32);
extern void func_0038D328(void *, void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L39_005C42E8(s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern R_0051CEF8 *func_L39_0061D7B0(void *);
extern void func_L39_006384B0(void *);
extern s32 func_L39_005B4398(s32);
extern void func_L39_00632D78(void *, s32, f32);
extern void func_L39_00633308(void *, s32, f32, f32, f32);
extern void func_L39_00633620(void *, f32, f32);
extern void func_L39_00633670(void *, f32);
extern s32 func_L39_00554E60(void *, void *, void *, f32, f32, f32, f32);
extern f32 func_003C3D30(void *, s32, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_004561B8(void *);
extern void func_L39_00630548(void *);
extern void func_L39_0063B0A8(void *);

/* Update of the moby that stands in for a morphed multiplayer player (probably the Morph-O-Ray
   creature). Ends the morph on damage, timeout or a fast class 0x107C/0x107E moby; otherwise
   runs its idle, button-action, airborne and falling states, moving it with the player's stick,
   and copies its position and rotation to the player. */
void func_L39_0051CEF8(M_0051CEF8 *moby) {
    P_0051CEF8 *pvars = moby->pv;
    Pl_0051CEF8 *player = D_L39_0024CE20[pvars->f9C];
    O_0051CEF8 *attacker_guber;
    H_0051CEF8 *hit;
    R_0051CEF8 *guber;
    T_0051CEF8 *touching;
    s32 buttons;
    s32 jump_mask;
    s32 anim;
    u8 is_local;
    s32 move_result;
    f32 roll;
    Q_0051CEF8 move;
    V4_0051CEF8 correction;

    if (pvars->f84 > 0 || player == 0 || player->f2458 == 0) {
        func_L39_0051DD30(moby, pvars->f84 == 2, pvars->f84 == 3);
        return;
    }
    if (player->b1A14 != 0) {
        hit = func_L01_00447490(moby, 0xB030001, 0);
        if (hit != 0) {
            if (hit->f20 != 0) {
                attacker_guber = func_L39_0061CEA0(hit->f20);
            } else {
                attacker_guber = 0;
            }
            if (attacker_guber == 0 || attacker_guber->vt->f1C(attacker_guber, player->f2548) == 0
                || (hit->f20 != 0 && hit->f20->type == 0x18AB)) {
                player->f24CC = attacker_guber != 0 ? attacker_guber->f0 : 0xFFFFFFFF;
                player->f24D0 = -1;
                func_L39_00620AF8(player, 0, 0, 0);
                return;
            }
        }
    }
    moby->bA8 = 0xFF;
    func_L01_004471A8(moby, 0.5f);
    func_0038CAD0(&pvars->f80);
    if (pvars->f80 == 0 && player != 0 && player->b1A14 != 0) {
        func_L39_00620AF8(player, 1, 0, 0);
        return;
    }
    is_local = player->b1A14;
    if (is_local != 0) {
        V4_0051CEF8 *pos = &moby->pos;
        player->vA0 = *pos;
        player->vB0 = moby->vF0;
        player->b1A0A = 2;
        func_0038D328(player->v20, &player->vB0);
        if (moby->b31 != 0 && func_L01_0040E548(D_L39_0024DE80, pos) < 144.0f) {
            func_L01_004472C0(moby);
            moby->b6F = 11;
        }
    } else {
        if (moby->b31 != 0 && func_L01_0040E548(D_L39_0024DE80, &moby->pos) < 144.0f) {
            func_L01_004472C0(moby);
            moby->b6F = 11;
        }
    }

    switch (moby->b20) {
    case 0:
        func_L01_004450F0(moby, 1, -1);
        break;
    case 1:
        moby->f48 = 1.0f;
        if (player->f2534->f1D4 == 0) {
            func_L01_004450F0(moby, 4, -1);
            pvars->f90 = (func_L39_005B43C8(400, 600) * 5 + 2) / 6;
            if (moby->b43 != 2) {
                func_003C3A10(moby, 2, 0, 3);
            }
            moby->f48 = D_L39_0024A868;
        } else {
            jump_mask = func_L39_005C42E8(0x40, 0);
            buttons = player->f2534->f1A4;
            if (buttons & jump_mask) {
                func_L01_004450F0(moby, 6, -1);
                pvars->f90 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
                if (moby->b43 != 5) {
                    func_003C3A10(moby, 5, 0, 3);
                }
            } else if (buttons & 0x80) {
                func_L01_004450F0(moby, 5, -1);
                pvars->f90 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
                if (moby->b43 != 3) {
                    func_003C3A10(moby, 3, 0, 8);
                }
            } else if (buttons & 0x20) {
                func_L01_004450F0(moby, 7, -1);
                pvars->f90 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
                if (moby->b43 != 4) {
                    func_003C3A10(moby, 4, 0, 8);
                }
            } else if (moby->b60 & 2) {
                roll = func_L39_005B4410(0.0f, 100.0f);
                if (0.0f <= roll && roll < 50.0f) {
                    if (moby->b43 != 0) {
                        func_003C3A10(moby, 0, 0, 8);
                    }
                }
                if (50.0f <= roll && roll < 100.0f) {
                    if (moby->b43 != 1) {
                        func_003C3A10(moby, 1, 0, 8);
                    }
                }
            }
        }
        move.a = moby->pos;
        move.a.z += 0.5f;
        if (func_L01_003FB640(&move.a, 4, moby, D_L39_0024A874) == 0) {
            break;
        }
        touching = D_L39_0025F758;
        if (touching == 0) {
            break;
        }
        if (touching->type != 0x107C && touching->type != 0x107E) {
            break;
        }
        guber = func_L39_0061D7B0(touching);
        if (fabs_asm(guber->f310) > 0.06000000238418579f) {
            player->f24CC = guber->f2D8 != 0 ? guber->f2D8->f0 : 0xFFFFFFFF;
            player->f24D0 = -1;
            func_L39_00620AF8(player, 0, 1, 0);
        }
        break;
    case 5:
        func_L39_006384B0(player);
        if ((moby->b60 & 2) && moby->b43 != 3) {
            func_003C3A10(moby, 3, 0, 8);
        }
        if (func_0038CAD0(&pvars->f90) != 0) {
            func_L01_004450F0(moby, 1, -1);
            pvars->f90 = (func_L39_005B43C8(120, 600) * 5 + 2) / 6;
            if (moby->b43 != func_L39_005B4398(2)) {
                func_003C3A10(moby, func_L39_005B4398(2), 0, 8);
            }
        }
        break;
    case 6:
        if (moby->b60 & 2) {
            func_L01_004450F0(moby, 1, -1);
            pvars->f90 = (func_L39_005B43C8(120, 600) * 5 + 2) / 6;
            if (moby->b43 != func_L39_005B4398(2)) {
                anim = func_L39_005B4398(2);
                goto set_anim;
            }
        }
        goto tail4;
    case 7:
        func_L39_006384B0(player);
        if (moby->b60 & 2) {
            func_L01_004450F0(moby, 1, -1);
            pvars->f90 = (func_L39_005B43C8(120, 600) * 5 + 2) / 6;
            if (moby->b43 != func_L39_005B4398(2)) {
                func_003C3A10(moby, func_L39_005B4398(2), 0, 8);
            }
        }
        break;
    case 4:
        if (player->f2534->f1D4 != 0) {
            func_L01_004450F0(moby, 1, -1);
            pvars->f90 = (func_L39_005B43C8(400, 600) * 5 + 2) / 6;
        }
        moby->f48 = D_L39_0024A868;
        jump_mask = func_L39_005C42E8(0x40, 0);
        buttons = player->f2534->f1A4;
        if (buttons & jump_mask) {
            func_L01_004450F0(moby, 6, -1);
            pvars->f90 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
            if (moby->b43 != 5) {
                func_003C3A10(moby, 5, 0, 8);
            }
        } else if (buttons & 0x80) {
            func_L01_004450F0(moby, 5, -1);
            pvars->f90 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
            if (moby->b43 != 3) {
                func_003C3A10(moby, 3, 0, 8);
            }
        } else if (buttons & 0x20) {
            func_L01_004450F0(moby, 7, -1);
            pvars->f90 = (func_L39_005B43C8(180, 360) * 5 + 2) / 6;
            anim = 4;
            if (moby->b43 != anim) {
            set_anim:
                func_003C3A10(moby, anim, 0, 8);
            }
        }
    tail4:
        func_L39_00632D78(player, 0, D_L39_0024A860 * 0.020000001415610313f);
        func_L39_00633308(player, 0, 0.14400000870227814f, 0.36f, 0.24434609711170197f);
        moby->vF0.z = player->vB0.z;
        func_L39_00633620(player, D_L39_0024A864 * 0.014800000935792923f, D_L39_0024A864 * 0.012f);
        func_L39_00633670(player, 99999.0f);
        vec_add_ba(&move.a, &moby->pos, &player->v120);
        move.b = moby->pos;
        pvars->f7C = -0.04000000283122063f;
        move.a.z += pvars->f7C;
        move_result = func_L39_00554E60(moby, &move, player, D_L39_0024A874, D_L39_0024A878, D_L39_0024A870, -1.0f);
        if (move_result >= 3) {
            func_L39_00620AF8(player, 0, 1, move_result == 4);
            return;
        }
        if (pvars->f7C < 0.0f && (move_result == 0 || move_result == 1)) {
            if (D_L39_0024A86C < moby->pos.z - func_003C3D30(&moby->pos, 0, moby, 0.5f)) {
                pvars->f7C = 0.0f;
                func_L01_004450F0(moby, 3, -1);
            }
        }
        if (player->b1A14 == 0) {
            vec_sub_ba(&correction, &player->v4D30, &moby->pos);
            func_0038CE20(&correction, &correction, 0.1f);
            vec_add_ab(&moby->pos, &moby->pos, &correction);
        }
        break;
    case 3:
        if (func_L01_004561B8(moby) != 0) {
            pvars->f7C = 0.0f;
        }
        pvars->f7C -= 0.00392f;
        func_L39_00632D78(player, 0, D_L39_0024A860 * 0.5f * 0.020000001415610313f);
        func_L39_00633308(player, 0, 0.14400000870227814f, 0.36f, 0.24434609711170197f);
        moby->vF0.z = player->vB0.z;
        func_L39_00633620(player, D_L39_0024A864 * 0.014800000935792923f, D_L39_0024A864 * 0.012f);
        func_L39_00633670(player, 99999.0f);
        vec_add_ba(&move.a, &moby->pos, &player->v120);
        if (0.0f < player->fFB4 && moby->pos.z - func_003C3D30(&moby->pos, 0, 0, 0.5f) < 0.4f) {
            if (moby->b43 != 2) {
                func_003C3A10(moby, 2, 0, 3);
            }
        } else {
            if (moby->b43 != 0) {
                func_003C3A10(moby, 0, 0, 3);
            }
        }
        move.a.z += pvars->f7C;
        move_result = func_L39_00554E60(moby, &move, player, D_L39_0024A874, D_L39_0024A878, D_L39_0024A870, -1.0f);
        if (move_result >= 3) {
            func_L39_00620AF8(player, 0, 1, move_result == 4);
            return;
        }
        if (move_result == 2) {
            pvars->f7C = 0.0f;
            func_L01_004450F0(moby, 0, -1);
        }
        break;
    }

    if (moby->b20 == 1 || moby->b20 == 7 || moby->b20 == 5) {
        if (D_L39_0024A86C < moby->pos.z - func_003C3D30(&moby->pos, 0, moby, 0.5f)) {
            pvars->f7C = 0.0f;
            func_L01_004450F0(moby, 3, -1);
        }
    }
    if (player != 0) {
        player->vA0 = moby->pos;
        player->vB0 = moby->vF0;
        func_L39_00630548(player);
        func_L39_0063B0A8(player);
        player->f2530->f240 = moby;
        player->f2530->f254 = 0;
        player->f2530->b27B = 1;
    }
}
/* localdecomp:end func_L39_0051CEF8 */

/* localdecomp:start func_L39_0051DB38 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051DB38;
typedef struct {
    u8 pad0[0x74];
    s16 s74;
    s16 s76;
    u8 pad78[4];
    s32 f7C;
    s32 f80;
    u8 pad84[4];
    f32 f88;
    u8 pad8C[4];
    s32 f90;
    s32 f94;
    s32 f98;
    s32 f9C;
} P_0051DB38;
typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Q_0051DB38;
typedef struct {
    u8 pad0[0x10];
    V4_0051DB38 v10;
    u8 b20;
    u8 pad21[3];
    Q_0051DB38 *p24;
    u8 pad28[8];
    u8 b30;
    u8 b31;
    s16 s32;
    u8 pad34[0x34];
    P_0051DB38 *p68;
    u8 pad6C[0x2C];
    s32 f98;
    u8 pad9C[0x54];
    V4_0051DB38 vF0;
} O_0051DB38;
typedef struct {
    u8 pad0[0x40];
    V4_0051DB38 v40;
    u8 pad50[0x50];
    V4_0051DB38 vA0;
    u8 padB0[0x228];
    s16 s2D8;
    u8 pad2DA[0x226A];
    s32 f2544;
} A_0051DB38;
extern O_0051DB38 *func_003C24B0(s32, s32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(V4_0051DB38 *, V4_0051DB38 *, s32, s32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_0051E2B0(O_0051DB38 *);
extern void func_003C7C38(O_0051DB38 *);
extern V4_0051DB38 D_L39_0025F760[];
extern s32 D_001A5DF8[];

/* Spawns the stand-in moby (class 0x1080) for morphed player a1 at moby a0, adds it to the live
   list and returns it, or 0 if none is free. a2 is the time the morph was sent, used to age it
   by the network delay. */
O_0051DB38 *func_L39_0051DB38(O_0051DB38 *source, A_0051DB38 *player, s32 sent_time) {
    O_0051DB38 *moby = func_003C24B0(0x1080, 0xA0);
    P_0051DB38 *pvars;
    V4_0051DB38 tmp;
    f32 age_seconds;

    if (moby != 0) {
        moby->b30 = 0x7F;
        moby->s32 = 0x7F;
        moby->b31 = 1;
        pvars = moby->p68;
        moby->v10 = source->v10;
        moby->vF0 = source->vF0;
        moby->vF0.x = 0.0f;
        moby->vF0.y = 0.0f;
        if (player->s2D8 != 0) {
            func_0038CF68(&moby->v10, &player->v40, 1.5f);
            vec_add_ab(&moby->v10, &moby->v10, &player->vA0);
        }
        tmp = moby->v10;
        tmp.z += 1.0f;
        if (func_003D3CB0(&tmp, &moby->v10, 2, 0, 0)) {
            func_0038CF68(&tmp, &D_L39_0025F760[2], 0.005f);
            vec_add_ab(&moby->v10, &D_L39_0025F760[0], &tmp);
        }
        moby->b20 = 0;
        pvars->s76 = 0;
        pvars->s74 = func_L39_005B43C8(100, 250);
        pvars->f90 = 500;
        pvars->f94 = 25;
        pvars->f7C = 0;
        pvars->f98 = 0;
        pvars->f9C = player->f2544;
        moby->b20 = 3;
        func_L39_0051E2B0(moby);
        moby->f98 = moby->p24->f10;
        pvars->f88 = 1.0f;
        age_seconds = (f32)(sent_time - D_001A5DF8[0]) / 1000.0f;
        if (age_seconds < 0.0f) {
            age_seconds = 0.017f;
        }
        pvars->f80 = age_seconds * 50.0f;
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_0051DB38 */

/* localdecomp:start func_L39_0051DD30 */
#include "vu0.h"
typedef int Q_0051DD30 __attribute__((mode(TI)));
typedef union { Q_0051DD30 q; struct { f32 x, y, z, w; } f; s32 w[4]; u8 c[16]; } V_0051DD30;

extern Q_0051DD30 D_L39_0025F770;
extern u8 D_L39_004997E0[];
extern s32 D_L39_0024D490_b;
typedef struct { u8 pad0[0x140]; f32 x; f32 y; } T_0051DD30;
extern T_0051DD30 D_L39_0024DCC0;
extern f32 func_L01_00446E38(f32, void *, void *, s32, void *);
extern void func_L39_00628760(void *);
extern u8 *func_00382348(void *);
extern void func_L39_00637EC8(void *, void *, void *, s32, s32, s32, s32);
extern void func_L39_00628038(void *, s32);
extern f32 func_L39_005B4410(f32, f32);
extern f32 func_L39_005B44C8(void);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L39_005C8CA8(void *, void *, s32, s32, s32, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_L39_005B4468(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L39_005D2930(void *, void *, s32);
extern void func_L39_0051E268(void *);
extern void func_003C2880(void *);

/* the 5-step byte decode of an obfuscated u32, as in matched func_L39_00524E00 */
static __inline__ u32 dec5_0051DD30(u8 *p) {
    union { u8 b[8]; u32 w[2]; } buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)p;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Ends a morphed player's stand-in moby: puts the player back at its position (a1 nonzero also
   revives him with an effect), throws a burst of particles and debris, drops it from the live
   list and removes it. Carried over from rac2-decomp's func_003320F0. */
void func_L39_0051DD30(void *moby_ptr, s32 revive, s32 a2) {
    u8 *moby = moby_ptr;
    u8 *player;
    u8 *q;
    s32 i;
    f32 radius, yaw, pitch, p1, p2;

    player = (u8 *)D_L39_0024CE20[*(s32 *)(*(u8 **)(moby + 0x68) + 0x9C)];
    if (player != 0) {
        *(s32 *)(player + 0x2458) = 0;
        if (player[0x1A14]) {
            V_0051DD30 b;
            V_0051DD30 a;
            {
                a.q = *(Q_0051DD30 *)(moby + 0x10);
                b.q = a.q;
                a.f.z += 2.0f;
                if (func_L01_00446E38(*(f32 *)(player + 0x1F4), &a, &b, 0, moby) < 1.0f) {
                    *(Q_0051DD30 *)(moby + 0x10) = D_L39_0025F770;
                }
                *(Q_0051DD30 *)(player + 0xA0) = *(Q_0051DD30 *)(moby + 0x10);
                *(Q_0051DD30 *)(player + 0xB0) = *(Q_0051DD30 *)(moby + 0xF0);
            }
        }
        if (revive) {
            func_L39_00628760(player);
            q = func_00382348(*(void **)(player + 0x2524));
            if (q) q[0xE] = 1;
            if (player[0x1A14]) {
                player[0x1A0A] = 1;
                func_L39_00637EC8(player, moby + 0x10, moby + 0xF0, 0, 1, 1, 0);
            }
        } else {
            u8 ok;
            u8 *t = *(u8 **)(player + 0x2530);
            if ((ok = t != 0 ? (t[0x27B] != 0 && (dec5_0051DD30(player + 0x19E4) ^ 0x31) == 0) : 0)) {
                *(Q_0051DD30 *)(player + 0xA0) = *(Q_0051DD30 *)(moby + 0x10);
                *(Q_0051DD30 *)(player + 0xB0) = *(Q_0051DD30 *)(moby + 0xF0);
                func_L39_00628038(player, 0);
                (*(s32 (**)(void *, s32, s32, s32, s32))(*(u8 **)(player + 0x14) + 0x34))(player, 0x76, 0, 1, 0);
                if (player[0x1A14] == 0) player[0x1A0A] = 2;
            }
        }
    }
    {
        V_0051DD30 b;
        V_0051DD30 a;
        {
            for (i = 0; i < 0x21 - D_L39_0024D490_b; i++) {
                radius = func_L39_005B4410(0.0f, 0.37f);
                yaw = func_L39_005B44C8();
                pitch = func_L39_005B44C8();
                func_00382760(&a, radius, yaw, pitch);
                a.f.z += func_L39_005B4410(0.35f, 0.6f);
                vec_add_ba(&a, &a, moby + 0x10);
                radius = func_L39_005B4410(0.002f, 0.020000001f);
                yaw = func_L39_005B44C8();
                pitch = func_L39_005B44C8();
                func_00382760(&b, radius, yaw, pitch);
                func_L39_005C8CA8(&a, &b, 0x4F20507F, 0x102F, func_L39_005B43C8(0x19, 0x2F), 150000.0f);
            }
            for (i = 0; i < 0x32 - D_L39_0024D490_b; i++) {
                p1 = func_0038D160(D_L39_0024DCC0.x - *(f32 *)(moby + 0x10), D_L39_0024DCC0.y - *(f32 *)(moby + 0x14));
                func_L39_005B4468(1.0f, 2.0f);
                b.f.x = *(f32 *)(moby + 0x10) + func_L39_005B4468(0.0f, 0.15f);
                b.f.y = *(f32 *)(moby + 0x14) + func_L39_005B4468(0.0f, 0.15f);
                b.f.z = *(f32 *)(moby + 0x18) + func_L39_005B4468(0.0f, 0.15f);
                p2 = func_0038DAB8(p1, func_L39_005B4468(0.0f, -1.5707964f));
                a.f.x = func_0038D098(p2) * 0.16000001f;
                a.f.y = func_0038D0B0(p2) * 0.16000001f;
                a.f.z = 0.18f;
                func_L39_005D2930(&b.q, &a.q, 0xFA);
            }
        }
    }
    func_L39_0051E268(moby);
    func_003C2880(moby);
}
/* localdecomp:end func_L39_0051DD30 */
