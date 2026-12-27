#include "common.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_target_size.h"
#include "pvars/shared_moby.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* localdecomp:start func_L30_0034CE78 */
extern struct Hero hero;
extern f32 moby_target_size_hero;
extern f32 moby_target_size_hero_state_a3;
extern s32 moby_target_record(struct Moby *obj);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} MobyTargetSizeRecord;


/*
 * Returns a moby's target height or size: a fixed value for the hero (a different one in hero
 * state 0xA3), the value of its target record when it has one, else its bounding radius scaled
 * down, and 0.5 for no moby.
 */
f32 moby_target_size(struct Moby *moby) {
    s32 record;

    if (moby == 0) {
        return 0.5f;
    }
    if (moby == hero.body_moby) {
        if (hero.state == 0xA3) {
            return moby_target_size_hero_state_a3;
        }
        return moby_target_size_hero;
    }
    record = moby_target_record(moby);
    if (record != 0) {
        return ((MobyTargetSizeRecord *)record)->unk_10;
    }
    return moby->bsphere.w * 0.00048828125f;
}
/* localdecomp:end func_L30_0034CE78 */

/* localdecomp:start func_L30_0034CF00 */
/* Returns the pointer in the first word of the moby's pvars when mode bit 0x20 is set, else 0. */
s32 moby_target_record(struct Moby *moby) {
    struct MobyTargetRecordVars *p;
    if (!(moby->mode_flags & 0x20)) {
        return 0;
    }
    p = moby->pvar;
    return p->unk_00;
}
/* localdecomp:end func_L30_0034CF00 */
