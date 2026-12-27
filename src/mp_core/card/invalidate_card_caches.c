#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void mp_invalidate_card_caches(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_invalidate_card_caches */
extern s32 D_002402A0[];
extern s32 D_002402D0[];
extern s32 D_002402E0[];
extern u8 mp_transition_state[];
/* Mark five cached indices invalid after the memory card worker changes saved data. */
void mp_invalidate_card_caches(void)
{
  u8 *cache;
 do { cache = mp_transition_state; D_002402A0[0] = -1; ((struct MpTransitionState *) cache)->first_slot = -1; D_002402D0[0] = -1; D_002402E0[0] = -1; } while (0);
  ((struct MpTransitionState *) cache)->second_slot = -1;
}
/* localdecomp:end mp_invalidate_card_caches */
TEXT_FILL(14);
