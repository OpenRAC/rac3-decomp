#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L05_003CB090 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CB090;
typedef struct { s32 x, y, z, w; } TracerDebrisTints;
typedef struct { u8 pad[0x24]; f32 f24; } TracerDebrisClass;
typedef struct { u8 pad[0x24]; TracerDebrisClass *f24; u8 pad28[4]; f32 f2C; } TracerDebrisMoby;

extern f32 D_L05_001DF6D0;
extern s32 tracer_debris_chunk_count;
extern f32 tracer_debris_chunk_speed_scale;
extern f32 tracer_debris_chunk_size_min;
extern f32 tracer_debris_chunk_size_max;
extern s32 tracer_debris_tint_red;
extern s32 tracer_debris_tint_green;
extern s32 tracer_debris_tint_blue;
extern s32 tracer_debris_tint_alpha;
extern s32 tracer_debris_smoke_red;
extern s32 tracer_debris_smoke_green;
extern s32 tracer_debris_smoke_blue;
extern s32 tracer_debris_smoke_alpha;
extern s32 D_L05_001DEE4C;
extern s32 D_L05_001DEE50;
extern s32 D_L05_001DEE54;
extern f32 tracer_debris_smoke_speed;
extern s32 tracer_debris_smoke_count;
extern s32 D_L05_001DEE60;
extern f32 tracer_debris_smoke_side_min;
extern f32 tracer_debris_smoke_side_max;
extern f32 tracer_debris_smoke_up_min;
extern f32 tracer_debris_smoke_up_max;
__asm__(".extern D_L05_001DF6D0, 16");
__asm__(".extern D_L05_001DEE1C, 4");
__asm__(".extern D_L05_001DEE20, 4");
__asm__(".extern D_L05_001DEE24, 4");
__asm__(".extern D_L05_001DEE28, 4");
__asm__(".extern D_L05_001DEE2C, 4");
__asm__(".extern D_L05_001DEE30, 4");
__asm__(".extern D_L05_001DEE34, 4");
__asm__(".extern D_L05_001DEE38, 4");
__asm__(".extern D_L05_001DEE3C, 4");
__asm__(".extern D_L05_001DEE40, 4");
__asm__(".extern D_L05_001DEE44, 4");
__asm__(".extern D_L05_001DEE48, 4");
__asm__(".extern D_L05_001DEE4C, 4");
__asm__(".extern D_L05_001DEE50, 4");
__asm__(".extern D_L05_001DEE54, 4");
__asm__(".extern D_L05_001DEE58, 4");
__asm__(".extern D_L05_001DEE5C, 4");
__asm__(".extern D_L05_001DEE60, 4");
__asm__(".extern D_L05_001DEE64, 4");
__asm__(".extern D_L05_001DEE68, 4");
__asm__(".extern D_L05_001DEE6C, 4");
__asm__(".extern D_L05_001DEE70, 4");
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern s32 rand_below(s32);
extern s32 rand_int(s32, s32);
extern void dir_from_angles(V4_003CB090 *, f32, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern TracerDebrisMoby *debris_spawn(V4_003CB090 *a, V4_003CB090 *b, s32 c, s32 d, s32 e, s32 f, TracerDebrisTints *g, s32 h, s32 i, s32 j, f32 k, f32 l);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Impact effect for the shot: throws chunks of debris in tinted colors (from a palette in the
   pvars when there is one) and a few smoke puffs at the hit point. Fewer chunks are made when
   D_L05_001DF6D0 (probably the frame load) is high. */
void tracer_impact_debris(u8 *moby) {
    u8 *pvars;
    s32 chunk_count;
    s32 k;
    s32 i;
    s32 s0;
    s32 s2;
    s32 s4;
    s32 idx;
    f32 d;
    f32 pitch;
    f32 yaw;
    f32 size;
    s32 cx;
    f32 speed;
    f32 mid_size;
    f32 c0;
    V4_003CB090 velocity;
    V4_003CB090 params;

    pvars = *(u8 **)(moby + 0x68);
    chunk_count = tracer_debris_chunk_count;
    if (0.7f < D_L05_001DF6D0 && D_L05_001DF6D0 < 0.85f) {
        chunk_count = chunk_count - 1;
    } else if (0.85f < D_L05_001DF6D0) {
        chunk_count = chunk_count - 2;
    }
    {
        for (k = 0; k < chunk_count; k++) {
            TracerDebrisMoby *o;
            pitch = rand_range(0.43633232f, 0.78539819f);
            s4 = 0;
            yaw = rand_angle();
            speed = rand_range(10.0f, 20.0f);
            speed = speed * 0.020000001f;
            dir_from_angles(&velocity, speed * tracer_debris_chunk_speed_scale, yaw, pitch);
            /* Four packed colors: the tint at full, 75%, 50% and 25%. */
            *(TracerDebrisTints *)&params = (TracerDebrisTints){
                ((s32)(f32)tracer_debris_tint_alpha << 24) | ((s32)(f32)tracer_debris_tint_blue << 16) | ((s32)(f32)tracer_debris_tint_green << 8) | (s32)(f32)tracer_debris_tint_red,
                ((s32)((f32)tracer_debris_tint_alpha * 0.75f) << 24) | ((s32)((f32)tracer_debris_tint_blue * 0.75f) << 16) | ((s32)((f32)tracer_debris_tint_green * 0.75f) << 8) | (s32)((f32)tracer_debris_tint_red * 0.75f),
                ((s32)((f32)tracer_debris_tint_alpha * 0.5f) << 24) | ((s32)((f32)tracer_debris_tint_blue * 0.5f) << 16) | ((s32)((f32)tracer_debris_tint_green * 0.5f) << 8) | (s32)((f32)tracer_debris_tint_red * 0.5f),
                ((s32)((f32)tracer_debris_tint_alpha * 0.25f) << 24) | ((s32)((f32)tracer_debris_tint_blue * 0.25f) << 16) | ((s32)((f32)tracer_debris_tint_green * 0.25f) << 8) | (s32)((f32)tracer_debris_tint_red * 0.25f)
            };
            if (*(u8 **)(pvars + 0x3C) != 0) {
                idx = rand_below(*(s32 *)(pvars + 0x38)) * 4;
                c0 = (f32)tracer_debris_tint_alpha;
                cx = ((s32)c0 << 24) | ((s32)(f32)(*(u8 **)(pvars + 0x3C))[idx + 2] << 16) | ((s32)(f32)(*(u8 **)(pvars + 0x3C))[idx + 1] << 8) | (s32)(f32)(*(u8 **)(pvars + 0x3C))[idx + 0];
                s4 = ((*(u8 **)(pvars + 0x3C))[idx + 3] << 24) | ((*(u8 **)(pvars + 0x3C))[idx + 2] << 16) | ((*(u8 **)(pvars + 0x3C))[idx + 1] << 8) | (*(u8 **)(pvars + 0x3C))[idx + 0];
                ((TracerDebrisTints *)&params)->x = cx;
                ((TracerDebrisTints *)&params)->y = ((s32)(c0 * 0.75f) << 24) | ((s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 2] * 0.75f) << 16) | ((s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 1] * 0.75f) << 8) | (s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 0] * 0.75f);
                ((TracerDebrisTints *)&params)->z = ((s32)(c0 * 0.5f) << 24) | ((s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 2] * 0.5f) << 16) | ((s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 1] * 0.5f) << 8) | (s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 0] * 0.5f);
                ((TracerDebrisTints *)&params)->w = ((s32)(c0 * 0.25f) << 24) | ((s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 2] * 0.25f) << 16) | ((s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 1] * 0.25f) << 8) | (s32)((f32)(*(u8 **)(pvars + 0x3C))[idx + 0] * 0.25f);
            }
            s2 = 0;
            size = rand_range(tracer_debris_chunk_size_min, tracer_debris_chunk_size_max);
            s0 = 0;
            mid_size = tracer_debris_chunk_size_min + (tracer_debris_chunk_size_max - tracer_debris_chunk_size_min) * 0.5f;
            if (mid_size < size || rand_below(3) == 0) {
                s2 = 1;
                if (rand_below(3) != 0) {
                    if (D_L05_001DF6D0 < 0.8f) {
                        s0 = 2;
                    }
                }
            }
            o = debris_spawn((V4_003CB090 *)(pvars + 0x10), &velocity, rand_int(0x64, 0x7D), s0, s2, s4, (TracerDebrisTints *)&params, 0, 0x32, 0x78, 1.0f, 14.6f);
            if (o != 0) {
                o->f2C = o->f24->f24 * size;
            }
        }
    }
    {
        /* Then the smoke puffs. */
        for (i = 0; i < tracer_debris_smoke_count; i++) {
            params = (V4_003CB090){0.0f, 0.0f, 0.0f, 0.0f};
            params.x = rand_range(tracer_debris_smoke_side_min, tracer_debris_smoke_side_max);
            params.y = rand_range(tracer_debris_smoke_side_min, tracer_debris_smoke_side_max);
            params.z = rand_range(tracer_debris_smoke_up_min, tracer_debris_smoke_up_max);
            velocity = params;
            vec_set_length(&velocity, &velocity, tracer_debris_smoke_speed * 0.020000001f);
            particle_spawn_smoke_puff(pvars + 0x10, &velocity,
                (tracer_debris_smoke_alpha << 24) | (tracer_debris_smoke_blue << 16) | (tracer_debris_smoke_green << 8) | tracer_debris_smoke_red,
                (tracer_debris_smoke_blue << 16) | (tracer_debris_smoke_green << 8) | tracer_debris_smoke_red,
                D_L05_001DEE4C, D_L05_001DEE50, D_L05_001DEE54, D_L05_001DEE60);
        }
    }
}
/* localdecomp:end func_L05_003CB090 */
