#include "common.h"

/* localdecomp:start func_L39_00546278 */
typedef struct Ent_00546278 {
    u8 pad0[0x20];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
    f32 f30;
    u8 pad34[4];
    s32 w38;
    u8 pad3C[4];
    f32 f40;
    u8 pad44[4];
    s32 w48;
    u8 pad4C[0x460 - 0x4C];
} Ent_00546278;

typedef struct Aux_00546278 {
    u8 pad0[0x1A14];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 pad24CA[0x2534 - 0x24CA];
    void *p2534;
} Aux_00546278;

typedef struct Sub_00546278 {
    u8 pad0[0x2D8];
    Aux_00546278 *p2D8;
    Aux_00546278 *p2DC;
} Sub_00546278;

typedef struct Obj_00546278 {
    u8 pad0[0x384];
    Sub_00546278 *p384;
} Obj_00546278;

typedef struct Self_00546278 {
    u8 pad0[0x68];
    Obj_00546278 *p68;
} Self_00546278;

extern Ent_00546278 D_L39_0024DE80[];
extern s32 func_L01_003F1F20(s32, void *);
extern s32 func_L39_005F33E0(s32, s32, void *);

/* Rumbles the pads and shakes the cameras of a vehicle's local occupants and plays the vehicle's
   sound 6. */
void func_L39_00546278(Self_00546278 *moby) {
    Obj_00546278 *pvars = moby->p68;
    Aux_00546278 *player = pvars->p384->p2D8;
    s32 camera_index;

    if (player != 0) {
        if (player->b1A14 != 0) {
            func_L01_003F1F20(0x12, player->p2534);
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->f20 = 0.5f;
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->w28 = 0x19;
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->w2C = 0;
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->f30 = 0.2f;
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->w38 = 0x19;
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->w2C = 0;
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->f40 = 0.02f;
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->w48 = 0x19;
            ((Ent_00546278 *)(player->b24C9 * 0x460 + (s32)D_L39_0024DE80))->w2C = 0;
        }
    }
    player = pvars->p384->p2DC;
    camera_index = -1;
    if (player != 0) {
        if (player->b1A14 != 0) {
            func_L01_003F1F20(0x12, player->p2534);
            camera_index = player->b24C9;
        }
    }
    if (camera_index >= 0) {
        ((Ent_00546278 *)(camera_index * 0x460 + (s32)D_L39_0024DE80))->w28 = 0x19;
        ((Ent_00546278 *)(camera_index * 0x460 + (s32)D_L39_0024DE80))->w38 = 0x19;
        ((Ent_00546278 *)(camera_index * 0x460 + (s32)D_L39_0024DE80))->f20 = 0.5f;
        ((Ent_00546278 *)(camera_index * 0x460 + (s32)D_L39_0024DE80))->f30 = 0.2f;
        ((Ent_00546278 *)(camera_index * 0x460 + (s32)D_L39_0024DE80))->f40 = 0.02f;
        ((Ent_00546278 *)(camera_index * 0x460 + (s32)D_L39_0024DE80))->w48 = 0x19;
        ((Ent_00546278 *)(camera_index * 0x460 + (s32)D_L39_0024DE80))->w2C = 0;
    }
    func_L39_005F33E0(6, 0, moby);
}
/* localdecomp:end func_L39_00546278 */

/* localdecomp:start func_L39_00546428 */
#include "vu0.h"

typedef struct S2_00546428 { u8 pad0[0x114]; f32 f114; u8 pad1[0x320 - 0x118]; s16 s320; } S2_00546428;
typedef struct S1_00546428 { u8 pad0[0x2D8]; S2_00546428 *p2D8; } S1_00546428;
typedef struct {
    u8 pad0[0x290];
    f32 v290[4];
    u8 pad1[0x2B0 - 0x2A0];
    f32 f2B0;
    u8 pad2[0x384 - 0x2B4];
    S1_00546428 *p384;
    u8 pad3[0x430 - 0x388];
    s8 h0, h1, h2, h3;
    s32 state;
    f32 f438;
} St_00546428;
typedef struct { u8 pad0[0x68]; St_00546428 *st; u8 pad1[0xBC - 0x6C]; u8 type; } Self_00546428;

extern u8 D_001FE020[];
extern s32 func_L39_00546250(void *);
extern s32 func_L39_005F3088(s32);
extern s32 func_L39_005F3760(s32, s32);
extern s32 func_L39_005F3788(s32, s32);
extern s32 func_L01_00448070(s32, s32, f32);
extern f32 func_0038CEA8(void *);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D0B0(f32);

/* Sound update of a vehicle: keeps a distant loop while someone else flies it, and for the local
   driver an engine loop whose pitch follows the speed, plus loops for rolling and thrust; in
   states 7, 8 and 10 (probably destroyed) it stops them all and plays sound 0. */
