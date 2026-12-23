#include "common.h"

/* declared by functions of L20_003368E0.c, which this file was cut from */
extern s32 D_L20_001DCAB8;
extern void func_L20_00337140(void *);

/* localdecomp:start func_L20_00337140 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x12];
    s16 timer;                  /* 0x12 */
    s32 color;                  /* 0x14 */
    u8 fork_start[4];           /* 0x18 */
    u8 pad1C[4];
    vu0_v4 points[4];             /* 0x20 */
    vu0_v4 inner_points[32];      /* 0x60 */
    vu0_v4 inner_velocities[28];  /* 0x260 */
    vu0_v4 fork_points[4][4];     /* 0x420 */
    vu0_v4 fork_velocities[4][4]; /* 0x520 */
    s32 lifetime;                 /* 0x620 */
} V_00337140;

extern s32 D_L20_001DCAB4;
__asm__(".extern D_L20_001DCAB4, 4");
__asm__(".extern D_L20_001DCAB8, 4");
extern s32 D_L20_001DCAE4;
__asm__(".extern D_L20_001DCAE4, 4");
extern s32 D_L20_001DCAE8;
__asm__(".extern D_L20_001DCAE8, 4");
extern s32 D_L20_001DCAEC;
__asm__(".extern D_L20_001DCAEC, 4");
extern s32 func_0038DBD8(s32, s32, f32);

/* Advances the lightning bolt by one frame: counts its timer down, drifts the middle points and
   the fork points, keeps each fork attached to its starting point, and fades the color through
   three stages (0 once nearly expired). */
void func_L20_00337140(void *moby) {
    V_00337140 *pvars = *(V_00337140 **)((u8 *)moby + 0x68);
    s32 i;
    s32 segment;
    s32 fork;

    if (pvars->timer != 0) {
        pvars->timer--;
        for (i = 0; i < 23; i++) {
            vec_add_ab(&pvars->inner_points[i], &pvars->inner_points[i], &pvars->inner_velocities[i]);
        }
        for (i = 0; (f32)i < 4.0f; i++) {
            for (segment = 1; segment < 4; segment++) {
                vec_add_ab(&pvars->fork_points[segment][i], &pvars->fork_points[segment][i], &pvars->fork_velocities[segment][i]);
            }
        }
        for (fork = 0; fork < 4; fork++) {
            *(vu0_q *)&pvars->fork_points[0][fork] = *(vu0_q *)&pvars->points[pvars->fork_start[fork]];
        }
    }
    if (D_L20_001DCAB4 < pvars->timer) {
        pvars->color = func_0038DBD8(D_L20_001DCAE8, D_L20_001DCAE4,
            (f32)(pvars->timer - D_L20_001DCAB4) / (f32)(pvars->lifetime - D_L20_001DCAB4));
    } else if (D_L20_001DCAB8 < pvars->timer) {
        pvars->color = func_0038DBD8(D_L20_001DCAEC, D_L20_001DCAE8,
            (f32)(pvars->timer - D_L20_001DCAB8) / (f32)(D_L20_001DCAB4 - D_L20_001DCAB8));
    } else {
        pvars->color = 0;
    }
}
/* localdecomp:end func_L20_00337140 */

/* localdecomp:start func_L20_003372C8 */
#include "vu0.h"

