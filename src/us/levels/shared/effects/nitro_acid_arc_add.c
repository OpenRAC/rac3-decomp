#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_effects_records.h"
#include "vu0.h"
#include "structs/effects_types.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `nitro_acid_arc_add` in src/levels/shared/effects/comet_end_fx.c: release 20
 * (PAL 17), data at NTSC-U addresses.
 */
/* localdecomp:start func_L01_0039AA18 */
extern s32 D_L01_001DE130;
__asm__(".extern D_L01_001DE130, 4");
extern u8 D_L01_002A1EF0[];
extern f32 rand_range_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);


/* Takes the first free arc slot for owner: the arc runs from the owner to a point near end, spins
   with random angles and speeds, and lasts life frames plus a 20-frame release. */
void nitro_acid_arc_add_us(struct Moby *owner, vu0_q *end, s32 life) {
    s32 i;
    struct NitroAcidArcRecord *p;
    for (i = 0; i < D_L01_001DE130; ++i) {
        p = D_L01_002A1EF0 + i * 0xB0;
        if (p->owner == 0) {
            p->owner = owner;
            *(vu0_q *)&p->unk_20 = *(vu0_q *)&owner->position;
            *(vu0_q *)&p->unk_40 = *end;
            p->unk_20.x += rand_range_us(-0.1f, 0.1f);
            p->unk_20.y += rand_range_us(-0.1f, 0.1f);
            p->unk_20.z += rand_range_us(-0.1f, 0.1f);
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
            { AcidArcSlotView *e = (AcidArcSlotView *)p;
            e->done = 0;
            qzero(p);
            e->age = life;
            qzero(&p->unk_10);
            e->life = life;
            e->release = 20; }
            break;
        }
    }
}
/* localdecomp:end func_L01_0039AA18 */
