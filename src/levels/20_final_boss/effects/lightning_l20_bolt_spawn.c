#include "common.h"

/* declared by functions of L20_003368E0.c, which this file was cut from */
extern void func_L20_00336AA0(void *);

/* localdecomp:start func_L20_00336AA0 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00336AA0;

typedef struct {
    s32 cuboid;                   /* 0x000 */
    u8 pad004[0xE];
    s16 frames_left;                      /* 0x012 */
    u8 pad014[4];
    u8 fork_start[8];                 /* 0x018 */
    V_00336AA0 points[32];            /* 0x020 */
    V_00336AA0 velocities[32];        /* 0x220 */
    V_00336AA0 fork_points[4][4];     /* 0x420 */
    V_00336AA0 fork_velocities[4][4]; /* 0x520 */
    s32 lifetime;                     /* 0x620 */
    u8 pad624[0x2C];
    f32 rot[3];                 /* 0x650 */
} S_00336AA0;

typedef struct {
    u8 pad00[0x10];
    V_00336AA0 pos;             /* 0x10 */
    u8 pad20[0x48];
    S_00336AA0 *state;          /* 0x68 */
} M_00336AA0;

extern s32 D_001D545C;
extern s32 D_L20_001DCAAC;
__asm__(".extern D_L20_001DCAAC, 4");
extern s32 D_L20_001DCAB0;
__asm__(".extern D_L20_001DCAB0, 4");
extern f32 D_L20_001DCB10;
__asm__(".extern D_L20_001DCB10, 4");
extern f32 D_L20_001DCB14;
__asm__(".extern D_L20_001DCB14, 4");
extern s32 D_L20_001DCB1C;
__asm__(".extern D_L20_001DCB1C, 4");
extern s32 D_L20_001DCB20;
__asm__(".extern D_L20_001DCB20, 4");
extern f32 D_L20_001DCB28;
__asm__(".extern D_L20_001DCB28, 4");
extern s32 D_L20_001DCB30;
__asm__(".extern D_L20_001DCB30, 4");
extern s32 D_L20_001DCB34;
__asm__(".extern D_L20_001DCB34, 4");
extern f32 D_L20_001E2E00[];
__asm__(".extern D_L20_001E2E00, 16");
typedef struct {
    u8 pad00[0x74];
    f32 f74;
    f32 f78;
    u8 pad7C[4];
} E_00336AA0;

