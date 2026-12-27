#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/network_types.h"
#include "structs/moby.h"
#include "structs/globals_network.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_0052B740 */
extern struct MpNetworkState mp_network_state_us;
extern MpMatchClock D_L39_00352A40;
extern struct MpMatchRules mp_match_rules_us __attribute__((section(".sdata")));
extern void mp_match_state_init_us(s32, void *, s32, void *);
extern void mp_l39_match_update_us(void);

/* On its first frame, takes the match time limit in milliseconds from the network settings (5
   minute steps) or the match rules (minutes), -1 for none, and passes it on with its pvars,
   probably to set up the match clock; on later frames it runs `mp_l39_match_update`. */
void mp_match_controller_update_us(struct Moby *o) {
    s32 v;
    s32 a;
    struct MpNetworkState *g = &mp_network_state_us;

    if (g->map_option != 0) {
        D_L39_00352A40.duration = -1;
    }
    if (o->state == 0) {
        if (g->offline == 0) {
            v = (g->room_options & 7) * 300000;
        } else {
            v = mp_match_rules_us.unk_08 * 60000;
        }
        a = -1;
        if (v != 0) {
            a = v;
        }
        mp_match_state_init_us(a, o->pvar, (s32)(o->pvar + 0x1B0), o->pvar + 0x200);
        o->state = 1;
        o->update_dist = 0xFF;
    } else {
        mp_l39_match_update_us();
    }
}
/* localdecomp:end func_L39_0052B740 */
