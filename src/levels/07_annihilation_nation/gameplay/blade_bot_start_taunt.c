#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* declared by functions of L07_003CC2B0.c, which this file was cut from */
void blade_bot_set_state(void *, s32);
extern void blade_bot_set_state(void *, s32);
extern s32 rand_int(s32, s32);

/* localdecomp:start func_L07_003CDC48 */
extern int rand_int(int, int);
extern void blade_bot_set_state(void *, int);
/* Starts one of states 21 or 22 at random, probably a taunt after a hit. */
void blade_bot_start_taunt(struct Moby *moby) {
    blade_bot_set_state(moby, rand_int(0, 1) + 0x15);
}
/* localdecomp:end func_L07_003CDC48 */
