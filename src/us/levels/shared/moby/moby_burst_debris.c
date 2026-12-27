#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
#include "structs/shared_moby_records.h"
#include "vu0.h"
#include "structs/moby_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L41_0048F968 */

__asm__(".extern D_001D7BC4_sda, 4");
extern s32 D_001D7BC4_sda;
extern s32 frame_counter_l41_us;
extern s32 moby_burst_debris_frame_count_us;
extern void moby_class_bangles(void *, s32 *, s32 *);
extern void moby_play_sound_mp(s32, s32, void *);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_range_signed_mp_us(f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern BurstDrop *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
/* Throws the pieces (bangles) of a moby apart: for each piece of the class (`moby_class_bangles`)
   whose bit is set in piece_mask (and not skip_piece) it throws a drop (drop_spawn) with a random
   speed in the six-float range (the x and y components may be negative with flags 2 and 4, flags
   8 keeps the world frame), size and life from the two ranges; pieces in big_mask become the
   second kind. */
void moby_burst_debris_us(void *mv, void *bv, void *cv, void *dv, s32 maskA, s32 id, s32 skip, s32 flags,
                       s32 maskB, u8 e, s32 f) {
    struct Moby *m = mv;
    struct MobyBurstDebrisRecord *b = bv;
    f32 *c = cv;
    f32 *d = dv;
    s32 i;
    s32 n;
    s32 cnt;
    f32 r1;
    f32 r2;
    vu0_v4 v;
    BurstDrop *s;

    if (D_001D7BC4_sda != frame_counter_l41_us) {
        D_001D7BC4_sda = frame_counter_l41_us;
        moby_burst_debris_frame_count_us = 0;
    }
    moby_burst_debris_frame_count_us++;
    if (m == 0) {
        return;
    }
    *(s16 *)&m->bangles = 0;
    m->collision = 0;
    moby_class_bangles(m, &n, &cnt);
    if (id != -1) {
        moby_play_sound_mp(id, 0, m);
    }
    for (i = 0; i < cnt; i++) {
        if (skip == i) {
            continue;
        }
        if (((maskB >> i) ^ 1) & 1) {
            continue;
        }
        r1 = rand_range_mp_us(d[0], d[1]);
        r2 = rand_range_mp_us(c[0], c[1]);
        if (flags & 2) {
            v.x = rand_range_signed_mp_us(b->minimum_0, b->maximum_10) * 0.0166666675f;
        } else {
            v.x = rand_range_mp_us(b->minimum_0, b->maximum_10) * 0.0166666675f;
        }
        if (flags & 4) {
            v.y = rand_range_signed_mp_us(b->minimum_4, b->maximum_14) * 0.0166666675f;
        } else {
            v.y = rand_range_mp_us(b->minimum_4, b->maximum_14) * 0.0166666675f;
        }
        v.z = rand_range_mp_us(b->minimum_8, b->maximum_18) * 0.0166666675f;
        if (!(flags & 8)) {
            vec_rotate_by_matrix_us(&v, &v, &m->matrix[0]);
        }
        if ((maskA >> i) & 1) {
            s = debris_moby_spawn_us(m, 2, m->oclass, i, &m->position, &m->rotation, &v, e, r2, r1, 0xB4, 0, 0x80);
        } else {
            s = debris_moby_spawn_us(m, 1, m->oclass, i, &m->position, &m->rotation, &v, e, r2, r1, 0xB4, 0, 0x80);
        }
        if (s != 0 && f != 0) {
            s->unk_64 = f;
        }
    }
}
/* localdecomp:end func_L41_0048F968 */
