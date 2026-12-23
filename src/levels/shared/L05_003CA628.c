#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003CA628 */
extern s32 func_L01_004561B8(void *);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_004CB320(void);
extern void func_L01_004CB358(void);
extern s32 func_003D3CB0(void *, void *, s32, void *, void *);
extern void func_L05_003CB090(void *);
extern void func_L05_003CAE70(void *);
extern void func_L01_00404A10_003CA628(void *, void *);
extern void func_L05_003CA8F0(u8 *);
extern u8 D_L05_001D66B0[8];
extern u8 *D_L05_001EA6D8[];
extern vu0_q D_L05_001EA6E0[];

/* Writes v set to length s into d. */
static __inline__ void scale_003CA628(void *out, void *in, f32 length) {
    func_0038CF68(out, in, length);
}

/* Update for a fast shot moby. It moves by its velocity and looks ahead for a collision; on the
   first hit it records the point and the frames left to reach it, and spawns impact effects. It
   is removed when its timer runs out or it leaves the world bounds. */
void func_L05_003CA628(u8 *moby) {
    vu0_v4 previous_position;
    vu0_v4 segment_end;
    vu0_q damage[3];
    u8 *pvars;
    u8 *hit_moby;
    s32 hit_found;
    f32 frames;

    previous_position = *(vu0_v4 *)(moby + 0x10);
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        if (func_L01_004561B8(moby) == 0) {
            vec_add_ab(moby + 0x10, moby + 0x10, pvars);
        }
        if (func_0038CAD0(pvars + 0x24)) {
            func_003C2880(moby);
            return;
        }
        if (*(s32 *)(pvars + 0x30) == 0) {
            if (func_0038CEA8(pvars) > *(f32 *)(pvars + 0x20)) {
                vec_add_ab(&segment_end, moby + 0x10, pvars);
            } else {
                scale_003CA628(&segment_end, pvars, *(f32 *)(pvars + 0x20));
                vec_add_ab(&segment_end, &segment_end, moby + 0x10);
            }
            func_L01_00446760(damage, moby, 0x10001, *(f32 *)(pvars + 0x34), D_L05_001D66B0);
            func_L01_004CB320();
            hit_found = func_003D3CB0(moby + 0x10, &segment_end, 16, moby, damage);
            if (hit_found && (hit_moby = D_L05_001EA6D8[0]) && *(s16 *)(hit_moby + 0xAA) == 0x186D && hit_moby[0x20] != 2 && hit_moby[0x20] != 5) {
                hit_moby[0x20] = 4;
            }
            func_L01_004CB358();
            if (hit_found) {
                *(s32 *)(pvars + 0x30) = 1;
                *(vu0_q *)(pvars + 0x10) = D_L05_001EA6E0[0];
                frames = func_0038CF00(moby + 0x10, pvars + 0x10);
                frames = frames / func_0038CEA8(pvars);
                *(s32 *)(pvars + 0x24) = ((s32)frames * 5 + 2) / 6;
                *(f32 *)(pvars + 0x28) = 1.0f / (f32)*(s32 *)(pvars + 0x24);
                if (*(u8 **)((u8 *)D_L05_001EA6E0 - 8) == 0) {
                    func_L05_003CB090(moby);
                } else {
                    func_L05_003CAE70(pvars + 0x10);
                }
            }
        }
        func_L01_00404A10_003CA628(func_L05_003CA8F0, moby);
    }
    if (*(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
        *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
        *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L05_003CA628 */

/* localdecomp:start func_L05_003CA8F0 */
__asm__(".extern D_L05_001DEDF8, 4");
__asm__(".extern D_L05_001DEDFC, 4");
__asm__(".extern D_L05_001DEE00, 4");
__asm__(".extern D_L05_001DEE04, 4");
__asm__(".extern D_L05_001DEE08, 4");
__asm__(".extern D_L05_001DEE0C, 4");
__asm__(".extern D_L05_001DEE10, 4");
__asm__(".extern D_L05_001DEE14, 4");
__asm__(".extern D_L05_001DEE18, 4");
typedef struct {
    vu0_v4 p[4];
    u32 col[4];
    f32 uv[8];
    u8 pad70[0x20];
} Quad_3CA8F0;
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_003D2DA0(void *, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern vu0_v4 D_L05_001E2680;
extern s32 D_L05_001DEDF8;
extern s32 D_L05_001DEDFC;
extern s32 D_L05_001DEE00;
extern s32 D_L05_001DEE04;
extern f32 D_L05_001DEE08;
extern s32 D_L05_001DEE0C;
extern s32 D_L05_001DEE10;
extern s32 D_L05_001DEE14;
extern s32 D_L05_001DEE18;

/* Draw callback for the shot: builds a camera-facing strip from it to its hit point (or ahead
   along its velocity) and draws it as two layers of textured quads that fade with the time left. */
void func_L05_003CA8F0(u8 *moby) {
    Quad_3CA8F0 quad;
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 along;
    vu0_v4 corners[8];
    vu0_v4 from_camera;
    vu0_v4 side;
    vu0_v4 near_point;
    vu0_v4 far_point;
    vu0_v4 mid_point;
    u8 *pvars;
    f32 *uv;
    f32 scroll;
    f32 fade;
    s32 i;
    s32 tail_color;
    u8 state;

    pvars = *(u8 **)(moby + 0x68);
    if (moby == 0) {
        return;
    }
    state = moby[0x20];
    if (state == 0xFE) {
        return;
    }
    if (state == 0xFD) {
        return;
    }
    if (pvars == 0) {
        return;
    }
    start = *(vu0_v4 *)(moby + 0x10);
    if (*(s32 *)(pvars + 0x30) != 0) {
        end = *(vu0_v4 *)(pvars + 0x10);
        vec_sub_ab(&along, &end, &start);
    } else {
        func_0038CF68(&along, pvars, *(f32 *)(pvars + 0x20));
        vec_add_ab(&end, &start, &along);
    }
    fade = (f32)*(s32 *)(pvars + 0x24) * *(f32 *)(pvars + 0x28);

    func_003D93B0(&quad, 0x17, 0, 0x80);
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.col[1] = ((s32)(fade * 64.0f) << 24) | 0x108080;
    quad.col[0] = ((s32)(fade * 64.0f) << 24) | 0x108080;
    quad.col[3] = ((s32)(fade * 64.0f) << 24) | 0x101080;
    quad.col[2] = ((s32)(fade * 64.0f) << 24) | 0x101080;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    uv = quad.uv;
    for (i = 3; i >= 0; i--) {
        scroll = *uv - *(f32 *)(pvars + 0x2C);
        *uv = scroll;
        if (scroll <= 7.0f) {
            *uv = scroll + 7.0f;
        }
        uv += 2;
    }
    scroll = *(f32 *)(pvars + 0x2C) + 0.1f;
    *(f32 *)(pvars + 0x2C) = scroll;
    if (4.0f <= scroll) {
        *(f32 *)(pvars + 0x2C) = scroll - 4.0f;
    }

    vec_sub_ab(&from_camera, moby + 0x10, &D_L05_001E2680);
    func_0038CE90(&side, &from_camera, &along);
    func_0038CF68(&side, &side, 1.0f);
    func_0038CE20(&near_point, &along, D_L05_001DEE08);
    func_0038CE20(&far_point, &along, 1.0f - D_L05_001DEE08);
    func_0038CE20(&mid_point, &along, 0.5f);
    vec_add_ba(&near_point, &near_point, &start);
    vec_add_ab(&far_point, &far_point, &start);
    vec_add_ab(&mid_point, &mid_point, &start);
    vec_add_ab(&corners[0], &start, &side);
    vec_sub_ba(&corners[1], &start, &side);
    vec_add_ab(&corners[2], &near_point, &side);
    vec_sub_ba(&corners[3], &near_point, &side);
    vec_add_ab(&corners[4], &far_point, &side);
    vec_sub_ba(&corners[5], &far_point, &side);
    vec_add_ab(&corners[6], &end, &side);
    vec_sub_ba(&corners[7], &end, &side);

    quad.p[0] = corners[0];
    quad.p[1] = corners[1];
    quad.p[2] = corners[2];
    quad.p[3] = corners[3];
    quad.col[0] = (D_L05_001DEE00 << 16) | (D_L05_001DEDFC << 8) | D_L05_001DEDF8;
    quad.col[1] = (D_L05_001DEE00 << 16) | (D_L05_001DEDFC << 8) | D_L05_001DEDF8;
    quad.col[2] = (D_L05_001DEE04 << 24) | (D_L05_001DEE00 << 16) | (D_L05_001DEDFC << 8) | D_L05_001DEDF8;
    quad.col[3] = (D_L05_001DEE04 << 24) | (D_L05_001DEE00 << 16) | (D_L05_001DEDFC << 8) | D_L05_001DEDF8;
    func_003D2DA0(&quad, 0, 0);

    quad.p[0] = corners[4];
    quad.p[1] = corners[5];
    quad.col[0] = (D_L05_001DEE04 << 24) | (D_L05_001DEE00 << 16) | (D_L05_001DEDFC << 8) | D_L05_001DEDF8;
    quad.col[1] = (D_L05_001DEE04 << 24) | (D_L05_001DEE00 << 16) | (D_L05_001DEDFC << 8) | D_L05_001DEDF8;
    func_003D2DA0(&quad, 0, 0);

    quad.p[2] = corners[6];
    quad.p[3] = corners[7];
    quad.col[2] = (D_L05_001DEE00 << 16) | (D_L05_001DEDFC << 8) | D_L05_001DEDF8;
    quad.col[3] = (D_L05_001DEE00 << 16) | (D_L05_001DEDFC << 8) | D_L05_001DEDF8;
    func_003D2DA0(&quad, 0, 0);

    func_003D93B0(&quad, 0xE, 1, 0x80);
    tail_color = ((s32)(fade * 64.0f) << 24) | 0x40FF;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    quad.col[3] = tail_color;
    quad.col[2] = tail_color;
    quad.col[1] = tail_color;
    quad.col[0] = tail_color;
    func_0038CF68(&side, &side, 2.0f);
    vec_add_ba(&corners[0], &start, &side);
    vec_sub_ba(&corners[1], &start, &side);
    vec_add_ba(&corners[2], &mid_point, &side);
    vec_sub_ba(&corners[3], &mid_point, &side);
    vec_add_ba(&corners[4], &end, &side);
    vec_sub_ab(&corners[5], &end, &side);
    quad.p[0] = corners[0];
    quad.p[1] = corners[1];
    quad.p[2] = corners[2];
    quad.p[3] = corners[3];
    quad.col[0] = (D_L05_001DEE14 << 16) | (D_L05_001DEE10 << 8) | D_L05_001DEE0C;
    quad.col[1] = (D_L05_001DEE14 << 16) | (D_L05_001DEE10 << 8) | D_L05_001DEE0C;
    quad.col[2] = (D_L05_001DEE18 << 24) | (D_L05_001DEE14 << 16) | (D_L05_001DEE10 << 8) | D_L05_001DEE0C;
    quad.col[3] = (D_L05_001DEE18 << 24) | (D_L05_001DEE14 << 16) | (D_L05_001DEE10 << 8) | D_L05_001DEE0C;
    func_003D2DA0(&quad, 0, 0);
    quad.p[0] = corners[4];
    quad.p[1] = corners[5];
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L05_003CA8F0 */
