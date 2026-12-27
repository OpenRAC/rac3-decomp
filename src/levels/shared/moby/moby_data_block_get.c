#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_data_block_get.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_match.h"

/* localdecomp:start func_L40_0041D9E0 */
/*
 * Class interface lookup that returns the 8-byte block at pVar +0x20 and its size.
 * @param a0 the moby.
 * @param a1 receives the pointer.
 * @param a2 receives the size 8.
 */
s32 moby_data_block_get(struct Moby *moby, u8 **data_out, s32 *size_out) {
    struct VarsRecord *pvar = moby->pvar;
    *size_out = 8;
    *data_out = pvar->unk_20;
    return 0;
}
/* localdecomp:end func_L40_0041D9E0 */

/* localdecomp:start func_L40_0041DA00 */
extern s32 node_capture_counts;
__asm__(".extern D_L40_00249840, 16");
extern s32 node_capture_count_red;
__asm__(".extern D_L40_00249844, 16");
extern struct MpMatchSettings *mp_match_settings_l40;
__asm__(".extern D_L40_00241640, 16");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern u16 *moby_group_table[];
extern struct SiegeMatchState siege_match_state;
extern u8 *moby_array_0041DA00;
extern s32 moby_group_last_index;
typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ s32 unk_20;
    /* 0x24 */ s32 unk_24;
    /* 0x28 */ s32 unk_28;
    /* 0x2C */ s32 unk_2C;
    /* 0x30 */ s32 unk_30;
    /* 0x34 */ s32 moby_group_index;
    /* 0x38 */ s32 unk_38;
    /* 0x3C */ s32 moby_index;
    /* 0x40 */ u8 unk_40[1];
} ControlNodeVars;
extern void tie_hide_nearest(void *, s32);
extern void moby_remove(void *);
extern void node_notify_linked_mobys(void *, s32, s32);
extern s32 moby_make_guber(void *, s32, s32);
extern void node_update_colour(void *, s32);
extern void tie_follow_moby_mp(void *, void *, s32);

/*
 * Moby update of a node (control point). State 0: when the game setting at `mp_match_settings_l40`
 * +0x18F is 0 the node and its listed decoration mobys (`moby_group_table`) are removed; otherwise
 * it becomes a guber, finds its index among the 8 node mobys (pVar +0x2C) and sets its start
 * colour. Every frame it updates its colour (node_update_colour) and runs `tie_follow_moby_mp`.
 * @param moby the node moby.
 */
void node_update(struct Moby *moby) {
    ControlNodeVars *pvar;
    u16 *decor;
    u8 *decor_moby;
    s32 i;

    pvar = moby->pvar;
    if (moby->state == 0) {
        node_capture_counts = 0;
        node_capture_count_red = 0;
        if (mp_match_settings_l40->options.nodes == 0) {
            tie_hide_nearest(moby, -1);
            if (pvar->moby_index >= 0) {
                moby_remove(moby_array_0041DA00 + (pvar->moby_index << 8));
            }
            decor = moby_group_table[pvar->moby_group_index];
            while ((pvar->moby_group_index & 0xFF) != 0xFF && pvar->moby_group_index <= moby_group_last_index && decor != 0
                   && ((s16)decor[-1] >= 0 || decor == moby_group_table[pvar->moby_group_index])) {
                decor_moby = moby_array + ((*decor & 0x7FFF) << 8);
                if (decor_moby == 0) {
                    break;
                }
                moby_remove(decor_moby);
                decor++;
            }
            node_notify_linked_mobys(moby, -1, 1);
            moby_remove(moby);
            return;
        }
        moby_make_guber(moby, -1, 1);
        pvar->unk_2C = -1;
        pvar->unk_20 = 0;
        pvar->unk_24 = 0;
        for (i = 0; i < 8; i++) {
            if (moby_array + (siege_match_state.bases->alt_slot_moby[i] << 8) == moby) {
                pvar->unk_2C = i;
                break;
            }
        }
        moby->state = 1;
        pvar->unk_30 = 0x80FFFFFF;
    }
    node_update_colour(moby, 0);
    tie_follow_moby_mp(moby, pvar->unk_40, -1);
}
/* localdecomp:end func_L40_0041DA00 */
