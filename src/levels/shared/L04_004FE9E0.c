#include "common.h"

/* localdecomp:start func_L04_004FE9E0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    u8 *moby;          /* 0x18 */
    s32 count;         /* 0x1C */
    vu0_v4 pos;        /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;     /* 0x40 */
} S_4FE9E0_004FE9E0;

typedef struct {
    u8 pad0[0x80];
    vu0_v4 v80;        /* 0x80 */
    u8 pad90[0x20];
    vu0_v4 vB0;        /* 0xB0 */
    u8 padC0[0x1C4];
    f32 f284;          /* 0x284 */
    u8 pad288[0x38];
    vu0_v4 v2C0;             /* 0x2C0 */
    vu0_v4 v2D0;             /* 0x2D0 */
    vu0_v4 v2E0;             /* 0x2E0 */
    vu0_v4 v2F0;             /* 0x2F0 */
    vu0_v4 v300;             /* 0x300 */
    vu0_v4 v310;             /* 0x310 */
    f32 f320[2];             /* 0x320 */
    f32 f328[2];             /* 0x328 */
    f32 f330[2];             /* 0x330 */
    f32 f338;                /* 0x338 */
    f32 height_above_ground; /* 0x33C */
    f32 ground_slope;        /* 0x340 */
    f32 f344;                /* 0x344 */
    f32 f348;                /* 0x348 */
    f32 f34C;                /* 0x34C */
    f32 water_height;        /* 0x350 */
    f32 f354;                /* 0x354 */
    s32 i358;                /* 0x358 */
    u8 *ground_moby;         /* 0x35C */
    s32 ground_frames;       /* 0x360 */
    u8 pad364[6];
    s16 h36A;          /* 0x36A */
    s16 h36C;          /* 0x36C */
    s16 h36E;          /* 0x36E */
    u8 pad370[0xFC];
    u8 b46C;           /* 0x46C */
    u8 pad46D[0x783];
    u8 *pBF0;          /* 0xBF0 */
    u8 padBF4[0x87C];
    s16 h1470;         /* 0x1470 */
    u8 pad1472[0xD];
    u8 b147F;          /* 0x147F */
    u8 pad1480[0x6F0];
    s32 i1B70;         /* 0x1B70 */
    u8 pad1B74[0xA4C];
    void *p25C0;       /* 0x25C0 */
    u8 pad25C4[8];
    s32 i25CC;         /* 0x25CC */
    u8 pad25D0[0x24];
    u8 b25F4;          /* 0x25F4 */
} H_4FE9E0_004FE9E0;

extern H_4FE9E0_004FE9E0 D_001A4BE0;
extern S_4FE9E0_004FE9E0 D_L04_001E9580_004FE9E0;
extern s32 D_001D545C;
extern s32 D_L04_001D673C_004FE9E0;

