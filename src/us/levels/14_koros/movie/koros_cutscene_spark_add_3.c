#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "structs/koros_records.h"
#include "vu0.h"

/*
 * NTSC-U version of `koros_cutscene_spark_add` in
 * src/levels/14_koros/movie/koros_cutscene_spark_add.c: queues one spark at a random point on a
 * cone around the centre, into the D_L14_001EEC50_0040C0A8 record list.
 */

/* localdecomp:start func_L14_0040C0A8 */
extern s32 D_001D6BE0_sda;
__asm__(".extern D_001D6BE0_sda, 4");
extern s32 D_001D6BF0_sda;
__asm__(".extern D_001D6BF0_sda, 4");
extern f32 D_001D6BBC_sda;
__asm__(".extern D_001D6BBC_sda, 4");
extern f32 D_001D6BB8_sda;
__asm__(".extern D_001D6BB8_sda, 4");
extern s32 D_001D6C00_sda;
__asm__(".extern D_001D6C00_sda, 4");
extern f32 D_001D6C08_sda;
__asm__(".extern D_001D6C08_sda, 4");
extern f32 D_001D6C10_sda;
__asm__(".extern D_001D6C10_sda, 4");
extern f32 D_001D6C14_sda;
__asm__(".extern D_001D6C14_sda, 4");
extern f32 D_001D6BD0_sda;
__asm__(".extern D_001D6BD0_sda, 4");
extern s32 D_001D6BCC_sda;
__asm__(".extern D_001D6BCC_sda, 4");
extern s32 D_001D6BC8_sda;
__asm__(".extern D_001D6BC8_sda, 4");

extern s32 D_L14_001E64B4_0040C0A8[];
extern u8 D_L14_001E20E0_0040C0A8[];
extern u8 D_L14_001D66B0_0040C0A8;
extern u8 D_L14_001EEC50_0040C0A8[];

extern void mat4_from_mat3_us(void *, void *);
extern void matrix4_scale(void *, void *, f32);
extern s32 koros_spark_find_free(void);
extern f32 angle_add_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern void vec_jitter_us(void *, f32);
extern s32 rand_int_us(s32, s32);
extern void koros_spark_burst_spawn_us(void *);

/* Queues one spark in a record list: picks a random point on a cone around a centre (angles a and
 * b, swept by elapsed time), jitters it with vec_jitter, and stores position, size and a random
 * life. */
void koros_cutscene_spark_add_us(f32 a, f32 b, void *o, s32 base, s32 flag) {
    u8 vA[16] __attribute__((aligned(16)));
    u8 vB[16] __attribute__((aligned(16)));
    f32 dir[4];
    u8 sum[16] __attribute__((aligned(16)));
    f32 m[16];
    u8 ev[16] __attribute__((aligned(16)));
    s32 dt;
    s32 idx;
    f32 x;
    f32 y;
    f32 s;
    f32 c;
    struct KorosCutsceneSparkRecord *e;

    dt = D_L14_001E64B4_0040C0A8[0] - base;
    *(vu0_q *)vA = *(vu0_q *)&D_001D6BE0_sda;
    x = a * DEG_TO_RAD(1.0f);
    vec_add_ab(vA, &D_001D6BE0_sda, &D_001D6BF0_sda);
    y = b * DEG_TO_RAD(1.0f);
    mat4_from_mat3_us(m, D_L14_001E20E0_0040C0A8);
    *(vu0_q *)&m[12] = *(vu0_q *)&D_L14_001D66B0_0040C0A8;
    matrix4_scale(m, m, D_001D6BBC_sda);
    if (dt < D_001D6C00_sda) {
        idx = koros_spark_find_free();
        if (idx != -1) {
            *(vu0_q *)vB = *(vu0_q *)vA;
            if (flag != 0) {
                s = (f32)dt;
                x = angle_add_us(x, s * D_001D6C08_sda * DEG_TO_RAD(1.0f));
                s = s * D_001D6C10_sda;
                y = angle_add_us(y, s * DEG_TO_RAD(1.0f));
            } else {
                s = (f32)dt;
                x = angle_sub_us(x, s * D_001D6C08_sda * DEG_TO_RAD(1.0f));
                s = s * D_001D6C10_sda;
                y = angle_sub_us(y, s * DEG_TO_RAD(1.0f));
            }
            c = fast_sin_us(y);
            dir[0] = D_001D6BB8_sda * c * fast_cos_us(x);
            dir[1] = D_001D6BB8_sda * c * fast_sin_us(x);
            dir[2] = D_001D6BB8_sda * fast_cos_us(y);
            vec_jitter_us(dir, D_001D6C14_sda);
            vec_add_ab(sum, vB, dir);
            e = D_L14_001EEC50_0040C0A8 + (idx << 5);
            *(vu0_q *)&e->unk_00 = *(vu0_q *)sum;
            e->unk_00.w = D_001D6BD0_sda;
            e->unk_10 = rand_int_us(D_001D6BCC_sda, D_001D6BC8_sda);
            *(vu0_q *)ev = *(vu0_q *)&e->unk_00;
            koros_spark_burst_spawn_us(ev);
        }
    }
}
/* localdecomp:end func_L14_0040C0A8 */
