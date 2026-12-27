#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"
#include "structs/shared_gameplay_records.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

extern void moby_set_state(void *, s32, s32);
extern void pickup_collect_effects_us(void *, s32, s32);
extern s32 net_time_us[];

/* localdecomp:start func_L40_00422A40 */
extern struct MobyHit *damage_queue_get(void *, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 func_L40_00421F78_00422A40(void *);
extern void moby_send_use_event_us(void *, void *);
extern s32 player_can_collect_pickup(void *, void *);
extern void pickup_event_send_player(s32, s32);
extern u8 *moby_owner_player(s32);
extern s32 pickup_expire_event_pending(void *);
extern void pickup_send_expire_event(void *);
extern s32 *mp_player_table_us[8] __attribute__((section(".sdata")));

/* Per-frame check of an item pickup's state. State 1 (waiting) turns a hit into a collection
   effect (pickup_collect_effects); states 4 and 5 look for a player within 2 units who may take
   it and send the collect event (pickup_event_send_player); state 6 respawns the pickup after its
   delay (pVar +0x70 in frames). @param self the pickup moby. */
s32 pickup_poll_state_us(struct Moby *self) {
    PickupPollVars *s2 = self->pvar;
    struct MobyHit *v = damage_queue_get(self, 0x0B030001, 0);
    s32 i;
    s32 ok;
    u8 *y;
    struct MpPlayerTableRecord *e;

    if (v != 0) {
        if (v->flags == 0x2000000) {
            v = 0;
        }
    }
    self->hit = 0xFF;
    switch (self->state) {
    case 1:
        if (v != 0 && 0.0f < v->damage) {
            if (func_L40_00421F78_00422A40(self) == 0) {
                pickup_collect_effects_us(self, 0, (s32)v);
                ok = 1;
                moby_set_state(self, 2, -1);
                y = 0;
                if ((s32)v->attacker != 0) {
                    y = moby_owner_player((s32)v->attacker);
                    if (y != 0 && y[0x1A14] == 0) {
                        ok = 0;
                    }
                }
                if (ok != 0) {
                    moby_send_use_event_us(self, y);
                }
            }
        }
        break;
    case 2:
    case 3:
        break;
    case 4:
    case 5:
        for (i = 0; i < 8; i++) {
            e = mp_player_table_us[i];
            if (e != 0 && vec_distance_squared(&e->unk_A0, &self->position) < 4.0f && player_can_collect_pickup(e, self) != 0) {
                pickup_event_send_player((s32)self, e->unk_00);
                break;
            }
        }
        break;
    case 6:
        if (s2->unk_84 != 0 && s2->unk_70 > 0) {
            if (s2->unk_70 < net_time_us[0] - s2->unk_74) {
                if (pickup_expire_event_pending(self) == 0) {
                    pickup_send_expire_event(self);
                }
            }
        }
        break;
    }
    return 0;
}
/* localdecomp:end func_L40_00422A40 */