void func_L39_00546428(void *vehicle_moby) {
    Self_00546428 *moby = (Self_00546428 *)vehicle_moby;
    St_00546428 *pvars = moby->st;
    u8 *e;

    switch (pvars->state) {
    case 2:
        if (moby->type != 0xA && moby->type != 7 && moby->type != 8) pvars->state = 1;
        break;
    case 1:
        if (func_L39_00546250(vehicle_moby) == 1) {
            if (pvars->h1 != -1) {
                u8 *e = D_001FE020 + (pvars->h1 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h1);
            }
            pvars->h1 = -1;
            pvars->state = 0;
        } else if (moby->type == 0xA) {
            if (pvars->h1 != -1) {
                u8 *e = D_001FE020 + (pvars->h1 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h1);
            }
            pvars->h1 = -1;
            if (pvars->h2 != -1) {
                u8 *e = D_001FE020 + (pvars->h2 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                u8 *e = D_001FE020 + (pvars->h0 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                u8 *e = D_001FE020 + (pvars->h3 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h3);
            }
            pvars->h3 = -1;
            func_L39_005F33E0(0, 0, vehicle_moby);
            pvars->state = 2;
        } else {
            if (pvars->h1 == -1 || (e = D_001FE020 + (pvars->h1 << 7), *(void **)(e + 0xDC) != vehicle_moby) || e[0xD0] == 0) {
                pvars->h1 = func_L39_005F33E0(3, 4, vehicle_moby);
            }
            if (pvars->h1 != -1) {
                u8 *g = D_001FE020 + (pvars->h1 << 7);
                if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) func_L39_005F3760(pvars->h1, 0x300);
            }
        }
        break;
    case 0:
        if (func_L39_00546250(vehicle_moby) == 0) {
            if (pvars->h2 != -1) {
                u8 *e = D_001FE020 + (pvars->h2 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                u8 *e = D_001FE020 + (pvars->h0 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                u8 *e = D_001FE020 + (pvars->h3 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h3);
            }
            pvars->h3 = -1;
            pvars->state = 1;
        } else if (moby->type == 0xA) {
            if (pvars->h2 != -1) {
                u8 *e = D_001FE020 + (pvars->h2 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h2);
            }
            pvars->h2 = -1;
            if (pvars->h0 != -1) {
                u8 *e = D_001FE020 + (pvars->h0 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h0);
            }
            pvars->h0 = -1;
            if (pvars->h3 != -1) {
                u8 *e = D_001FE020 + (pvars->h3 << 7);
                if (*(void **)(e + 0xDC) == vehicle_moby && e[0xD0] != 0) func_L39_005F3088(pvars->h3);
            }
            pvars->h3 = -1;
            func_L39_005F33E0(0, 0, vehicle_moby);
            pvars->state = 2;
        } else {
            if (pvars->h0 == -1 || (e = D_001FE020 + (pvars->h0 << 7), *(void **)(e + 0xDC) != vehicle_moby) || e[0xD0] == 0) {
                pvars->h0 = func_L39_005F33E0(2, 4, vehicle_moby);
            }
            if (pvars->h3 != -1) {
                u8 *g = D_001FE020 + (pvars->h3 << 7);
                if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) {
                    f32 speed = func_0038CEA8(pvars->v290);
                    f32 wobble;
                    s32 base_pitch;
                    pvars->f438 = func_0038DAB8(pvars->f438, 0.07853982f);
                    wobble = func_0038D0B0(pvars->f438);
                    base_pitch = func_L01_00448070(-381, 1143, speed);
                    func_L39_005F3788(pvars->h0, base_pitch + (s32)(wobble * 40.0f));
                    func_L39_005F3760(pvars->h0, 0x300);
                }
            }
            {
                f32 roll = fabs_asm(pvars->f2B0);
                if (roll > 0.00001f) {
                    s32 vol;
                    if (pvars->h3 == -1 || (e = D_001FE020 + (pvars->h3 << 7), *(void **)(e + 0xDC) != vehicle_moby) || e[0xD0] == 0) {
                        pvars->h3 = func_L39_005F33E0(5, 4, vehicle_moby);
                    }
                    roll = roll * 3.3333333f;
                    vol = func_L01_00448070(0x28A, 0x348, roll);
                    if (pvars->h3 != -1) {
                        u8 *g = D_001FE020 + (pvars->h3 << 7);
                        if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) {
                            s32 pitch;
                            func_L39_005F3760(pvars->h3, vol);
                            pitch = func_L01_00448070(0, 0x2FA, roll);
                            func_L39_005F3788(pvars->h3, pitch);
                        }
                    }
                } else {
                    if (pvars->h3 != -1) {
                        u8 *g = D_001FE020 + (pvars->h3 << 7);
                        if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) func_L39_005F3088(pvars->h3);
                    }
                    pvars->h3 = -1;
                }
            }
            {
                f32 thrust = 0.0f;
                S2_00546428 *q = pvars->p384->p2D8;
                s32 valid = q != 0;
                if (valid) thrust = q->f114;
                if (q != 0 && q->s320 > 0) thrust = 0.0f;
                if (thrust > 0.0001f) {
                    if (pvars->h2 == -1 || (e = D_001FE020 + (pvars->h2 << 7), *(void **)(e + 0xDC) != vehicle_moby) || e[0xD0] == 0) {
                        pvars->h2 = func_L39_005F33E0(4, 4, vehicle_moby);
                    }
                    if (pvars->h2 != -1) {
                        u8 *g = D_001FE020 + (pvars->h2 << 7);
                        if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) {
                            s32 v1 = func_L01_00448070(0, 0x200, thrust);
                            s32 v2 = func_L01_00448070(-0xFE, 0xFE, thrust);
                            func_L39_005F3760(pvars->h2, v1);
                            func_L39_005F3788(pvars->h2, v2);
                        }
                    }
                } else {
                    if (pvars->h2 != -1) {
                        u8 *g = D_001FE020 + (pvars->h2 << 7);
                        if (*(void **)(g + 0xDC) == vehicle_moby && g[0xD0] != 0) func_L39_005F3088(pvars->h2);
                    }
                    pvars->h2 = -1;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L39_00546428 */

/* localdecomp:start func_L39_00546B38 */
typedef struct Pl_00546B38 {
    u8 pad0[0x2D0];
    s32 f2D0;
    u8 pad1[0x19E6 - 0x2D4];
    u8 f19E6;
    u8 pad2[0x1A14 - 0x19E7];
    u8 f1A14;
} Pl_00546B38;
typedef struct Obj_00546B38 {
    u8 pad0[0x2D8];
    Pl_00546B38 *f2D8;
    Pl_00546B38 *f2DC;
    u8 pad1[0x328 - 0x2E0];
    s32 f328;
} Obj_00546B38;
typedef struct Pv_00546B38 {
    void *f0;
    u8 pad0[0x62 - 0x4];
    u8 f62;
    u8 pad1[0x308 - 0x63];
    s32 f308[18];
    u8 pad2[0x382 - 0x350];
    u8 f382;
    u8 pad3;
    Obj_00546B38 *f384;
    u8 pad4[0x3AC - 0x388];
    s32 f3AC;
    u8 pad5[0x3D0 - 0x3B0];
    s32 f3D0;
    u8 pad6[0x430 - 0x3D4];
    s8 f430;
    s8 f431;
    s8 f432;
    s8 f433;
    s32 f434;
    s32 f438;
} Pv_00546B38;
typedef struct Cls_00546B38 {
    u8 pad0[0x46];
    u8 f46;
} Cls_00546B38;
typedef struct Self_00546B38 {
    u8 pad0[0x10];
    u8 pos[8];
    f32 f18;
    u8 pad1[0x23 - 0x1C];
    u8 f23;
    Cls_00546B38 *pclass;
    u8 pad2[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad3[0x68 - 0x36];
    Pv_00546B38 *pv;
    u8 pad4[0x6F - 0x6C];
    u8 f6F;
    u8 pad5[0x90 - 0x70];
    Obj_00546B38 *f90;
    u8 pad6[0x95 - 0x94];
    u8 state;
    u8 pad7[0x98 - 0x96];
    s32 f98;
    u8 pad8[0xBC - 0x9C];
    u8 fBC;
    u8 pad9;
    u8 fBE;
} Self_00546B38;

extern u8 *D_L39_0024BF5C;
extern Self_00546B38 *D_L39_0024AEC0[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AEC0, 4");
extern Self_00546B38 *D_L39_0024AEC0_00546B38[] __attribute__((section(".sdata")));
extern s32 D_L39_0024BB90;
extern u8 D_L39_004997E0[];
__asm__(".extern D_001D5F30_sda, 4");
extern s8 *D_001D5F30_sda;

extern void func_003C2880(void *);
extern void func_L39_00668CD8(void *, void *, f32);
extern void func_L39_00668C90(s32, void *, void *, void *, void *, void *, void *, void *);
extern Obj_00546B38 *func_L39_00666FB8(s32, void *, u32, s32, s32, f32);
extern void func_L39_0061C1E0(void *, s32);
extern void func_L39_00543818(void *);
extern void func_L01_003EB5E0(s32, s32);
extern void func_L39_00546428(void *);
extern f32 func_L01_0040E548(void *, void *);
extern void func_L01_004472C0(void *);
extern Pl_00546B38 *func_L39_0061BF38(s32);
extern void func_L39_00543238();
extern void func_L39_00543278();
extern void func_L39_00543410();
extern void func_L01_00423020_00546B38();
extern void func_L39_005437C8();
extern void func_L39_00545B20();
extern void func_L39_00546278();

/* Main update of a vehicle moby: on the first frame creates its vehicle record, registers the
   class callbacks and initializes the pvars; afterwards releases the gunner camera when the seat
   empties, updates the sounds and tracks its occupants. */
void func_L39_00546B38(Self_00546B38 *moby)
{
    Pv_00546B38 *pvars = moby->pv;
    Obj_00546B38 *vehicle;
    s32 v;

    if (pvars->f62 == 1) {
        func_003C2880(moby);
        return;
    }
    vehicle = pvars->f384;
    switch (moby->state) {
    case 0: {
        u8 *mobys = D_L39_0024BF5C;
        s32 i;
        for (i = 0; i < 18; i++) {
            v = pvars->f308[i];
            if (v != -1) {
                Self_00546B38 *m = (Self_00546B38 *)(mobys + (v << 8));
                m->f98 = 0;
                m->flags |= 0x41;
            }
        }
        moby->f32 = 0x1FF;
        moby->f30 = 0xFF;
        if (D_L39_0024AEC0[0] == 0)
            D_L39_0024AEC0[0] = moby;
        else if (D_L39_0024AEC0_00546B38[1] == 0)
            D_L39_0024AEC0_00546B38[1] = moby;
        func_L39_00668CD8(moby, moby->pos, 2.5f);
        moby->f18 += 1.0f;
        pvars->f0 = (u8 *)pvars + 0x30;
        moby->flags |= 0x5820;
        moby->pclass->f46 = 5;
        func_L39_00668C90(1, func_L39_00543238, func_L39_00543278, func_L39_00543410, func_L01_00423020_00546B38, func_L39_005437C8, func_L39_00545B20, func_L39_00546278);
        moby->f90 = pvars->f384 = func_L39_00666FB8(1, moby, 0xFFFFFFFF, 3000, 0x8000000, 2.5f);
        moby->fBE &= 0xE7;
        func_L39_0061C1E0(moby, -1);
        func_L39_00543818(moby);
        if (pvars->f3D0 != 0) {
            if (D_001D5F30_sda[0x189] == 0)
                pvars->f3D0 = 0;
        }
        if (pvars->f3D0 == 0)
            moby->fBC = 8;
        pvars->f431 = pvars->f430 = pvars->f432 = -1;
        pvars->f433 = -1;
        pvars->f434 = 2;
        pvars->f438 = 0;
        pvars->f382 = 0;
        break;
    }
    case 2:
        if (vehicle->f2DC == 0 && pvars->f3AC >= 0) {
            D_L39_0024BB90 = 0;
            func_L01_003EB5E0(pvars->f3AC, 0);
            moby->f23 = 0x80;
            moby->flags &= 0xF7FF;
            pvars->f3AC = -1;
        }
        break;
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
    func_L39_00546428(moby);
    if (moby->fBC != 10 && moby->f31 != 0) {
        if (func_L01_0040E548(D_L39_0024DE80, moby->pos) < 484.0f) {
            func_L01_004472C0(moby);
            moby->f6F = 20;
        }
    }
    if (vehicle != 0) {
        if (vehicle->f328 != 0) {
            pvars->f382 = vehicle->f328;
            vehicle->f328 = 0;
        }
        if (vehicle->f2D8 != 0) {
            if (vehicle->f2D8->f1A14 != 0)
                D_L39_0024BB90 = 2;
        }
        if (vehicle->f2DC != 0) {
            if (vehicle->f2DC->f1A14 != 0)
                D_L39_0024BB90 = 2;
        }
    }
    if (pvars->f382 != 0) {
        Pl_00546B38 *pl = func_L39_0061BF38(pvars->f382 - 1);
        if (pl != 0 && pl->f2D0 != 0) {
            u32 w[2];
            u32 c;
            u8 *pp = &pl->f19E6;
            if (pl->f19E6 == 0) {
                c = 0;
            } else {
                s32 n = pl->f19E6;
                s32 k = ((u32)pp - n) & 7;
                s32 i;
                u8 *b = (u8 *)w;
                s32 m = n + 1;
                for (i = 0; i < 40; i += 5) {
                    *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                w[0] ^= (u32)pp;
                w[1] ^= w[0];
                c = w[1];
            }
            if ((c ^ 0x14) != 0) {
                pvars->f382 = 0;
                D_L39_0024BB90 = 0;
                return;
            }
        }
        D_L39_0024BB90 = 2;
    }
}
/* localdecomp:end func_L39_00546B38 */
