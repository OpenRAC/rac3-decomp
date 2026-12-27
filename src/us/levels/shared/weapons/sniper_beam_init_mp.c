#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00551618 */


typedef struct E_00551618 {
    vu0_v4 position;
    vu0_v4 unk_10;
    vu0_v4 unk_20;
    vu0_v4 unk_30;
    vu0_v4 unk_40;
    s16 unk_50;
    s16 unk_52;
    s32 unk_54;
    s32 unk_58;
    f32 unk_5C;
} E_00551618;

extern E_00551618 D_L39_003C1120[];

extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);

/* Fills in an effect table entry (indexed by a byte of the moby's vars) with the moby's position,
 * an end point offset by its vector, a perpendicular axis, a 40-tick life and a small constant. */
void sniper_beam_init_mp_us(struct Moby *o) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    u8 *p;
    E_00551618 *e;

    p = o->pvar;
    e = &D_L39_003C1120[p[0x3A]];
    vec_set_length_us(&a, p, 1.0f);
    *(vu0_q *)&b = 0;
    b.z = 1.0f;
    b.w = 1.0f;
    vec3_cross_us(&c, &a, &b);
    vec_set_length_us(&c, &c, 1.0f);
    vec3_cross_us(&e->unk_40, &c, &a);
    e->unk_30 = a;
    e->position = o->position;
    vec_add_ab(&e->unk_10, &o->position, p);
    e->unk_54 = 0;
    e->unk_20 = e->unk_10;
    e->unk_52 = 0x28;
    e->unk_58 = 0;
    e->unk_5C = 0.025f;
    e->unk_50 = 1;
}
/* localdecomp:end func_L39_00551618 */
