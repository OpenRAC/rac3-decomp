#include "common.h"
#include "names/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L40_003DA8D8 */

extern u8 *particle_spawn_follow_sparkle(u8 *a0, s32 a1, s32 a2, s32 a3);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
} GlowSparkleSetSlotView;


/*
 * Sets sparkle number slot_index of a glow moby: the first time it starts a follow sparkle
 * (particle_spawn_follow_sparkle) at position and fills its colour, by the team byte pVar +0x43;
 * later calls move it and add 4 to its byte +8. The four slot pointers sit at pVar +0x30.
 * @param moby the glow moby
 * @param position where the sparkle goes
 * @param slot_index 0..3.
 */
void glow_sparkle_set(struct Moby *moby, vu0_q *position, s32 slot_index) {
    struct OrbTrailVars *vars = moby->pvar;
    u8 **slots = (u8 **)vars->slot;
    u8 **slot = &slots[slot_index];

    if (*slot == 0) {
        struct GlowSparkleSetRecord *o = (struct GlowSparkleSetRecord *)particle_spawn_follow_sparkle((u8 *)position, 0, 1, 0);
        *slot = (u8 *)o;
        if (o != 0) {
            o += 2;
            o->unk_0C = 0;
            o->unk_08 = 0.25f;
            ((struct GlowSparkleSetSlot *)*slot)->unk_0C = 60000.0f;
            if (vars->unk_43 != 0) {
                ((struct GlowSparkleSetSlot *)*slot)->unk_04 = 0x7F003F7F;
            } else {
                ((struct GlowSparkleSetSlot *)*slot)->unk_04 = 0x7F7F4040;
            }
        }
    } else {
        ((GlowSparkleSetSlotView *)(*slot))->unk_10 = *position;
        (*slot)[8] += 4;
    }
}
/* localdecomp:end func_L40_003DA8D8 */
