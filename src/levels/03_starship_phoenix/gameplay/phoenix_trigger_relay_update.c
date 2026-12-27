#include "common.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_0039B418 */
s32 moby_is_triggered(void *);
extern s32 moby_array;

typedef struct {
    /* 0x00 */ u8 pad_00[0xC];
    /* 0x0C */ s32 unk_0C;
} PhoenixTriggerRelayUpdateLinkedPvars;


/* Once the moby is triggered, sets the word at pvars+0xC of the moby it names (index in its own
   pvars) to 1. */
void phoenix_trigger_relay_update(struct Moby *moby) {
    PhoenixTriggerRelayUpdateLinkedPvars *linked_pvars;

    if ((moby->state) == 0) {
        moby->state = 1U;
    }
    if (moby_is_triggered(moby) != 0) {
        linked_pvars = ((struct Moby *)(moby_array + (*((s32 *)moby->pvar) << 8)))->pvar;
        if ((linked_pvars->unk_0C) != 1) {
            linked_pvars->unk_0C = 1;
        }
    }
}
/* localdecomp:end func_L03_0039B418 */
