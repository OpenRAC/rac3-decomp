#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"
#include "structs/mp_hero.h"
#include "structs/hero.h"

/* localdecomp:start func_L39_0053D098 */
typedef struct {
    u8 pad0[0x40];
    s32 unk_40[2];
    u8 pad48[0x88 - 0x48];
    s32 unk_88[2];
} MpNodeTeamNodesView;


extern struct MpScoreTable D_L39_00352A40;
extern s32 mp_node_event_0_received(s32 a0);
extern s32 mp_node_rebuilt_three_times(u8 *a0);
__asm__(".extern D_L39_0024C05C, 16");
extern u8 *mp_moby_instances_us;

/* Returns a value for player from their team's moby (one of the two listed in the structure at
   `mp_score_table` +0x20C): 90, raised to 210 and by 120 more for each of the two upgrade tests
   that pass (375 with both). The caller stores it at player +0x31C. */
s32 mp_node_team_value_us(struct MpHero *a0) {
    s32 r = 90;
    u8 *p = 0;
    s32 a;
    s32 b;

    if (D_L39_00352A40.tbl->arr[0] == a0->team) {
        p = mp_moby_instances_us + (D_L39_00352A40.tbl->unk_40[0] << 8);
    } else if (D_L39_00352A40.tbl->arr[1] == a0->team) {
        p = mp_moby_instances_us + (D_L39_00352A40.tbl->unk_40[1] << 8);
    }
    if (p != 0) {
        a = mp_node_rebuilt_three_times(p);
        b = mp_node_event_0_received((s32)p);
        if (b) {
            r = 210;
        }
        if (a) {
            r += 120;
        }
        if (a && b) {
            r += 120;
        }
    }
    return r;
}
/* localdecomp:end func_L39_0053D098 */
