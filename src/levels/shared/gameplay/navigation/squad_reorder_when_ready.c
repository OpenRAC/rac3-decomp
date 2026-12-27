#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"


/* localdecomp:start func_L39_005596B0 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x14C];
    /* 0x14C */ u8 unk_14C;
    /* 0x14D */ u8 p1;
    /* 0x14E */ s16 counter;
} TimedFlagSquadVars;
/* While the squad's flag at pvars +0x14C is 1, counts frames and clears both after 251. */
void squad_tick_timed_flag(struct Moby *controller) {
    TimedFlagSquadVars *vars = controller->pvar;
    if (vars->unk_14C == 1) {
        vars->counter++;
        if (vars->counter >= 0xFB) {
            vars->unk_14C = 0;
            vars->counter = 0;
        }
    }
}
/* localdecomp:end func_L39_005596B0 */

/* localdecomp:start func_L39_005596F0 */
typedef struct {
    /* 0x000 */ s32 count;
    /* 0x004 */ u8 p0[0x74];
    /* 0x078 */ s32 unk_78;
    /* 0x07C */ u8 p1[0xC4];
    /* 0x140 */ s32 unk_140;
} ReorderSquadVars;
extern void squad_order_and_promote_leader(struct Moby *);
/* Reorders the squad when the formation-ready word is set and either it has five members or the
   hero is in a tight spot (pvars +0x140 is 1). */
void squad_reorder_when_ready(struct Moby *controller) {
    ReorderSquadVars *squad = controller->pvar;
    s32 count;
    if (squad->unk_78 != 0) {
        count = squad->count;
        if (count == 5 || squad->unk_140 == 1) {
            if (count != 0) {
                squad_order_and_promote_leader(controller);
            }
        }
    }
}
/* localdecomp:end func_L39_005596F0 */
