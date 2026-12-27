#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L05_003C8EE8 */

extern f32 D_L05_001DF750;
extern s32 tracer_debris_chunk_count_us;
extern f32 tracer_debris_chunk_speed_scale_us;
extern f32 tracer_debris_chunk_size_min_us;
extern f32 tracer_debris_chunk_size_max_us;
extern s32 tracer_debris_tint_red_us;
extern s32 tracer_debris_tint_green_us;
extern s32 tracer_debris_tint_blue_us;
extern s32 tracer_debris_tint_alpha_us;
extern s32 tracer_debris_smoke_red_us;
extern s32 tracer_debris_smoke_green_us;
extern s32 tracer_debris_smoke_blue_us;
extern s32 tracer_debris_smoke_alpha_us;
extern s32 D_L05_001DEE8C;
extern s32 D_L05_001DEE90;
extern s32 D_L05_001DEE94;
extern f32 tracer_debris_smoke_speed_us;
extern s32 tracer_debris_smoke_count_us;
extern s32 D_L05_001DEEA0;
extern f32 tracer_debris_smoke_side_min_us;
extern f32 tracer_debris_smoke_side_max_us;
extern f32 tracer_debris_smoke_up_min_us;
extern f32 tracer_debris_smoke_up_max_us;
__asm__(".extern D_L05_001DF750, 16");
__asm__(".extern D_L05_001DEE5C, 4");
__asm__(".extern D_L05_001DEE60, 4");
__asm__(".extern D_L05_001DEE64, 4");
__asm__(".extern D_L05_001DEE68, 4");
__asm__(".extern D_L05_001DEE6C, 4");
__asm__(".extern D_L05_001DEE70, 4");
__asm__(".extern D_L05_001DEE74, 4");
__asm__(".extern D_L05_001DEE78, 4");
__asm__(".extern D_L05_001DEE7C, 4");
__asm__(".extern D_L05_001DEE80, 4");
__asm__(".extern D_L05_001DEE84, 4");
__asm__(".extern D_L05_001DEE88, 4");
__asm__(".extern D_L05_001DEE8C, 4");
__asm__(".extern D_L05_001DEE90, 4");
__asm__(".extern D_L05_001DEE94, 4");
__asm__(".extern D_L05_001DEE98, 4");
__asm__(".extern D_L05_001DEE9C, 4");
__asm__(".extern D_L05_001DEEA0, 4");
__asm__(".extern D_L05_001DEEA4, 4");
__asm__(".extern D_L05_001DEEA8, 4");
__asm__(".extern D_L05_001DEEAC, 4");
__asm__(".extern D_L05_001DEEB0, 4");
extern f32 rand_range_us(f32, f32);
extern f32 rand_angle_us(void);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern void dir_from_angles_us(vu0_v4 *, f32, f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern struct Moby *debris_spawn_us(vu0_v4 *a, vu0_v4 *b, s32 c, s32 d, s32 e, s32 f, TracerDebrisTints *g, s32 h, s32 i, s32 j, f32 k, f32 l);
extern u8 *particle_spawn_smoke_puff(void *, void *, s32, s32, s32, s32, s32, s32);

/* Fewer chunks are made when D_L05_001DF6D0 (probably the frame load) is high. */
void tracer_impact_debris_us(struct Moby *self) {
    struct TracerVars *st;
    s32 n;
    s32 k;
    s32 i;
    s32 s0;
    s32 s2;
    s32 s4;
    s32 idx;
    f32 d;
    f32 ang0;
    f32 ang1;
    f32 sc;
    s32 cx;
    f32 spd;
    f32 mid;
    f32 c0;
    vu0_v4 a;
    vu0_v4 b;

    st = self->pvar;
    n = tracer_debris_chunk_count_us;
    if (0.7f < D_L05_001DF750 && D_L05_001DF750 < 0.85f) {
        n = n - 1;
    } else if (0.85f < D_L05_001DF750) {
        n = n - 2;
    }
    {
        for (k = 0; k < n; k++) {
            struct Moby *o;
            ang0 = rand_range_us(0.43633232f, 0.78539819f);
            s4 = 0;
            ang1 = rand_angle_us();
            spd = rand_range_us(10.0f, 20.0f);
            spd = spd * 0.016666668f;
            dir_from_angles_us(&a, spd * tracer_debris_chunk_speed_scale_us, ang1, ang0);
            *(TracerDebrisTints *)&b = (TracerDebrisTints){
                ((s32)(f32)tracer_debris_tint_alpha_us << 24) | ((s32)(f32)tracer_debris_tint_blue_us << 16) | ((s32)(f32)tracer_debris_tint_green_us << 8) | (s32)(f32)tracer_debris_tint_red_us,
                ((s32)((f32)tracer_debris_tint_alpha_us * 0.75f) << 24) | ((s32)((f32)tracer_debris_tint_blue_us * 0.75f) << 16) | ((s32)((f32)tracer_debris_tint_green_us * 0.75f) << 8) | (s32)((f32)tracer_debris_tint_red_us * 0.75f),
                ((s32)((f32)tracer_debris_tint_alpha_us * 0.5f) << 24) | ((s32)((f32)tracer_debris_tint_blue_us * 0.5f) << 16) | ((s32)((f32)tracer_debris_tint_green_us * 0.5f) << 8) | (s32)((f32)tracer_debris_tint_red_us * 0.5f),
                ((s32)((f32)tracer_debris_tint_alpha_us * 0.25f) << 24) | ((s32)((f32)tracer_debris_tint_blue_us * 0.25f) << 16) | ((s32)((f32)tracer_debris_tint_green_us * 0.25f) << 8) | (s32)((f32)tracer_debris_tint_red_us * 0.25f)
            };
            if (st->unk_3C != 0) {
                idx = rand_below_us(st->unk_38) * 4;
                c0 = (f32)tracer_debris_tint_alpha_us;
                cx = ((s32)c0 << 24) | ((s32)(f32)(((u8 *)st->unk_3C))[idx + 2] << 16) | ((s32)(f32)(((u8 *)st->unk_3C))[idx + 1] << 8) | (s32)(f32)(((u8 *)st->unk_3C))[idx + 0];
                s4 = (((u8 *)st->unk_3C)[idx + 3] << 24) | (((u8 *)st->unk_3C)[idx + 2] << 16) | (((u8 *)st->unk_3C)[idx + 1] << 8) | ((u8 *)st->unk_3C)[idx + 0];
                ((TracerDebrisTints *)&b)->x = cx;
                ((TracerDebrisTints *)&b)->y = ((s32)(c0 * 0.75f) << 24) | ((s32)((f32)(((u8 *)st->unk_3C))[idx + 2] * 0.75f) << 16) | ((s32)((f32)(((u8 *)st->unk_3C))[idx + 1] * 0.75f) << 8) | (s32)((f32)(((u8 *)st->unk_3C))[idx + 0] * 0.75f);
                ((TracerDebrisTints *)&b)->z = ((s32)(c0 * 0.5f) << 24) | ((s32)((f32)(((u8 *)st->unk_3C))[idx + 2] * 0.5f) << 16) | ((s32)((f32)(((u8 *)st->unk_3C))[idx + 1] * 0.5f) << 8) | (s32)((f32)(((u8 *)st->unk_3C))[idx + 0] * 0.5f);
                ((TracerDebrisTints *)&b)->w = ((s32)(c0 * 0.25f) << 24) | ((s32)((f32)(((u8 *)st->unk_3C))[idx + 2] * 0.25f) << 16) | ((s32)((f32)(((u8 *)st->unk_3C))[idx + 1] * 0.25f) << 8) | (s32)((f32)(((u8 *)st->unk_3C))[idx + 0] * 0.25f);
            }
            s2 = 0;
            sc = rand_range_us(tracer_debris_chunk_size_min_us, tracer_debris_chunk_size_max_us);
            s0 = 0;
            mid = tracer_debris_chunk_size_min_us + (tracer_debris_chunk_size_max_us - tracer_debris_chunk_size_min_us) * 0.5f;
            if (mid < sc || rand_below_us(3) == 0) {
                s2 = 1;
                if (rand_below_us(3) != 0) {
                    if (D_L05_001DF750 < 0.8f) {
                        s0 = 2;
                    }
                }
            }
            o = debris_spawn_us(&st->position, &a, rand_int_us(0x78, 0x96), s0, s2, s4, (TracerDebrisTints *)&b, 0, 0x32, 0x78, 1.0f, 14.6f);
            if (o != 0) {
                o->scale = ((TracerDebrisClass *)o->pclass)->unk_24 * sc;
            }
        }
    }
    {
        for (i = 0; i < tracer_debris_smoke_count_us; i++) {
            b = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
            b.x = rand_range_us(tracer_debris_smoke_side_min_us, tracer_debris_smoke_side_max_us);
            b.y = rand_range_us(tracer_debris_smoke_side_min_us, tracer_debris_smoke_side_max_us);
            b.z = rand_range_us(tracer_debris_smoke_up_min_us, tracer_debris_smoke_up_max_us);
            a = b;
            vec_set_length_us(&a, &a, tracer_debris_smoke_speed_us * 0.016666668f);
            particle_spawn_smoke_puff(&st->position, &a,
                (tracer_debris_smoke_alpha_us << 24) | (tracer_debris_smoke_blue_us << 16) | (tracer_debris_smoke_green_us << 8) | tracer_debris_smoke_red_us,
                (tracer_debris_smoke_blue_us << 16) | (tracer_debris_smoke_green_us << 8) | tracer_debris_smoke_red_us,
                D_L05_001DEE8C, D_L05_001DEE90, D_L05_001DEE94, D_L05_001DEEA0);
        }
    }
}
/* localdecomp:end func_L05_003C8EE8 */
