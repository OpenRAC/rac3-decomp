#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"
#include "structs/mp_hero.h"

extern void vec_rotate_by_matrix_us(f32 *, f32 *, u8 *);

/* localdecomp:start func_L39_0062F648 */
#include "vu0.h"

extern void mat3_identity_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void matrix_multiply_us(void *, void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);


/*
 * Builds a transform from the clamped scale vector and the matrices and stores the product into
 * the linked object; returns early when the field is 0.
 */
void hero_squash_stretch_mp_us(struct HeroSquashStretchRecord *s) {
    HeroScaleMatrix m;
    GatlingVec4 t;
    HeroScaleMatrix r;
    GatlingVec4 d;
    s32 i;
    s32 j;

    if (s->unk_2488 == 0) {
        return;
    }
    mat3_identity_us(&m);
    t.q = *(vu0_q *)&s->unk_F0;
    if (t.f[0] < 0.0f) {
        t.f[0] = 0.0f;
    }
    if (t.f[1] < 0.0f) {
        t.f[1] = 0.0f;
    }
    if (t.f[2] < 0.0f) {
        t.f[2] = 0.0f;
    }
    vec_set_length_us(m.m[0], m.m[0], t.f[0]);
    vec_set_length_us(m.m[1], m.m[1], t.f[1]);
    vec_set_length_us(m.m[2], m.m[2], t.f[2]);
    matrix_multiply_us(&r, &m, s->unk_60);
    matrix_multiply_us(&r, s->unk_20, &r);
    matrix_multiply_us((u8 *)s->unk_2524 + 0xC0, (u8 *)s->unk_2524 + 0xC0, &m);
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            u8 *o = *(u8 **)&((struct MpHero *)((u8 *)s + i * 0x50))->item_moby;
            if (j == 1) {
                o = *(u8 **)&((struct MpHero *)((u8 *)s + i * 0x50))->unk_454;
            }
            if (o != 0) {
                matrix_multiply_us(o + 0xC0, &r, o + 0xC0);
                vec_sub_ba(&d, o + 0x10, &s->position);
                vec_rotate_by_matrix_us(d.f, d.f, (u8 *)&r);
                vec_add_ab(o + 0x10, &d, &s->position);
            }
        }
    }
    if (s->unk_F0.x == 1.0f && s->unk_F0.y == 1.0f && s->unk_F0.z == 1.0f) {
        s->unk_2488 = 0;
    }
    approach_float_us(&s->unk_F0.x, 1.0f, 0.0666666701f);
    approach_float_us(&s->unk_F0.y, 1.0f, 0.0666666701f);
    approach_float_us(&s->unk_F0.z, 1.0f, 0.0666666701f);
}
/* localdecomp:end func_L39_0062F648 */
