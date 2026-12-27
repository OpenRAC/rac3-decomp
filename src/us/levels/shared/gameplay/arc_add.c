#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern void arc_add_us(struct Moby *, u8 *, s32);
extern f32 rand_range_signed_us(f32, f32);

/* localdecomp:start func_L05_0036A788 */

extern ArcAddView D_L05_0028DE80[];
extern f32 rand_range_us(f32, f32);

/* Claims a free slot of the 16-entry arc table for owner: an arc from the owner's position to pos
   that takes arg frames to extend, with random wobble settings. Does nothing if all are in use.
   */
void arc_add_us(struct Moby *owner, u8 *pos, s32 arg) {
    s32 i;
    ArcAddView *p;
    ArcAddView *base = D_L05_0028DE80;

    for (i = 0; i < 16; i++) {
        p = &base[i];
        if (p->owner == 0) {
            p->owner = (s32)owner;
            *(vu0_q *)&p->unk_20 = *(vu0_q *)&owner->position;
            p->unk_40 = *(vu0_q *)pos;
            p->unk_20 += rand_range_us(-0.1f, 0.1f);
            p->y24 += rand_range_us(-0.1f, 0.1f);
            p->unk_28 += rand_range_us(-0.1f, 0.1f);
            p->unk_50 = rand_range_us(-3.1415927f, 3.1415927f);
            p->unk_54 = rand_range_us(-3.1415927f, 3.1415927f);
            p->unk_58 = rand_range_us(-3.1415927f, 3.1415927f);
            p->unk_74 = rand_range_us(-3.1415927f, 3.1415927f);
            p->unk_78 = rand_range_us(-3.1415927f, 3.1415927f);
            p->unk_7C = rand_range_us(-3.1415927f, 3.1415927f);
            p->unk_5C = rand_range_signed_us(0.001f, 0.005f);
            p->unk_60 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_64 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_80 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_84 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_88 = rand_range_signed_us(0.001f, 0.005f);
            p->unk_68 = rand_range_us(3.25f, 4.75f);
            p->unk_6C = rand_range_us(3.25f, 4.75f);
            p->unk_70 = rand_range_us(3.25f, 4.75f);
            p->unk_8C = rand_range_us(3.25f, 4.75f);
            p->unk_90 = rand_range_us(3.25f, 4.75f);
            p->unk_94 = rand_range_us(3.25f, 4.75f);
            p->unk_98 = 20;
            qzero(&p->unk_00);
            p->unk_A4 = p->frames = arg;
            qzero(&p->unk_10);
            p->unk_A8 = 0;
            return;
        }
    }
}
/* localdecomp:end func_L05_0036A788 */