typedef struct {
    vu0_v4 v[4];
    u32 color[4];
    f32 uv[4][2];
    unsigned long u70, texture, u80, mode;
} Draw_3372C8;
typedef struct {
    u8 pad0[0x14];
    s32 color;
    u8 fork_start[4];
    u8 pad1C[4];
    vu0_v4 points[32];
    vu0_v4 velocities[32];
    vu0_v4 fork_points[4][4];
    vu0_v4 fork_velocities[4][4];
    u8 pad620[0x30];
    vu0_v4 rotation;
} Vars_3372C8;
extern s32 D_L20_001DBCA0;
extern vu0_v4 D_L20_001E2E00;
extern s32 D_L20_001DCAD0;
extern s32 D_L20_001DCAD4;
extern s32 D_L20_001DCAD8;
extern s32 D_L20_001DCADC;
extern s32 D_L20_001DCAE0;
__asm__(".extern D_L20_001DCAD0, 4");
__asm__(".extern D_L20_001DCAD4, 4");
__asm__(".extern D_L20_001DCAD8, 4");
__asm__(".extern D_L20_001DCADC, 4");
__asm__(".extern D_L20_001DCAE0, 4");
__asm__(".extern D_L20_001DCAF0_003372C8, 4");
extern f32 D_L20_001DCAF0_003372C8[4][2] __attribute__((section(".sdata")));
extern void func_0038D328(void *, void *);
extern void func_0038D5B0(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern long func_00389598(s32);
extern void func_003D2DA0(void *, void *, s32);

/* Copies one quadword vector. */
static __inline__ void copy_3372C8(void *dest, void *src) {
    *(vu0_q *)dest = *(vu0_q *)src;
}

/* Draw callback for the lightning bolt: renders the main path and its four forks as textured
   quads that turn to face the camera, 0.1 units to each side of the points. */
void func_L20_003372C8(void *moby) {
    Draw_3372C8 quads[3];
    vu0_v4 matrix[3];
    vu0_v4 position;
    vu0_v4 inverse[4];
    vu0_v4 camera_local;
    vu0_v4 previous_side;
    vu0_v4 side;
    vu0_v4 view;
    vu0_v4 tangent;
    Vars_3372C8 *pvars;
    s32 fork;
    s32 segment;
    s32 corner;
    s32 fork_segment;
    s32 fork_corner;
    s32 vertex;
    long texture;
    unsigned long alpha;
    u8 *fork_start;

    pvars = *(Vars_3372C8 **)((u8 *)moby + 0x68);
    D_L20_001DBCA0 |= 1;
    func_0038D328(matrix, &pvars->rotation);
    func_0038D5B0(inverse, matrix);
    position = *(vu0_v4 *)((u8 *)moby + 0x10);
    vec_sub_ba(&camera_local, &D_L20_001E2E00, (u8 *)moby + 0x10);
    func_0038D000(&camera_local, &camera_local, inverse);
    texture = func_00389598(D_L20_001DCAD0);
    alpha = (unsigned long)D_L20_001DCAD4
        | ((unsigned long)D_L20_001DCAD8 << 2)
        | ((unsigned long)D_L20_001DCADC << 4)
        | ((unsigned long)D_L20_001DCAE0 << 6)
        | (0x8000L << 24);
    quads[0].u80 = quads[1].u80 = quads[2].u80 = 0xFF9000000260UL;
    quads[0].texture = quads[1].texture = quads[2].texture = texture;
    quads[0].u70 = quads[1].u70 = quads[2].u70 = 0;
    quads[0].mode = quads[1].mode = quads[2].mode = alpha;
    for (vertex = 0; vertex < 4; vertex++) {
        quads[0].uv[vertex][1] = quads[1].uv[vertex][1] = quads[2].uv[vertex][1] = D_L20_001DCAF0_003372C8[vertex][1];
        quads[0].color[vertex] = quads[1].color[vertex] = quads[2].color[vertex] = pvars->color;
    }
    fork_start = pvars->fork_start;
    qzero(&side);
    for (segment = 0; segment < 31; segment++) {
        previous_side = side;
        if (segment < 30) {
            vec_sub_ab(&tangent, &pvars->points[segment], &pvars->points[segment+2]);
            vec_sub_ab(&view, &pvars->points[segment+1], &camera_local);
            func_0038CE90(&side, &view, &tangent);
            func_0038CF68(&side, &side, 0.1f);
        } else {
            qzero(&side);
        }
        for (corner = 0; corner < 4; corner++) {
            if (corner < 2) {
                copy_3372C8(&quads[0].v[corner], &pvars->points[segment]);
                if (corner & 1) vec_add_ab(&quads[0].v[corner], &quads[0].v[corner], &previous_side);
                else vec_sub_ab(&quads[0].v[corner], &quads[0].v[corner], &previous_side);
            } else {
                copy_3372C8(&quads[0].v[corner], &pvars->points[segment+1]);
                if (corner & 1) vec_add_ab(&quads[0].v[corner], &quads[0].v[corner], &side);
                else vec_sub_ab(&quads[0].v[corner], &quads[0].v[corner], &side);
            }
            quads[0].uv[corner][0] = D_L20_001DCAF0_003372C8[corner][0] + (f32)(segment % 4) * 0.25f;
        }
        func_003D2DA0(&quads[0], matrix, 0);
    }
    for (fork = 0; fork < 4; fork++) {
        s32 index;
        s32 lo = 0;
        s32 hi = 31;
        qzero(&side);
        index = fork_start[fork];
        if (index < hi) {
            if (index >= lo) {
                for (fork_segment = 0; fork_segment < 3; fork_segment++) {
                    previous_side = side;
                    if (fork_segment < 2) {
                        vec_sub_ab(&tangent, &pvars->fork_points[fork_segment][fork], &pvars->fork_points[fork_segment+2][fork]);
                        vec_sub_ba(&view, &pvars->fork_points[fork_segment+1][fork], &camera_local);
                        func_0038CE90(&side, &view, &tangent);
                        func_0038CF68(&side, &side, 0.1f);
                    } else {
                        qzero(&side);
                    }
                    if (fork_segment == 0) previous_side = side;
                    for (fork_corner = 0; fork_corner < 4; fork_corner++) {
                        if (fork_corner < 2) {
                            copy_3372C8(&quads[0].v[fork_corner], &pvars->fork_points[fork_segment][fork]);
                            if (fork_corner & 1) vec_add_ab(&quads[0].v[fork_corner], &quads[0].v[fork_corner], &previous_side);
                            else vec_sub_ab(&quads[0].v[fork_corner], &quads[0].v[fork_corner], &previous_side);
                        } else {
                            copy_3372C8(&quads[0].v[fork_corner], &pvars->fork_points[fork_segment+1][fork]);
                            if (fork_corner & 1) vec_add_ab(&quads[0].v[fork_corner], &quads[0].v[fork_corner], &side);
                            else vec_sub_ab(&quads[0].v[fork_corner], &quads[0].v[fork_corner], &side);
                        }
                        quads[0].uv[fork_corner][0] = D_L20_001DCAF0_003372C8[fork_corner][0] + (f32)(fork_segment % 4) * 0.25f;
                    }
                    func_003D2DA0(&quads[0], matrix, 0);
                }
        }
        }
    }
}
/* localdecomp:end func_L20_003372C8 */
