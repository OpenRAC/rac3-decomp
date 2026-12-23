#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_004D7540 */
extern u8 hero_body_kind[];
extern s32 hero_change_state_florana(s32, s32);
/* Puts the hero back into his resting state: state 0 for body kind 0, state 81 for body kind 3,
   and nothing for other bodies. A non-zero argument passes 2 instead of 1 as the second argument
   of the state change. */
void hero_reset_state(s32 force) {
    s32 change_flag = 1;
    if (force != 0) {
        change_flag = 2;
    }
    switch (hero_body_kind[0]) {
    case 0:
        hero_change_state_florana(0, change_flag);
        break;
    case 3:
        hero_change_state_florana(81, change_flag);
        break;
    }
}
/* localdecomp:end func_L02_004D7540 */
