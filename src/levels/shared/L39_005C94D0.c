#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L39_005C94D0 */
typedef struct {
    f32 vx, vy, vz, xC;
    f32 red, green, blue, alpha;
} S_005C94D0_v;
typedef struct {
    u8 p0[4];
    s32 color;
    u8 roll;
    u8 p9;
    u8 pA[2];
    f32 size;
    f32 pos[4] __attribute__((aligned(16)));
    S_005C94D0_v v;
} S_005C94D0;
extern vu0_q D_L39_0025F760;
extern s32 D_L39_002429BC;
__asm__(".extern D_L39_002429BC, 16");

/* Updates a type 25 particle: moves it by its velocity, stops it and doubles its size if a line
   test hits the world, otherwise applies its pull to the velocity, and fades its color channels.
   Frees it once its alpha, lifetime or size runs out or it leaves the positive side of the
   world. */
void func_L39_005C94D0(S_005C94D0 *particle) {
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern void func_L39_005BC330(void *, void *, s32);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern s32 func_0038CB00(void *);
    extern void func_003CD250(void *);
    extern s32 func_L01_00448CC0(f32, f32, f32, f32);
    S_005C94D0_v *data;
    f32 *position;
    f32 red, green, blue;
    s32 swapped;
    f32 next_pos[4] __attribute__((aligned(16)));
    f32 up[4] __attribute__((aligned(16)));

    if (particle != 0) {
        data = &particle->v;
        red = data->red;
        green = data->green;
        blue = data->blue;
        swapped = 0;
        /* Negative stored channels mark the variant in which green fades slowly and red quickly. */
        if (red < 0.0f || green < 0.0f || blue < 0.0f) {
            red = -red;
            swapped = 1;
            green = -green;
            blue = -blue;
        }
        particle->pos[2] = particle->pos[2] - data->xC;
        data->alpha = data->alpha + 0.0f;
        particle->size = particle->size + -120.00001f;
        vec_add_ab(next_pos, particle->pos, data);
        if (data->vx != 0.0f || data->vy != 0.0f || data->vz != 0.0f) {
            position = particle->pos;
            if (func_003D3CB0(position, next_pos, 6, 0, 0) != 0) {
                *(vu0_q *)particle->pos = D_L39_0025F760;
                qzero(data);
                particle->size = particle->size + particle->size;
            } else {
                s32 flag = D_L39_002429BC;
                *(vu0_q *)particle->pos = *(vu0_q *)next_pos;
                if (flag != 0) {
                    func_L39_005BC330(position, up, 0);
                    if (data->xC != 0.0f) {
                        func_0038CE20(up, up, -data->xC);
                        vec_add_ab(data, data, up);
                    } else {
                        func_0038CE20(up, up, 0.009072f);
                        vec_add_ab(data, data, up);
                    }
                } else {
                    f32 k = data->xC;
                    if (k != 0.0f) {
                        data->vz = data->vz + k;
                    } else {
                        data->vz = data->vz + -0.009072f;
                    }
                }
            }
        }
        if (data->alpha <= 0.0f || func_0038CB00((u8 *)particle + 0xA) != 0 || particle->size < 0.0f || next_pos[0] < 0.01f ||
            next_pos[1] < 0.01f || next_pos[2] < 0.01f) {
            func_003CD250(particle);
            return;
        }
        if (swapped == 0) {
            red += -0.012f;
            if (red < 0.0f) {
                red = 0.0f;
            }
            green += -0.036012f;
            if (green < 0.0f) {
                green = 0.0f;
            }
        } else {
            green += -0.012f;
            if (green < 0.0f) {
                green = 0.0f;
            }
            red += -0.036012f;
            if (red < 0.0f) {
                red = 0.0f;
            }
        }
        blue += -0.060000002f;
        if (blue < 0.0f) {
            blue = 0.0f;
        }
        data->alpha = data->alpha + 0.0f;
        if (data->alpha < 0.0f) {
            data->alpha = 0.0f;
        }
        particle->color = func_L01_00448CC0(red, green, blue, data->alpha);
        if (swapped > 0) {
            data->red = -red;
            data->green = -green;
            data->blue = -blue;
        } else {
            data->red = red;
            data->green = green;
            data->blue = blue;
        }
        particle->roll = particle->roll - 1;
    }
}
/* localdecomp:end func_L39_005C94D0 */
