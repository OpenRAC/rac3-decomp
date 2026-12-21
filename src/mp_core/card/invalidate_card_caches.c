#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
extern void mp_invalidate_card_caches(void);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_invalidate_card_caches */
extern s32 D_002402A0[];
extern s32 D_002402D0[];
extern s32 D_002402E0[];
extern u8 mp_transition_state[];
/* mp_invalidate_card_caches: Mark five cached indices invalid after the memory card worker
   changes saved data. */
void mp_invalidate_card_caches(void)
{
  u8 *cache;
 do { cache = (u8 *) mp_transition_state; D_002402A0[0] = -1; *((s32 *) (cache + 0x18)) = -1; D_002402D0[0] = -1; D_002402E0[0] = -1; } while (0);
  *((s32 *) (cache + 0x30)) = -1;
}
/* localdecomp:end mp_invalidate_card_caches */
TEXT_FILL(14);
