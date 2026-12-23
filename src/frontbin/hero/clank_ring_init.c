#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/hero/clank_ring_init.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
typedef struct { u8 pad[0x58]; s32 w; s32 h; union { s32 flags; u8 c; } u; } S_38EDE8;
extern void hud_counter_init(void *);
extern s32 quick_select_page;
extern s32 front_ring_closed_timer;
extern s32 ring_closed_selection;
extern s32 ring_closed_frame;
extern void quick_select_pause_start_countdown_front(void);
extern void quick_select_pause_close(void);
extern s32 level_sound_play(s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern s32 remove_hud_item(s32);
extern s32 hud_apply_anchor(S_38EDE8 *p, s32 *x, s32 *y);
extern void hud_counter_init(void *arg);

/* US draft of `clank_ring_init` (rac3-uya-decomp func_003906E8, commit 13cf5c5), names moved to PAL addresses
   where known. Not carried: differs: did not build, or built to other bytes, in PAL. */


/* localdecomp:start func_00394F48 */
extern s32 front_ring_slot_count[];
extern s32 ring_slot_tables[];
extern s32 front_clank_ring_slot_pages;
extern s32 quick_select_page;
/* Initializes Clank's ring widget: four slots, the first page, nothing selected (-2), and the
   same size and timer as the quick-select ring. */
void clank_ring_init(u8 *widget) {
    front_ring_slot_count[0] = 4;
    ring_slot_tables[0] = (s32)&front_clank_ring_slot_pages;
    *(s32 *)(widget + 0x58) = 0xD2;
    *(s32 *)(widget + 0x5C) = 0xC8;
    *(s32 *)(widget + 0x74) = -2;
    *(s16 *)(widget + 0x48) = 0;
    *(s16 *)(widget + 0x4A) = 0;
    *(s32 *)(widget + 0x78) = 0x19;
    quick_select_page = 0;
}
/* localdecomp:end func_00394F48 */
