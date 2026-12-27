#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L41_0041BB30 */


extern s32 D_L41_0024145C;
extern s32 D_001DC094_sda;
extern f32 D_001DC09C_sda;
extern f32 D_001DC0A0_sda;
extern f32 D_001DC0A4_sda_0041BB30;
extern f32 D_001DC0A8_sda;
extern f32 D_001DC098_sda;
extern s32 D_001DC088_sda;
extern s32 D_001DC08C_sda;
extern s32 D_001DC090_sda;

__asm__(".extern D_001DC094_sda, 4");
__asm__(".extern D_001DC09C_sda, 4");
__asm__(".extern D_001DC0A0_sda, 4");
__asm__(".extern D_001DC0A4_sda_0041BB30, 4");
__asm__(".extern D_001DC0A8_sda, 4");
__asm__(".extern D_001DC098_sda, 4");
__asm__(".extern D_001DC088_sda, 4");
__asm__(".extern D_001DC08C_sda, 4");
__asm__(".extern D_001DC090_sda, 4");

extern f32 rand_range_mp_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void particle_spawn_drifting_smoke_us(void *, void *, s32, s32, s32, s32, s32, s32);

/* Spawns a set of effect particles (`particle_spawn_drifting_smoke_us`) for a moby, each with a random velocity of
 * set length and two colours chosen by a global level id, skipping every other one for one level. */
void spark_burst_emit_fixed_us(void *o) {
    vu0_v4 v;
    vu0_v4 t;
    s32 flag;
    s32 c1;
    s32 c2;
    s32 i;

    flag = 0;
    if (D_L41_0024145C == 0x2D) {
        c1 = 0x7FE9D09F;
        c2 = 0x00E9D09F;
        flag = 1;
    } else {
        c1 = 0x7F325C66;
        c2 = 0x004C6C74;
    }
    for (i = 0; i < D_001DC094_sda; i++) {
        if (flag != 0 && (i & 1) == 0) {
            continue;
        }
        *(vu0_q *)&t = 0;
        t.x = rand_range_mp_us(D_001DC09C_sda, D_001DC0A0_sda);
        t.y = rand_range_mp_us(D_001DC09C_sda, D_001DC0A0_sda);
        t.z = rand_range_mp_us(D_001DC0A4_sda_0041BB30, D_001DC0A8_sda);
        v = t;
        vec_set_length_us(&v, &v, D_001DC098_sda * 0.016666668f);
        particle_spawn_drifting_smoke_us(o, &v, c1, c2, D_001DC088_sda, D_001DC08C_sda, D_001DC090_sda, 0);
    }
}
/* localdecomp:end func_L41_0041BB30 */
