#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_weapons_records.h"


/* localdecomp:start func_L39_00520350 */
extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove(struct Moby *);
extern s32 sphere_frustum_classify(char *, f32);
extern void mp_blast_dome_outer_draw(struct Moby *);
extern void mp_blast_dome_inner_draw(struct Moby *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x28];
    /* 0x28 */ s32 slot;
} MpDomeBlastDrawVars;


/* Draw callback of the dome explosion: removes it if its entity slot is no longer held,
   otherwise draws the two shock domes when the moby is in view. */
void mp_dome_blast_draw(struct Moby *moby)
{
    char local[16];
    s32 result;

    if (moby->pvar == 0)
        return;
    result = entity_slot_is_held(moby->oclass, ((MpDomeBlastDrawVars *)moby->pvar)->slot);
    if (result == 0) {
        moby_remove(moby);
        return;
    }
    *(vu0_q *)local = *(vu0_q *)&moby->position;
    ((struct SniperBeamRecord *)local)->unk_00.w = 2.0f;
    result = sphere_frustum_classify(local, 100.0f);
    if (result == -1)
        return;
    mp_blast_dome_outer_draw(moby);
    mp_blast_dome_inner_draw(moby);
}
/* localdecomp:end func_L39_00520350 */
