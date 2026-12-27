#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/hero.h"




/* localdecomp:start func_L40_003D5ED8 */
extern f32 vec_distance_squared(void *, void *);
extern s32 pickup_player_can_take(u8 *, struct Moby *);
extern void pickup_send_take_event(s32, s32);
extern s32 moby_has_guber_event1(s32);
extern s32 *mp_player_table_us[] __attribute__((section(".sdata")));
extern f32 pickup_collect_range_sq_l40_us;
extern s32 net_time_us[];
/*
 * The pickup's per-frame collect check; with reset set it only sets the pvars' two ids to -1. By
 * state: 1 and 2 test the eight local players (`mp_player_table`) for one in range (squared
 * distance under `pickup_collect_range_sq_l40`) that pickup_player_can_take accepts, and send the
 * take event; 3 counts the respawn timers down and re-sends it when due. Always returns 0.
 */
s32 pickup_check_collect_us(struct Moby *p, s32 a1) {
    struct PickupCheckCollectVars *q = p->pvar;
    struct MpPlayerTableRecord *e;
    s32 i;

    if (a1 != 0) {
        q->unk_00 = -1;
        q->unk_04 = 0xFFFFFFFF;
        return 0;
    }
    switch (p->state) {
    case 0:
        break;
    case 1:
    case 2:
        for (i = 0; i < 8; i++) {
            e = mp_player_table_us[i];
            if (e != 0 && vec_distance_squared(&e->unk_A0, &p->position) < pickup_collect_range_sq_l40_us && pickup_player_can_take((u8 *)e, p) != 0) {
                break;
            }
        }
        if (i < 8) {
            pickup_send_take_event((s32)p, e->unk_00);
        }
        break;
    case 3:
        if (q->unk_14 > 0 && q->unk_18 > 0) {
            if (q->unk_14 < net_time_us[0] - q->unk_18) {
                if (moby_has_guber_event1((s32)p) == 0) {
                    pickup_event_send_take(p);
                }
            }
        }
        break;
    }
    return 0;
}
/* localdecomp:end func_L40_003D5ED8 */
