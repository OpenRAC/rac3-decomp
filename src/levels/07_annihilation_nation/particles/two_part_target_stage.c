#include "common.h"
#include "names/levels/data_07.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003A3B40 */
extern s32 crate_is_deactivated(void *);
extern s32 annihilation_moby_base;
extern s32 D_L07_001DF41C_sda;
__asm__(".extern D_L07_001DF41C, 16");
__asm__(".extern D_L07_001DF41C_sda, 4");

/* Looks at the two mobys named in the pvars: returns 0 while the first is still in play, 1 when
   the first is out and the second is still in play, and -1 when there is nothing left. */
s32 two_part_target_stage(struct Moby *moby) {
    struct TwoPartTargetVars *vars = moby->pvar;
    s32 second, second_out;

    if (crate_is_deactivated((u8 *)annihilation_moby_base + (vars->moby_index << 8)) == 0)
        return 0;
    second = vars->second;
    if (second != -1) {
        second_out = crate_is_deactivated((u8 *)D_L07_001DF41C_sda + (second << 8));
        if (second_out == 0)
            return 1;
    }
    return -1;
}
/* localdecomp:end func_L07_003A3B40 */

/* localdecomp:start func_L07_003A3BB0 */
extern s32 two_part_target_stage(struct Moby *);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32,
                              f32, f32, f32, f32, f32, f32);
extern void crate_deactivate(u8 *);
extern u8 zero_vector[8];
__asm__(".extern D_L07_001DF41C, 16");

/* If the moby's two-part target is at the given stage, bursts the matching part into debris and
   takes it out of play. */
void two_part_target_break(struct Moby *moby, s32 stage) {
    s32 current;
    struct TwoPartTargetVars *vars;
    u8 *part;
    s32 idx;

    current = two_part_target_stage(moby);
    if (current != stage)
        return;
    vars = moby->pvar;
    if (current != 0)
        idx = vars->second;
    else
        idx = vars->moby_index;
    part = (u8 *)annihilation_moby_base;
    part += idx << 8;
    crate_debris_spawn(part, 0x25, zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f, 3.0f,
                      6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    crate_deactivate(part);
}
/* localdecomp:end func_L07_003A3BB0 */
