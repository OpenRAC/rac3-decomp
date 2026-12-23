#include "common.h"

/* localdecomp:start func_L01_00376178 */
#include "vu0.h"
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    u8 pad70[0x18]; unsigned long tag;
} Draw_00376178;
typedef struct {
    Draw_00376178 draw;
    vu0_v4 basis[3]; vu0_v4 pos; vu0_v4 delta; vu0_v4 matrix[3];
} Work_00376178;
typedef int u128_00376178 __attribute__((mode(TI)));
extern vu0_v4 D_L01_001E2A40;
extern vu0_v4 D_001A4EC0;
extern vu0_v4 D_L01_001D7C50[];
extern void func_003D93B0(void *, s32, s32, s32);
extern void func_0038CF68_00376178(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003A9440(s32, unsigned long);
extern void func_003D2DA0(void *, s32, s32);
extern void func_00389478(void *, f32 *, f32 *);

/* Draws one of the rift's rings: a camera-facing quad of the given texture, rolled by angle and
   moved offset units toward the camera, then a second pass that fills it with a copy of the
   frame. stretch scales each corner's distance from the center when picking that copy's
   coordinates. */
void func_L01_00376178(void *position, s32 texture, f32 size, f32 offset, f32 angle, f32 stretch) {
    Work_00376178 work;
    s32 i;
    func_003D93B0(&work.draw, texture, 1, 0x80);
    work.draw.tag = 0x800000004A;
    work.draw.color[3] = 0x80808080;
    work.draw.color[2] = 0x80808080;
    work.draw.color[1] = 0x80808080;
    work.draw.color[0] = 0x80808080;
    *(u128_00376178 *)&work.pos = *(u128_00376178 *)position;
    work.draw.uv[0][0] = 0; work.draw.uv[0][1] = 0;
    work.draw.uv[1][0] = 0; work.draw.uv[1][1] = 1;
    work.draw.uv[2][0] = 1; work.draw.uv[2][1] = 0;
    work.draw.uv[3][0] = 1; work.draw.uv[3][1] = 1;
    vec_sub_ab(&work.basis[0], &D_L01_001E2A40, &work.pos);
    func_0038CF68_00376178(&work.basis[0], &work.basis[0], 1.0f);
    func_0038CE90(&work.basis[1], &work.basis[0], &D_001A4EC0);
    func_0038CF68_00376178(&work.basis[1], &work.basis[1], 1.0f);
    func_0038CE90(&work.basis[2], &work.basis[1], &work.basis[0]);
    if (angle != 0.0f) {
        *(u128_00376178 *)&work.delta = 0;
        work.delta.x = angle;
        func_0038D308(work.matrix, &work.delta);
        func_0038D5F0(work.basis, work.basis, work.matrix);
    }
    func_0038CE20(&work.delta, work.basis, offset);
    vec_add_ab(&work.pos, &work.pos, &work.delta);
    for (i = 0; i < 4; i++) {
        func_0038CE20(&work.draw.v[i], &D_L01_001D7C50[i], size);
        func_0038D028(&work.draw.v[i], &work.draw.v[i], work.basis);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&work.draw, 0, 0);
    {
        s32 k;
        s32 j;
        *(u128_00376178 *)&work.matrix[0] = *(u128_00376178 *)&work.draw.v[0];
        for (k = 1; k < 4; k++) vec_add_ba(&work.matrix[0], &work.matrix[0], &work.draw.v[k]);
        func_0038CE20(&work.matrix[0], &work.matrix[0], 0.25f);
        for (j = 0; j < 4; j++) {
            vec_sub_ab(&work.matrix[1], &work.draw.v[j], &work.matrix[0]);
            func_0038CE20(&work.matrix[1], &work.matrix[1], stretch);
            vec_add_ab(&work.matrix[1], &work.matrix[0], &work.matrix[1]);
            func_00389478(&work.matrix[1], &work.draw.uv[j][0], &work.draw.uv[j][1]);
        }
    }
    func_003D93B0(&work.draw, -1, 1, 0x80);
    work.draw.tag = 0x2000000054;
    func_003A9440(0x47, 0x53001);
    func_003D2DA0(&work.draw, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L01_00376178 */

/* localdecomp:start func_L01_00376490 */
/* func_L01_00376490 (wave 14 retry r83, from r53's 8-diff first draft): the ribbon loop is the matched sibling
 * func_L01_00360A48's form, i = 0; do { ... i++; } while (i < 33); with i declared in the loop's own block and the
 * 24-entry loop counting with n. gcse's PRE then hoists i + 1 above the if (i != 0) block as retail does, and the
 * reaching registers (and so reload's stack slots) come in retail's order. */
typedef struct {
    vu0_v4 v[4]; u32 color[4]; f32 uv[4][2];
    unsigned long x70; u8 pad78[0x10]; unsigned long tag;
} Draw_00376490;
typedef struct {
    u8 pad0[0x40]; f32 phase, radius; u8 pad48[0x20];
    f32 scale; u8 pad6C[4];
    f32 a, b, angle, angle2, t; u8 pad84[4]; f32 spin; u8 pad8C[0x14];
    vu0_v4 direction[24], result[24]; f32 angles[24];
} State_00376490;
/* Draws the open rift: a distorting lens built from 32 ribbon segments, four rings, 24 beams
   reaching out from the center, and several glows. It also advances the animation values in the
   rift's pvars. */
void func_L01_00376490(u8 *obj) {
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern f32 func_0038DAB8(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038D890(void *, void *, void *, f32);
    extern void func_L01_0040A8C0(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
    vu0_v4 v0, dir, side, up, base, start, prev, cur, tmp;
    Draw_00376490 packet;
    State_00376490 *vars = *(State_00376490 **)(obj + 0x68);
    f32 openness = vars->t;
    f32 lens_pull, segment_angle, sine, cosine, ray_length, ray_limit;
    s32 j, k, n;

    if (1.0f < openness) {
        vars->t = 1.0f;
    } else if (openness < 0.0f) {
        vars->t = 0.0f;
    }
    lens_pull = (1.0f - func_0038D098(openness * 3.1415927f)) * 0.5f * 0.6f;
    vec_sub_ab(&dir, obj + 0x10, &D_L01_001E2A40);
    func_0038CF68(&dir, &dir, vars->t + 0.5f);
    func_0038CF68(&up, &D_001A4EC0, 1.0f);
    func_0038CE90(&up, &dir, &up);
    func_0038CF68(&up, &up, vars->t + 1.0f);
    func_0038CE90(&side, &up, &dir);
    func_0038CF68(&side, &side, vars->t + 0.5f);
    func_0038CF68(&v0, &up, -0.05f);
    vec_add_ba(&base, obj + 0x10, &v0);
    vec_add_ba(&start, &base, &dir);
    func_0038CE20(&v0, &dir, -0.05f);
    vec_add_ab(&base, &base, &dir);
    segment_angle = vars->spin = func_0038DAB8(vars->spin, 0.0139626348f);
    {
        s32 i;

        i = 0;
        do {
            *(vu0_q *)&cur = *(vu0_q *)&base;
            sine = func_0038D098(segment_angle);
            cosine = func_0038D0B0(segment_angle);
            if (sine != 0.0f) {
                func_0038CE20(&tmp, &up, sine);
                vec_add_ab(&cur, &cur, &tmp);
            }
            if (cosine != 0.0f) {
                func_0038CE20(&tmp, &side, cosine);
                vec_add_ab(&cur, &cur, &tmp);
            }
            if (i != 0) {
                func_003D93B0(&packet, 0x4D, 1, 0x80);
                packet.tag = 0x800000004A;
                *(vu0_q *)&packet.v[0] = *(vu0_q *)&prev;
                *(vu0_q *)&packet.v[1] = *(vu0_q *)&cur;
                packet.color[3] = 0x80808080;
                packet.color[2] = 0x80808080;
                packet.color[1] = 0x80808080;
                packet.color[0] = 0x80808080;
                packet.uv[0][0] = 0.0f; packet.uv[0][1] = 0.0f;
                packet.uv[1][0] = 1.0f; packet.uv[1][1] = 0.0f;
                packet.uv[2][0] = 0.0f; packet.uv[2][1] = 1.0f;
                packet.uv[3][0] = 1.0f; packet.uv[3][1] = 1.0f;
                *(vu0_q *)&packet.v[2] = *(vu0_q *)&start;
                *(vu0_q *)&packet.v[3] = *(vu0_q *)&start;
                func_003A9440(0x47, 0x31001);
                func_003D2DA0(&packet, 0, 0);
                for (j = 0; j < 4; j++) {
                    func_00389478(&packet.v[j], &packet.uv[j][0], &packet.uv[j][1]);
                }
                tmp.x = (packet.uv[0][0] + packet.uv[1][0]) * 0.5f;
                tmp.y = (packet.uv[0][1] + packet.uv[1][1]) * 0.5f;
                for (k = 2; k < 4; k++) {
                    packet.uv[k][0] += (tmp.x - packet.uv[k][0]) * lens_pull;
                    packet.uv[k][1] += (tmp.y - packet.uv[k][1]) * lens_pull;
                }
                func_003D93B0(&packet, -1, 1, 0x80);
                packet.x70 = 5;
                packet.tag = 0x8000000054;
                func_003A9440(0x47, 0x53001);
                func_003D2DA0(&packet, 0, 0);
                func_003A9440(0x47, 0x5360B);
            }
            *(vu0_q *)&prev = *(vu0_q *)&cur;
            segment_angle = func_0038DAB8(segment_angle, 0.19634955f);
            i++;
        } while (i < 33);
    }
    vars->a -= 0.04f;
    if (vars->a <= 0.1f) {
        vars->a = vars->scale * 2.25f;
    }
    vars->b -= 0.025f;
    if (vars->b <= 0.1f) {
        vars->b = vars->scale * 2.25f;
    }
    vars->angle = func_0038DAB8(vars->angle, 0.052359879f);
    vars->angle2 = func_0038DAB8(vars->angle, 0.087266468f);
    func_L01_00376178(obj + 0x10, 54, vars->a, 0.5f, vars->angle, 0.8f);
    func_L01_00376178(obj + 0x10, 54, vars->b, 0.5f, vars->angle2, 0.8f);
    func_L01_00376178(obj + 0x10, 54, vars->scale * 2.27f, 0.5f, -vars->angle, 0.8f);
    func_L01_00376178(obj + 0x10, 54, vars->scale * 2.27f, 0.5f, vars->angle, 0.8f);
    for (n = 0; n < 24; n++) {
        func_0038D890(&vars->result[n], &vars->result[n], &vars->direction[n], vars->angles[n]);
        ray_length = vars->radius + 0.03f;
        ray_limit = vars->scale * 3.0f;
        vars->radius = ray_length;
        if (ray_limit < ray_length) {
            vars->radius = ray_limit;
        }
        func_0038CF68(&vars->result[n], &vars->result[n], vars->radius);
        vec_add_ab(&cur, &vars->result[n], obj + 0x10);
        *(vu0_q *)&tmp = *(vu0_q *)(obj + 0x10);
        func_L01_0040A8C0(&cur, &tmp, 18, 1, 0x2020FF, 0x2020FF, 0x2FFF2020, 0x2FFF2020,
                          vars->scale * 0.08f, vars->scale * 3.0f, vars->phase);
    }
    vars->phase -= func_003824E0(0.025f, 0.035f);
    if (vars->phase <= -8.0f) {
        vars->phase += 8.0f;
    }
    func_003D9508(obj + 0x10, 57, 0x4FFFFFFF, 1, vars->scale * 0.25f * 1.3f, 0.0f, func_00382538());
    func_003D9508(obj + 0x10, 11, 0x3FFF2040, 3, vars->scale * 0.3f * 1.3f, 0.01f, func_00382538());
    func_003D9508(obj + 0x10, 57, 0x4FFFFFFF, 1, vars->scale * 0.27f * 1.3f, 0.0f, func_00382538());
    func_003D9508(obj + 0x10, 11, 0x3FFF2040, 1, vars->scale * 0.35f * 1.3f, 0.01f, func_00382538());
}
/* localdecomp:end func_L01_00376490 */

/* localdecomp:start func_L01_00376D08 */
#include "vu0.h"
typedef struct {
    u8 pad[0x40]; f32 phase, radius; u8 pad48[0x28];
    f32 a, b, angle, angle2; u8 pad80[0x20];
    vu0_v4 direction[24], result[24]; f32 angles[24];
} State_00376D08;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; State_00376D08 *state; } M_00376D08;
extern f32 func_0038DAB8(f32, f32);
extern void func_L01_00376178(void *, s32, f32, f32, f32, f32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0040A8C0(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
/* Draws the closing rift: the rings narrow to nothing and the beams shorten by 0.125 units a
   frame, with the glows still on top; there is no lens. */
void func_L01_00376D08(M_00376D08 *obj)
{
    vu0_v4 ray_end, center;
    State_00376D08 *vars = obj->state;
    s32 i;
    vars->a -= 0.04f;
    if (vars->a <= 0.0f) vars->a = 0.0f;
    vars->b -= 0.025f;
    if (vars->b <= 0.0f) vars->b = 0.0f;
    vars->angle = func_0038DAB8(vars->angle, 0.052359879f);
    vars->angle2 = func_0038DAB8(vars->angle, 0.087266468f);
    func_L01_00376178(&obj->pos, 54, vars->a, 0.5f, vars->angle, 0.5f);
    func_L01_00376178(&obj->pos, 54, vars->b, 0.5f, vars->angle2, 0.5f);
    func_L01_00376178(&obj->pos, 54, vars->radius, 0.5f, -vars->angle, 0.8f);
    func_L01_00376178(&obj->pos, 54, vars->radius, 0.5f, vars->angle, 0.8f);
    vars->radius -= 0.125f;
    if (vars->radius < 0.0f) vars->radius = 0.0f;
    for (i = 0; i < 24; i++) {
        func_0038D890(&vars->result[i], &vars->result[i], &vars->direction[i], vars->angles[i]);
        func_0038CF68(&vars->result[i], &vars->result[i], vars->radius);
        vec_add_ab(&ray_end, &vars->result[i], &obj->pos);
        *(vu0_q *)&center = *(vu0_q *)&obj->pos;
        func_L01_0040A8C0(&ray_end, &center, 18, 1, 0x2020FF, 0x2020FF, 0x1FFF2020, 0x1FFF2020, 0.08f, 3.0f, vars->phase);
    }
    vars->phase -= func_003824E0(0.025f, 0.035f);
    if (vars->phase <= -8.0f) vars->phase += 8.0f;
    func_003D9508(&obj->pos, 57, 0x4FFFFFFF, 1, 0.25f, 0.0f, func_00382538());
    func_003D9508(&obj->pos, 11, 0x3FFF2040, 3, 0.3f, 0.01f, func_00382538());
    func_003D9508(&obj->pos, 57, 0x4FFFFFFF, 1, 0.27f, 0.0f, func_00382538());
    func_003D9508(&obj->pos, 11, 0x3FFF2040, 1, 0.35f, 0.01f, func_00382538());
}
/* localdecomp:end func_L01_00376D08 */

/* localdecomp:start func_L01_003770A8 */
__asm__(".extern D_L01_001DDAD4, 4");
__asm__(".extern D_L01_001DDAE0, 4");
__asm__(".extern D_L01_001DDAEC, 4");
__asm__(".extern D_L01_001DDAE4, 4");
__asm__(".extern D_L01_001DDAF0, 4");
__asm__(".extern D_L01_001DDAE8, 4");
__asm__(".extern D_L01_001DDAF4, 4");
__asm__(".extern D_L01_001DDAF8, 4");

typedef struct {
    u8 pad0[0x10];
    f32 pos[4];       /* 0x10 */
    u8 pad20[0x68 - 0x20];
    u8 *state;        /* 0x68 */
} M_3770A8;

extern f32 D_L01_001DDAD4;   /* spin of the first billboard, degrees a frame */
extern f32 D_L01_001DDAE0;
extern f32 D_L01_001DDAEC;
extern f32 D_L01_001DDAE4;
extern f32 D_L01_001DDAF0;
extern f32 D_L01_001DDAE8;
extern f32 D_L01_001DDAF4;
extern f32 D_L01_001DDAF8;   /* the drawn size */
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
extern void func_L01_0040AAC8(void *, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* rift_flight_draw: the rift's in-flight draw within 96 u of the view */
void func_L01_003770A8(M_3770A8 *obj) {
    f32 *position = obj->pos;
    f32 *pvars = (f32 *)obj->state;
    f32 glow_size;
    f32 glow_roll;

    pvars[12] = func_0038DAB8(pvars[12], D_L01_001DDAD4 * 0.017453292f);
    D_L01_001DDAE0 = func_0038DAB8(D_L01_001DDAE0, func_003824E0(-0.5f, -1.0f) * 0.017453292f);
    D_L01_001DDAEC = func_0038DAB8(D_L01_001DDAEC, func_003824E0(-1.0f, -2.0f) * 0.017453292f);
    D_L01_001DDAE4 = func_0038DAB8(D_L01_001DDAE4, func_003824E0(-1.0f, -1.5f) * 0.017453292f);
    D_L01_001DDAF0 = func_0038DAB8(D_L01_001DDAF0, func_003824E0(-1.5f, -2.5f) * 0.017453292f);
    D_L01_001DDAE8 = func_0038DAB8(D_L01_001DDAE8, func_003824E0(-0.5f, -1.5f) * 0.017453292f);
    D_L01_001DDAF4 = func_0038DAB8(D_L01_001DDAF4, func_003824E0(-0.5f, -1.5f) * 0.017453292f);
    func_003D9508(position, 76, 0x6FFF4040, 1, D_L01_001DDAF8 * 1.2f, 0.01f, D_L01_001DDAF0);
    func_003D9508(position, 76, 0x7FFF0032, 1, D_L01_001DDAF8 * 0.7f, 0.01f, -D_L01_001DDAEC);
    func_003D9508(position, 76, 0x7F701010, 1, D_L01_001DDAF8 * 0.2f, 0.01f, D_L01_001DDAEC);
    func_003D9508(position, 75, 0x7F204080, 1, D_L01_001DDAF8 * 0.7f, 0.01f, D_L01_001DDAF0);
    func_L01_0040AAC8(position, 71, 72, 0x4FFF0032, 0, D_L01_001DDAF8, 1.0f, 1.4f, D_L01_001DDAE0, D_L01_001DDAEC, 0.0f);
    func_L01_0040AAC8(position, 71, 72, 0x4F804020, 0, D_L01_001DDAF8, 1.0f, 1.4f, D_L01_001DDAE4, D_L01_001DDAF0, 0.05f);
    func_L01_0040AAC8(position, 71, 72, 0x4F20207F, 0, D_L01_001DDAF8, 1.0f, 1.4f, D_L01_001DDAE8, D_L01_001DDAF4, 0.1f);
    glow_size = D_L01_001DDAF8 * 1.4f;
    glow_roll = func_00382538();
    func_003D9508(position, 11, 0x3FFF2040, 1, glow_size, 0.01f, glow_roll);
}
/* localdecomp:end func_L01_003770A8 */
