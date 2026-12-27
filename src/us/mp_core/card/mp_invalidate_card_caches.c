#include "common.h"
#include "names/us/mp_core.h"
#include "structs/globals_gameplay.h"

/* NTSC-U counterpart of func_0028B798 (src/mp_core/card/invalidate_card_caches.c), the same code at NTSC-U addresses; config/us/map.tsv does not pair them (PAL's entry holds the linker fill after the function, NTSC-U's next entry does) */

extern void mp_invalidate_card_caches_us(void);

/* localdecomp:start func_U_0028B760 */
extern s32 D_U_00240420[];
extern s32 D_U_00240450[];
extern s32 D_U_00240460[];
extern u8 mp_core_transition_state_us[];
/* Mark five cached indices invalid after the memory card worker changes saved data. */
void mp_invalidate_card_caches_us(void)
{
  u8 *new_var;
 do { new_var = mp_core_transition_state_us; D_U_00240420[0] = -1; ((struct MpTransitionState *) new_var)->first_slot = -1; D_U_00240450[0] = -1; D_U_00240460[0] = -1; } while (0);
  ((struct MpTransitionState *) new_var)->second_slot = -1;
}
/* localdecomp:end func_U_0028B760 */
