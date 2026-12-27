#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003B5800 */
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);
extern s32 mortar_shell_spawn_us(void *, void *, void *, s32, f32);

/*
 * For each of 6 bits set in the mask, reads a joint matrix of the moby (joint i + 6), builds a
 * position and a direction (sign flips for the upper three), picks random flags by the moby's
 * phase, and stores the `mortar_shell_spawn_us` result.
 */
void jumping_boss_throw_us(struct Moby *a0, s32 a1) {
    f32 m[16] __attribute__((aligned(16)));
    f32 v40[4] __attribute__((aligned(16)));
    f32 v50[4] __attribute__((aligned(16)));
    struct JumpingBossVars *d;
    u8 mask;
    u8 flags;
    s32 i;
    f32 sc;
    f32 *p50;
    f32 *p10;

    mask = a1;
    d = a0->pvar;
    for (i = 0; i < 6; i++) {
        if ((mask >> i) & 1) {
            moby_joint_matrix_us(a0, i + 6, m);
            *(vu0_q *)v40 = *(vu0_q *)&m[12];
            p50 = v50;
            p10 = &m[4];
            sc = 0.33333334f;
            if (i >= 3) {
                sc = -0.33333334f;
            }
            vec_set_length_us(p50, p10, sc);
            flags = rand_below_us(20) == 0;
            if (d->phase == 5) {
                flags |= 2;
            }
            if (d->phase == 5 || d->phase == 2) {
                if (rand_below_us(3) == 0) {
                    flags |= 4;
                }
            }
            *(s32 *)&d->child = mortar_shell_spawn_us(a0, v40, p50, flags, (f32)d->damage.damage2);
        }
    }
}
/* localdecomp:end func_L07_003B5800 */
