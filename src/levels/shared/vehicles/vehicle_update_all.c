#include "common.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
typedef struct { s32 id; u8 p4[0x2CC]; s32 w2D0; u8 p2D4[0x340 - 0x2D4]; } E_665D48;
extern s32 D_L39_002461F8;
extern E_665D48 D_L39_00337700[];

/* declared by functions of L39_0066ADA0.c, which this file was cut from */
extern s32 D_L39_002461F8;
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_0066AFA0 */
#include "vu0.h"
typedef struct Vt_0066AFA0 { u8 pad0[0x34]; void (*f34)(void *, s32, s32, s32, s32); } Vt_0066AFA0;
typedef struct Sub_0066AFA0 { u8 pad0[0x10]; s32 w10; } Sub_0066AFA0;
typedef struct Ply_0066AFA0 {
    u8 pad0[0x14];
    Vt_0066AFA0 *vt;
    u8 pad18[0x320 - 0x18];
    s16 h320;
    u8 pad322[0x19E4 - 0x322];
    u8 b19E4;
    u8 pad19E5[0x1A0A - 0x19E5];
    u8 b1A0A;
    u8 pad1A0B[0x2548 - 0x1A0B];
    s32 w2548;
} Ply_0066AFA0;
typedef struct Obj_0066AFA0 {
    u8 pad0[0x10];
    vu0_q v10;
    u8 pad20[4];
    Sub_0066AFA0 *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x78 - 0x36];
    s32 w78;
    u8 pad7C[0x96 - 0x7C];
    u16 h96;
    s32 w98;
    u8 pad9C[0xA8 - 0x9C];
    u8 bA8;
    u8 padA9;
    s16 hAA;
    u8 padAC[0xBC - 0xAC];
    u8 bBC;
    u8 padBD[0xF0 - 0xBD];
    vu0_q qF0;
} Obj_0066AFA0;
typedef struct Slf_0066AFA0 {
    u8 pad0[0x20];
    u8 v20[0x1F0 - 0x20];
    vu0_q q1F0;
    vu0_q q200;
    u8 pad210[0x290 - 0x210];
    vu0_q q290;
    vu0_q q2A0;
    u8 pad2B0[0x2D0 - 0x2B0];
    Obj_0066AFA0 *moby;
    u8 pad2D4[4];
    Ply_0066AFA0 *driver;
    Ply_0066AFA0 *gunner;
    u8 pad2E0[0x2EC - 0x2E0];
    s32 w2EC;
    s32 respawn_timer;
    s32 respawn_frames;
    s32 flags;
    s16 type;
    u8 pad2FE[0x308 - 0x2FE];
    f32 health;
    u8 pad30C[0x314 - 0x30C];
    f32 f314;
    u8 pad318[0x31C - 0x318];
    s32 w31C;
    s32 w320;
    s32 w324;
    u8 pad328[0x32C - 0x328];
    s32 w32C;
    s32 w330;
    u8 pad334[0x340 - 0x334];
} Slf_0066AFA0;
typedef struct G_0066AFA0 { u8 pad0[0x128]; s32 w128; u8 pad12C[0x168 - 0x12C]; u8 b168; u8 pad169[3]; s32 w16C; } G_0066AFA0;
typedef void (*Fn_0066AFA0)(void *);
typedef struct Tbl_0066AFA0 { Fn_0066AFA0 f0; s32 w4, w8, wC; Fn_0066AFA0 f10; s32 w14, w18; } Tbl_0066AFA0;
typedef union Buf_0066AFA0 { u8 b[8]; u32 w[2]; } Buf_0066AFA0;