extern s32 func_L01_004E9308_004FE9E0(void);
extern void func_L01_004EF6F0_004FE9E0(vu0_v4 *out, vu0_v4 *low, s32 mode, f32 height, f32 depth);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FE908_004FE9E0(void);
extern s32 func_003D5630(void);
extern f32 func_003C3EC8(void *, void *);
extern s32 func_003C4B50(void *);
extern u8 *func_00382348(void *);
extern u8 *func_003C4D58(u8 *);
extern f32 func_L01_00451580_004FE9E0(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0012FE98(void *, void *);
extern f32 func_L01_00511848_004FE9E0(void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CE68(void *, void *);
extern s32 func_L01_00500240_004FE9E0(s32, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_004F40A8_004FE9E0(void *, void *);
extern void func_L01_00511038_004FE9E0(void *target, f32 magnitude, f32 angle, s32 add_position, f32 height);

/* Probes the ground under the hero each frame: records the floor material, height above ground,
   normal, slope, water height and ground moby, updates the down direction, and probes both sides
   for foot tilt. */
void func_L04_004FE9E0(void) {
    vu0_v4 line_end;
    vu0_v4 line_start;
    vu0_v4 delta;
    vu0_v4 side_start;
    vu0_v4 side_end;
    vu0_v4 side_tilt;
    vu0_v4 side_normal;
    f32 depth;
    f32 scale;
    s32 state_type;
    s32 i;
    u8 *p;

    D_001A4BE0.h36E++;
    qzero(&D_001A4BE0.v2F0);
    D_001A4BE0.h36C++;
    D_001A4BE0.v2C0.z = 1.0f;
    D_001A4BE0.height_above_ground = 32.0f;
    D_001A4BE0.v2C0.x = 0.0f;
    D_001A4BE0.v2C0.y = 0.0f;
    D_001A4BE0.ground_slope = 0.0f;
    D_001A4BE0.f338 = 0.0f;
    D_001A4BE0.h36A = 0;
    D_001A4BE0.ground_moby = 0;
    if (D_001A4BE0.i358 != 0) {
        D_001A4BE0.i358++;
    }
    depth = D_001A4BE0.f284 * 2.2f;
    if (D_001A4BE0.i25CC == 2) {
        depth = D_001A4BE0.f284 * 2.9f;
    }
    if (func_L01_004E9308_004FE9E0()) {
        depth = 0.0f;
    }
    func_L01_004EF6F0_004FE9E0(&line_start, &line_end, 1, depth, -48.0f);
    if (func_003D3CB0(&line_start, &line_end, 2, D_001A4BE0.p25C0, 0)) {
        D_001A4BE0.b147F = func_L01_003FE908_004FE9E0();
        if (D_L04_001E9580_004FE9E0.moby != 0) {
            D_001A4BE0.b147F = 0;
            if (D_001D545C == 2) {
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x18C6) D_001A4BE0.b147F = 2;
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x18AF) D_001A4BE0.b147F = 2;
            }
            if (D_001D545C == 5) {
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x1607) D_001A4BE0.b147F = 2;
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x1681) D_001A4BE0.b147F = 2;
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x15F7) D_001A4BE0.b147F = 2;
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x16BB) D_001A4BE0.b147F = 3;
            }
            if (D_001D545C == 8) {
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x1A44) D_001A4BE0.b147F = 2;
            }
            if (D_001D545C == 10) {
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x1645) D_001A4BE0.b147F = 3;
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x162E) D_001A4BE0.b147F = 1;
            }
            if (D_001D545C == 21) {
                if (*(s16 *)(D_L04_001E9580_004FE9E0.moby + 0xAA) == 0x1BA9) D_001A4BE0.b147F = 3;
            }
        }
        D_001A4BE0.h1470 = func_003D5630();
        if (D_001A4BE0.h1470 == 0) {
            D_001A4BE0.water_height = func_003C3EC8(&D_L04_001E9580_004FE9E0.pos, &D_001A4BE0.v2D0);
            if (D_001A4BE0.v80.z < D_001A4BE0.water_height && D_001A4BE0.i358 <= 0) {
                D_001A4BE0.i358 = 1;
            }
            if (!func_003D3CB0(&line_start, &line_end, 0x24, D_001A4BE0.p25C0, 0)) goto end;
            D_001A4BE0.b147F = func_L01_003FE908_004FE9E0();
        }
        if (D_001A4BE0.h1470 == 3) {
            D_001A4BE0.f354 = D_L04_001E9580_004FE9E0.pos.z;
            line_start.z = D_L04_001E9580_004FE9E0.pos.z - 0.01f;
            if (!func_003D3CB0(&line_start, &line_end, 4, D_001A4BE0.p25C0, 0)) goto end;
        }
        if (D_001A4BE0.h1470 == 11) {
            D_001A4BE0.f354 = D_L04_001E9580_004FE9E0.pos.z;
        } else {
            if (D_L04_001E9580_004FE9E0.moby != 0) {
                if (func_003C4B50(D_L04_001E9580_004FE9E0.moby)) D_001A4BE0.h36A = 1;
                p = func_00382348(D_L04_001E9580_004FE9E0.moby);
                if (p != 0 && (*(u16 *)(p + 0x1E) & 8)) D_001A4BE0.h36A = 1;
                p = func_003C4D58(D_L04_001E9580_004FE9E0.moby);
                if (p != 0 && (*(s32 *)(p + 0x3C) & 8)) D_001A4BE0.h36A = 1;
            }
            if (D_L04_001E9580_004FE9E0.count > 0) {
                *(vu0_q *)&D_001A4BE0.v2F0 = *(vu0_q *)&D_L04_001E9580_004FE9E0.pos;
                D_001A4BE0.f338 = D_L04_001E9580_004FE9E0.pos.z;
                if (D_L04_001D673C_004FE9E0) {
                    D_001A4BE0.f338 = func_L01_00451580_004FE9E0(&D_L04_001E9580_004FE9E0.pos);
                }
                D_001A4BE0.height_above_ground = func_0038CF00(&D_001A4BE0.v80, &D_001A4BE0.v2F0);
                D_001A4BE0.ground_moby = D_L04_001E9580_004FE9E0.moby;
                func_0012FE98(&D_001A4BE0.v2C0, &D_L04_001E9580_004FE9E0.normal);
                D_001A4BE0.ground_slope = func_L01_00511848_004FE9E0(&D_L04_001E9580_004FE9E0.normal);
                D_001A4BE0.f34C = func_0038D160(D_L04_001E9580_004FE9E0.normal.x, D_L04_001E9580_004FE9E0.normal.y);
                vec_sub_ba(&delta, &D_001A4BE0.v2F0, &D_001A4BE0.v80);
                if (0.0f < func_0038CE68(&delta, &D_001A4BE0.v2C0)) {
                    D_001A4BE0.height_above_ground = -D_001A4BE0.height_above_ground;
                }
                if (D_001A4BE0.height_above_ground < 0.02f) {
                    D_001A4BE0.h36C = 0;
                    if (D_001A4BE0.ground_slope <= 0.87266463f || D_001A4BE0.b25F4 != 0) {
                        D_001A4BE0.h36E = 0;
                        D_001A4BE0.pBF0 = D_L04_001E9580_004FE9E0.moby;
                    }
                }
            }
        }
    }
