#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `crate_debris_spawn`: the 60 Hz step 1/60 for PAL's 0.02. Own file line (no
 * -fopt-stack), sq saves.
 */
/* localdecomp:start func_L01_0044ED60 */
extern void moby_class_bangles(void *, s32 *, s32 *);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 level_custom_gravity_us;
extern s32 rand_int_us(s32, s32);
extern u8 *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, f32, f32, u8, s32, s32, s32);
typedef void (*Fn_00451FE0)(s32, s32 *, s32, s32, s32, f32, f32);
extern Fn_00451FE0 *class_vtable_get_kind0(s32, s32);
extern void arc_effect_spawn_us(s32, s32 *, s32, s32, s32, f32);

void crate_debris_spawn_us(struct Moby *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e, f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one, s32 h, s32 k);

/* Throws up to 15 pieces off a broken moby, one for each set bit of the mask, each with a random
   heading and a speed and rise from the given ranges (in units of 0.01667 per frame). The pieces
   spawned are then optionally handed to a class callback and to `arc_effect_spawn`. */
void crate_debris_spawn_us(struct Moby *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k) {
    s32 ids[15];
    vu0_v4 vec;
    s32 n0, n1;
    /* FAKEMATCH: count pinned to $s4 and i to $s3, so i's init is the move $s3,$s4 copy as retail */
    register s32 count __asm__("$20") = 0;
    register s32 i __asm__("$19");
    f32 ang, scale, r;
    Fn_00451FE0 *cb;
    u8 type = e;

    /* FAKEMATCH: empty asm hides count's constant 0 so i = count stays a register copy; do-while drops the entry test */
    __asm__("" : "+r"(count));
    i = count;
    do {
        if (((a >> i) ^ 1) & 1) {
            continue;
        }
        moby_class_bangles(m, &n0, &n1);
        ang = rand_angle_us();
        scale = rand_range_us(x1, x2) * 0.016666668f;
        vec.x = fast_cos_us(ang) * scale;
        vec.y = fast_sin_us(ang) * scale;
        vec.z = 0.0f;
        vec.z = rand_range_us(x3, x4) * 0.016666668f;
        if (level_custom_gravity_us) {
            vec_rotate_by_matrix_us(&vec, &vec, &m->matrix[0]);
        }
        vec_add_ab(&vec, &vec, b);
        if (x6 == -1.0f) {
            x6 = rand_range_us(90.0f, 270.0f);
        }
        if (x5 == -1.0f) {
            r = rand_range_us(10.0f, 20.0f);
        } else {
            r = rand_range_us(x5 * 0.7f, x5 * 1.3f);
        }
        x5 = r;
        f = f > 180 ? rand_int_us(180, f) : f;
        ids[i] = (s32)debris_moby_spawn_us(m, 2, m->oclass, i, &m->position, &m->rotation,
                                        &vec, x6, r, type, f, g, 0x80);
        if (ids[i]) {
            count++;
        }
    } while (++i < 15);
    if (c) {
        cb = class_vtable_get_kind0(0x1CD7, 4);
        if (cb) {
            (*cb)(count, ids, d, 7, 5, x0, -100000.0f);
        }
    }
    if (h) {
        arc_effect_spawn_us(count, ids, h, k, 30, one);
    }
}
/* localdecomp:end func_L01_0044ED60 */