extern G_0066AFA0 D_001A5CD0;
extern Tbl_0066AFA0 D_L39_0033AB08[];
extern Obj_0066AFA0 *D_L39_002637C0 __attribute__((section(".data")));
extern s32 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
extern s32 func_0038CAD0(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_0043B9E8(void *, s32, s32, s32);
extern s32 func_003D4D00(void *, s32, s32, s32, f32);
extern void func_L39_0066ACA8(void *, s32);
extern void func_L39_00667208(void *, u32, s32, s32);
extern void func_L39_0061ECE0(void *, void *, s32);
extern void func_L39_00668D60(void *);
extern void func_L39_0066A690(void *, s32);
extern void func_L39_006692A0(void *, u8 *);
extern void func_L39_00667700(void *, void *, s32);
extern void func_L39_006673E8(void *, void *, s32);
extern void func_L39_00628038(void *, s32);
extern void func_L39_0066A028(void *, u8);

/* reads an encrypted u32 (the same sequence as func_L39_0066ADA0's) */
static __inline__ u32 decrypt_0066AFA0(u8 *q) {
    Buf_0066AFA0 buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 j;
    u8 *out;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    out = buf.b;
    for (j = 0; j < 40; j += 5) {
        *out++ = D_L39_004997E0[m + ((k + j) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.w[1];
}

/* Per-frame update of all vehicles: keeps riders in the vehicle state, tints by team, sends
   unused vehicles that strayed from home back after 6000 frames, respawns wrecked ones, runs
   damage, movement and seat handling, then updates each local gunner. */
void func_L39_0066AFA0(void) {
    s32 i;
    s32 k;
    u8 seat_done;
    s32 now;
    Slf_0066AFA0 *vehicle;
    Ply_0066AFA0 *hero;
    Obj_0066AFA0 *moby;
    u8 b;
    s32 v;

    seat_done = 0;
    now = D_001A5CD0.w128;
    for (i = 0; i < D_L39_002461F8; i++) {
        vehicle = (Slf_0066AFA0 *)&D_L39_00337700[i];
        if (vehicle != 0 && vehicle->moby != 0) {
            if (++vehicle->w330 > 100) {
                vehicle->w330 = 100;
            }
            if (vehicle->w330 > 60 && vehicle->health <= 0.0f && vehicle->w324 != 0) {
                b = vehicle->moby->bBC;
                if (b != 9) {
                    if (b != 10) {
                        if (b != 11) {
                            if (b != 7) {
                                if (b != 8) {
                                    if (vehicle->driver != 0) {
                                        vehicle->driver->h320 = 2;
                                    }
                                    if (vehicle->gunner != 0) {
                                        vehicle->driver->h320 = 2;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (D_001A5CD0.b168 != 0) {
                func_0038CAD0(&vehicle->w31C);
                func_0038CAD0(&vehicle->w320);
            }
            vehicle->w32C = -1;
            if (vehicle->driver != 0) {
                u32 dec = decrypt_0066AFA0(&vehicle->driver->b19E4);
                if ((dec ^ 0x31) != 0 && vehicle->moby->hAA != 0x10C2) {
                    vehicle->driver->vt->f34(vehicle->driver, 0x31, 1, 0, 1);
                    if (!(vehicle->flags & 0x4000000)) {
                        vehicle->driver->b1A0A = 1;
                    }
                }
            }
            if (vehicle->gunner != 0) {
                u32 dec = decrypt_0066AFA0(&vehicle->gunner->b19E4);
                if ((dec ^ 0x31) != 0) {
                    vehicle->gunner->vt->f34(vehicle->gunner, 0x31, 1, 0, 1);
                    if (!(vehicle->flags & 0x4000000)) {
                        vehicle->gunner->b1A0A = 1;
                    }
                }
            }
            if (vehicle->driver != 0) {
                v = vehicle->driver->w2548;
                func_L39_0066ACA8(vehicle, v);
                vehicle->w32C = v;
                vehicle->w2EC = 0;
            } else if (vehicle->gunner != 0) {
                v = vehicle->gunner->w2548;
                func_L39_0066ACA8(vehicle, v);
                vehicle->w32C = v;
                vehicle->w2EC = 0;
            } else {
                s32 f = vehicle->flags;
                if (f & 0x400) {
                    if (f & 0x100) {
                        func_L39_0066ACA8(vehicle, 0);
                        vehicle->w32C = 0;
                    } else if (f & 0x200) {
                        func_L39_0066ACA8(vehicle, 1);
                        vehicle->w32C = 1;
                    }
                } else if (vehicle->type == 0) {
                    vehicle->moby->w78 = 0x787878;
                } else {
                    func_L01_0043B9E8(vehicle->moby, 0x80, 0x80, 0x80);
                }
                if (vehicle->moby->bBC == 0) {
                    vu0_v4 d;
                    vec_sub_ba(&d, &vehicle->q290, &vehicle->moby->v10);
                    if (func_0038CE68(&d, &d) > 10.0f) {
                        if (++vehicle->w2EC > 6000) {
                            vehicle->health = 0.0f;
                            func_L39_00667208(vehicle, 0xFFFFFFFF, 6, D_001A5CD0.w16C);
                        }
                    }
                }
            }
            moby = vehicle->moby;
            if (moby->bBC == 7) {
                moby->w98 = 0;
                vehicle->moby->h34 |= 0x41;
                func_0038CAD0(&vehicle->respawn_timer);
                if (vehicle->respawn_timer <= 0) {
                    s32 r = func_003D4D00(&vehicle->q290, 1, 0, 0, vehicle->f314 * 1.75f);
                    if (r == 0 || (r == 1 && D_L39_002637C0->hAA == 0x1981)) {
                        Fn_0066AFA0 reset_callback;
                        vehicle->moby->v10 = vehicle->q290;
                        vehicle->moby->qF0 = vehicle->q2A0;
                        vehicle->q1F0 = vehicle->q290;
                        vehicle->q200 = vehicle->q2A0;
                        reset_callback = D_L39_0033AB08[vehicle->type].f0;
                        if (reset_callback != 0) {
                            reset_callback(vehicle->moby);
                        }
                        func_L39_0061ECE0(vehicle->v20, &vehicle->moby->v10, D_001A5CD0.w128);
                        vehicle->w324 = 0;
                        vehicle->moby->bA8 = 0xFF;
                        vehicle->flags |= 8;
                        if (vehicle->flags & 0x300) {
                            vehicle->flags |= 0x400;
                        }
                        vehicle->moby->w98 = vehicle->moby->p24->w10;
                        vehicle->moby->h34 &= 0xFFBE;
                        vehicle->moby->bBC = 0;
                    }
                }
            } else if (moby->bBC == 8) {
                moby->w98 = 0;
                vehicle->moby->h34 |= 0x41;
            } else if (moby->bBC != 10) {
                func_L39_00668D60(vehicle);
                func_L39_0066A690(vehicle, now);
                func_L39_006692A0(vehicle, &seat_done);
                if (D_L39_0033AB08[vehicle->type].f10 != 0) {
                    (D_L39_0033AB08 + vehicle->type)->f10(vehicle->moby);
                }
            } else if (moby->h96 > 0x96) {
                moby->bBC = 7;
                vehicle->respawn_timer = vehicle->respawn_frames;
                vehicle->moby->h96 = 0;
                if (vehicle->driver != 0) {
                    hero = vehicle->driver;
                    if (!(vehicle->flags & 0x4000000)) {
                        hero->vt->f34(vehicle->driver, 0x76, 0, 0, 0);
                        hero->b1A0A = 1;
                    }
                    func_L39_00667700(vehicle, hero, 0);
                    if (!(vehicle->flags & 0x4000000)) {
                        func_L39_00628038(hero, 0);
                        hero->b1A0A = 1;
                    }
                }
                if (vehicle->gunner != 0) {
                    hero = vehicle->gunner;
                    if (!(vehicle->flags & 0x4000000)) {
                        hero->vt->f34(vehicle->gunner, 0x76, 0, 0, 0);
                        hero->b1A0A = 1;
                    }
                    func_L39_006673E8(vehicle, hero, 0);
                    if (!(vehicle->flags & 0x4000000)) {
                        func_L39_00628038(hero, 0);
                        hero->b1A0A = 1;
                    }
                }
            }
            vehicle->moby->h96++;
        }
    }
    for (k = 0; k < 8; k++) {
        hero = (Ply_0066AFA0 *)D_L39_0024CE20[k];
        if (hero != 0) {
            func_L39_0066A028(hero, seat_done);
        }
    }
}
/* localdecomp:end func_L39_0066AFA0 */