end:
    if (D_001A4BE0.v80.z > D_001A4BE0.water_height) {
        D_001A4BE0.i358 = 0;
    }
    if (D_001A4BE0.h36E != 0) {
        D_001A4BE0.ground_frames = 0;
    } else {
        D_001A4BE0.ground_frames++;
        D_001A4BE0.v300 = D_001A4BE0.v2F0;
        if (func_L01_00500240_004FE9E0(0x38, 0x64) == 0) {
            D_001A4BE0.i1B70 = 0;
        }
    }
    qzero(&D_001A4BE0.v2E0);
    switch (D_001A4BE0.b25F4) {
    case 0:
        D_001A4BE0.v2E0.z = -1.0f;
        break;
    case 1:
        if (D_001A4BE0.v310.w != 0.0f) {
            func_003C4138(&D_001A4BE0.v310.w, 0.0f, 1.0f);
            *(vu0_q *)&D_001A4BE0.v2E0 = *(vu0_q *)&D_001A4BE0.v310;
            func_0038CE20(&D_001A4BE0.v2C0, &D_001A4BE0.v2E0, -1.0f);
        } else {
            *(vu0_q *)&D_001A4BE0.v2E0 = *(vu0_q *)&D_001A4BE0.v2C0;
            func_0038CE20(&D_001A4BE0.v2E0, &D_001A4BE0.v2E0, -1.0f);
        }
        break;
    case 2:
        scale = -1.0f;
        if (0.0f < D_001A4BE0.vB0.w) {
            scale = 1.0f;
        }
        vec_sub_ab(&D_001A4BE0.v2E0, &D_001A4BE0.vB0, &D_001A4BE0.v80);
        func_0038CF68(&D_001A4BE0.v2E0, &D_001A4BE0.v2E0, scale);
        break;
    }
    D_001A4BE0.f344 = 0.0f;
    D_001A4BE0.f348 = 0.0f;
    D_001A4BE0.f330[0] = 0.0f;
    D_001A4BE0.f330[1] = 0.0f;
    D_001A4BE0.f328[0] = 0.0f;
    D_001A4BE0.f328[1] = 0.0f;
    D_001A4BE0.f320[0] = 0.0f;
    D_001A4BE0.f320[1] = 0.0f;
    if (D_001A4BE0.height_above_ground < 0.25f) {
        state_type = D_001A4BE0.i25CC;
        if (state_type == 0 || state_type == 12 || state_type == 9 || state_type == 7 || (state_type == 4 && D_001A4BE0.b46C != 0) || state_type == 1) {
            func_L01_004F40A8_004FE9E0(&D_001A4BE0.v2C0, &delta);
            if (-0.7853982f < delta.y && delta.y < 0.7853982f) {
                D_001A4BE0.f344 = delta.y;
            }
            if (-0.7853982f < delta.x && delta.x < 0.7853982f) {
                D_001A4BE0.f348 = delta.x;
            }
            for (i = 0; i < 2; i++) {
                depth = 1.5707964f;
                if (i == 1) {
                    depth = -depth;
                }
                func_L01_00511038_004FE9E0(&side_start, 0.2f, depth, 1, 0.45f);
                func_L01_00511038_004FE9E0(&side_end, 0.2f, depth, 1, -0.45f);
                if (func_003D3CB0(&side_start, &side_end, 0x22, D_001A4BE0.p25C0, 0)) {
                    if (D_L04_001D673C_004FE9E0) {
                        D_001A4BE0.f320[i] = func_L01_00451580_004FE9E0(&D_L04_001E9580_004FE9E0.pos) - func_L01_00451580_004FE9E0(&D_001A4BE0.v2F0);
                    } else {
                        D_001A4BE0.f320[i] = D_L04_001E9580_004FE9E0.pos.z - D_001A4BE0.f338;
                    }
                    if (0.4f < fabs_asm(D_001A4BE0.f320[i])) {
                        D_001A4BE0.f320[i] = 0.0f;
                    }
                    func_0012FE98(&side_normal, &D_L04_001E9580_004FE9E0.normal);
                    func_L01_004F40A8_004FE9E0(&side_normal, &side_tilt);
                    if (-0.7853982f < side_tilt.y && side_tilt.y < 0.7853982f) {
                        D_001A4BE0.f328[i] = side_tilt.y;
                    }
                    if (-0.7853982f < side_tilt.x && side_tilt.x < 0.7853982f) {
                        D_001A4BE0.f330[i] = side_tilt.x;
                    }
                } else {
                    D_001A4BE0.f320[i] = 0.0f;
                    D_001A4BE0.f328[i] = D_001A4BE0.f344;
                    D_001A4BE0.f330[i] = D_001A4BE0.f348;
                }
            }
        }
    }
}
/* localdecomp:end func_L04_004FE9E0 */
