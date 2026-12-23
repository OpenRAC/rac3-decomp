#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_data_block_get.h"

/* localdecomp:start func_L40_0041D9E0 */
/* moby_data_block_get: Class interface lookup that returns the 8-byte block at pVar +0x20 and its size.
 * @param a0 the moby.
 * @param a1 receives the pointer.
 * @param a2 receives the size 8.
 */
s32 moby_data_block_get(u8 *moby, u8 **data_out, s32 *size_out) {
    u8 *pvar = *(u8 **)(moby + 104);
    *size_out = 8;
    *data_out = pvar + 32;
    return 0;
}
/* localdecomp:end func_L40_0041D9E0 */

/* localdecomp:start func_L40_0041DA00 */
extern s32 node_capture_counts;
__asm__(".extern D_L40_00249840, 16");
extern s32 node_capture_count_red;
__asm__(".extern D_L40_00249844, 16");
extern u8 *mp_match_settings_l40;
__asm__(".extern D_L40_00241640, 16");
extern u8 *moby_array;
__asm__(".extern D_L40_0024845C, 16");
extern u16 *moby_group_table[];
typedef struct { u8 pad[0x60]; s32 a60[8]; } SiegeNodeList;
typedef struct { u8 pad[0x20C]; SiegeNodeList *p20C; } SiegeNodeState;
extern SiegeNodeState siege_match_state;
extern u8 *moby_array_0041DA00;
extern s32 moby_group_last_index;
typedef struct { u8 pad0[0x20]; s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C; u8 f40[1]; } ControlNodeVars;
extern void tie_hide_nearest(void *, s32);
extern void moby_remove(void *);
extern void node_notify_linked_mobys(void *, s32, s32);
extern s32 moby_make_guber(void *, s32, s32);
extern void node_update_colour(void *, s32);
extern void tie_follow_moby_mp(void *, void *, s32);

/* node_update: Moby update of a node (control point). State 0: when the game setting at `mp_match_settings_l40` +0x18F is 0 the node and its listed decoration mobys (`moby_group_table`) are removed; otherwise it becomes a guber,
 * finds its index among the 8 node mobys (pVar +0x2C) and sets its start colour. Every frame it updates its colour (node_update_colour) and runs `tie_follow_moby_mp`.
 * @param moby the node moby.
 */
void node_update(u8 *moby) {
    ControlNodeVars *pvar;
    u16 *decor;
    u8 *decor_moby;
    s32 i;

    pvar = *(ControlNodeVars **)(moby + 0x68);
    if (moby[0x20] == 0) {
        node_capture_counts = 0;
        node_capture_count_red = 0;
        if (((s8 *)mp_match_settings_l40)[0x18F] == 0) {
            tie_hide_nearest(moby, -1);
            if (pvar->f3C >= 0) {
                moby_remove(moby_array_0041DA00 + (pvar->f3C << 8));
            }
            decor = moby_group_table[pvar->f34];
            while ((pvar->f34 & 0xFF) != 0xFF && pvar->f34 <= moby_group_last_index && decor != 0
                   && ((s16)decor[-1] >= 0 || decor == moby_group_table[pvar->f34])) {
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
        pvar->f2C = -1;
        pvar->f20 = 0;
        pvar->f24 = 0;
        for (i = 0; i < 8; i++) {
            if (moby_array + (siege_match_state.p20C->a60[i] << 8) == moby) {
                pvar->f2C = i;
                break;
            }
        }
        moby[0x20] = 1;
        pvar->f30 = 0x80FFFFFF;
    }
    node_update_colour(moby, 0);
    tie_follow_moby_mp(moby, pvar->f40, -1);
}
/* localdecomp:end func_L40_0041DA00 */