extern E_00336AA0 *D_L20_001E0380;
__asm__(".extern D_L20_001E0380, 16");
extern s32 func_00382498(s32, s32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00443B88(void *, f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_00382538(void);
extern void func_0038D328(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern s32 func_00382468(s32);
extern s32 func_L01_00463378(void *, void *, void *, s32, s32, s32, s32, s32, s32);

/* Copies one quadword vector. */
static __inline__ void copy_00336AA0(V_00336AA0 *dest, V_00336AA0 *src)
{
    *(vu0_q *)dest = *(vu0_q *)src;
}

/* Builds a new lightning bolt in the moby's pvars: 32 jittered and smoothed points with drift
   velocities along the local y axis, plus four forks of four points each, and a random lifetime.
   If the camera is at least 4 units away it also spawns glow particles along the bolt, oriented
   by the angles of a cuboid (probably) with a random roll. */
void func_L20_00336AA0(void *moby_ptr)
{
    S_00336AA0 *pvars;
    V_00336AA0 raw_points[32];
    V_00336AA0 raw_velocities[32];
    V_00336AA0 tmp;
    V_00336AA0 tmp2;
    V_00336AA0 matrix[4];
    s32 i, j, segment, point, fork_start;
    M_00336AA0 *moby = moby_ptr;
    s32 fork, tip;
    f32 length, along;

    pvars = moby->state;
    moby->pos.w = 1.0f;
    pvars->frames_left = func_00382498((D_L20_001DCAAC * 5 + 2) / 6, (D_L20_001DCAB0 * 5 + 2) / 6);
    pvars->lifetime = pvars->frames_left;
    if (D_001D545C == 0xD5 || D_001D545C == 0x10 || D_001D545C == 0x14)
        length = func_003824E0(15.0f, 20.0f);
    else
        length = func_003824E0(4.0f, 8.0f);

    for (i = 0; i < 32; i++) {
        along = (f32)i / 31.0f;
        along = (0.5f - along) * length;
        /* The three points at each end get no jitter or drift. */
        if (i < 3 || i > 28) {
            qzero(&raw_points[i]);
            qzero(&raw_velocities[i]);
        } else {
            func_L01_00443B88(&raw_points[i], 0.0f, D_L20_001DCB10);
            if (D_001D545C == 0x10 || D_001D545C == 0xD5)
                func_L01_00443B88(&raw_velocities[i], 0.0f, 0.24000001f);
            else
                func_L01_00443B88(&raw_velocities[i], 0.0f, D_L20_001DCB14 * 0.020000001f);
        }
        raw_points[i].w = 1.0f;
        raw_points[i].y += along;
    }

    for (j = 0; j < 32; j++) {
        if (j == 0 || j == 31) {
            copy_00336AA0(&pvars->points[j], &raw_points[j]);
            copy_00336AA0(&pvars->velocities[j], &raw_velocities[j]);
        } else {
            vec_add_ab(&tmp, &raw_points[j - 1], &raw_points[j]);
            vec_add_ab(&tmp, &tmp, &raw_points[j + 1]);
            func_0038CE20(&pvars->points[j], &tmp, 0.333f);
            vec_add_ba(&tmp, &raw_velocities[j - 1], &raw_velocities[j]);
            vec_add_ba(&tmp, &tmp, &raw_velocities[j + 1]);
            func_0038CE20(&pvars->velocities[j], &tmp, 0.333f);
        }
    }

    for (fork = 0; fork < 4; fork++) {
        if (D_001D545C == 0xD5 || D_001D545C == 0x10)
            func_L01_00443B88(&tmp, 1.0f, 1.0f);
        else
            func_L01_00443B88(&tmp, D_L20_001DCB10, D_L20_001DCB10);
        fork_start = (s32)func_003824E0((f32)fork * 6.0f, (f32)(fork + 1) * 6.0f) + 4;
        pvars->fork_start[fork] = fork_start;
        copy_00336AA0(&pvars->fork_points[0][fork], &pvars->points[fork_start]);
        copy_00336AA0(&pvars->fork_velocities[0][fork], &pvars->velocities[fork_start]);
        for (segment = 1; segment < 4; segment++) {
            func_L01_00443B88(&tmp2, 0.1f, 0.1f);
            if (D_001D545C == 0xD5 || D_001D545C == 0x10)
                func_L01_00443B88(&pvars->fork_velocities[segment][fork], 0.0f, 0.24000001f);
            else
                func_L01_00443B88(&pvars->fork_velocities[segment][fork], 0.0f, D_L20_001DCB14 * 0.020000001f);
            vec_add_ab(&pvars->fork_points[segment][fork], &pvars->fork_points[segment - 1][fork], &tmp);
            vec_add_ab(&pvars->fork_points[segment][fork], &pvars->fork_points[segment][fork], &tmp2);
        }
    }

    if (func_0038CF38(&moby->pos, D_L20_001E2E00) >= 4.0f) {
        pvars->rot[2] = D_L20_001E0380[pvars->cuboid].f78;
        pvars->rot[1] = D_L20_001E0380[pvars->cuboid].f74;
        pvars->rot[0] = func_00382538();
        func_0038D328(matrix, pvars->rot);
        matrix[3] = moby->pos;
        for (point = 0; point < 32; point += 8) {
            s32 color;
            func_0038D028(&tmp, &pvars->points[point], matrix);
            tmp2 = pvars->velocities[point];
            tmp2.w = D_L20_001DCB28;
            color = func_00382468(2) ? D_L20_001DCB30 : D_L20_001DCB34;
            func_L01_00463378(&tmp, &tmp2, &tmp2, D_L20_001DCB1C, D_L20_001DCB20, point >> 1, 15, ((func_00382468(10) + 20) * 5 + 2) / 6, color);
        }
        for (tip = 0; tip < 2; tip++) {
            s32 color;
            func_0038D028(&tmp, &pvars->fork_points[3][tip], matrix);
            tmp2 = pvars->fork_velocities[3][tip];
            tmp2.w = D_L20_001DCB28;
            color = func_00382468(2) ? D_L20_001DCB30 : D_L20_001DCB34;
            func_L01_00463378(&tmp, &tmp2, &tmp2, D_L20_001DCB1C, D_L20_001DCB20, pvars->fork_start[tip] >> 1, 15, ((func_00382468(10) + 20) * 5 + 2) / 6, D_L20_001DCB34);
        }
    }
}
/* localdecomp:end func_L20_00336AA0 */
