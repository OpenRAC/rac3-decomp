#include "common.h"
#include "names/levels/shared.h"

typedef struct SquadOffsetVars {
    u8 pad0[0x10];
    u8 *ptr[5];
    u8 pad1[0xE0 - 0x24];
    u8 item[5][0x10];
} SquadOffsetVars;

/* localdecomp:start func_L39_005596B0 */
typedef struct { u8 p0[0x14C]; u8 f14C; u8 p1; s16 f14E; } TimedFlagSquadVars;
typedef struct { u8 p0[0x68]; TimedFlagSquadVars *v; } TimedFlagSquadMoby;
/* While the squad's flag at pvars +0x14C is 1, counts frames at +0x14E and clears both after
   251. */
void squad_tick_timed_flag(TimedFlagSquadMoby *controller) {
    TimedFlagSquadVars *vars = controller->v;
    if (vars->f14C == 1) {
        vars->f14E++;
        if (vars->f14E >= 0xFB) {
            vars->f14C = 0;
            vars->f14E = 0;
        }
    }
}
/* localdecomp:end func_L39_005596B0 */

/* localdecomp:start func_L39_005596F0 */
typedef struct { s32 w0; u8 p0[0x74]; s32 w78; u8 p1[0xC4]; s32 w140; } ReorderSquadVars;
typedef struct { u8 p0[0x68]; ReorderSquadVars *v; } ReorderControllerMoby;
extern void squad_order_and_promote_leader(ReorderControllerMoby *);
/* Reorders the squad when the formation-ready word is set and either it has five members or the
   hero is in a tight spot (pvars +0x140 is 1). */
void squad_reorder_when_ready(ReorderControllerMoby *controller) {
    ReorderSquadVars *squad = controller->v;
    s32 count;
    if (squad->w78 != 0) {
        count = squad->w0;
        if (count == 5 || squad->w140 == 1) {
            if (count != 0) {
                squad_order_and_promote_leader(controller);
            }
        }
    }
}
/* localdecomp:end func_L39_005596F0 */
