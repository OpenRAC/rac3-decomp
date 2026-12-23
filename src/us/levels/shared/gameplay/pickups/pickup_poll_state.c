#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_00423310 (src/levels/shared/L40_00422A78.c) */
typedef struct {
    u8 pad00[0x20];
    s32 f20;
    s32 f24;
    u8 pad28[4];
    f32 f2C;
} PickupHitRecord;
typedef struct PickupPollVars {
    u8 pad00[0x70];
    s32 f70;
    s32 f74;
    u8 pad78[0xC];
    s32 f84;
} PickupPollVars;
typedef struct {
    u8 pad00[0x20];
    u8 f20;
    u8 pad21[0x47];
    PickupPollVars *f68;
    u8 pad6C[0x3C];
    u8 fA8;
} Self_00423310;
extern void moby_set_state(void *, s32, s32);
extern void pickup_collect_effects(void *, s32, s32);
extern s32 net_time_us[];

/* localdecomp:start func_L40_00422A40 */
extern u8 *damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 func_L40_00421F78_00422A40(void *);
extern void moby_send_use_event(void *, void *);
extern s32 player_can_collect_pickup(void *, void *);
extern void pickup_event_send_player(s32, s32);
extern void pickup_collect_effects(void *, s32, s32);
extern u8 *moby_owner_player(s32);
extern s32 pickup_expire_event_pending(void *);
extern void pickup_send_expire_event(void *);
extern s32 net_time_us[];
extern s32 *mp_player_table_us[8] __attribute__((section(".sdata")));

s32 pickup_poll_state(Self_00423310 *self) {
    PickupPollVars *s2 = self->f68;
    PickupHitRecord *v = (PickupHitRecord *)damage_queue_get(self, 0x0B030001, 0);
    s32 i;
    s32 ok;
    u8 *y;
    s32 *e;

    if (v != 0) {
        if (v->f24 == 0x2000000) {
            v = 0;
        }
    }
    self->fA8 = 0xFF;
    switch (self->f20) {
    case 1:
        if (v != 0 && 0.0f < v->f2C) {
            if (func_L40_00421F78_00422A40(self) == 0) {
                pickup_collect_effects(self, 0, (s32)v);
                ok = 1;
                moby_set_state(self, 2, -1);
                y = 0;
                if (v->f20 != 0) {
                    y = moby_owner_player(v->f20);
                    if (y != 0 && y[0x1A14] == 0) {
                        ok = 0;
                    }
                }
                if (ok != 0) {
                    moby_send_use_event(self, y);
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
            if (e != 0 && vec_distance_squared((u8 *)e + 0xA0, (u8 *)self + 0x10) < 4.0f && player_can_collect_pickup(e, self) != 0) {
                pickup_event_send_player((s32)self, *e);
                break;
            }
        }
        break;
    case 6:
        if (s2->f84 != 0 && s2->f70 > 0) {
            if (s2->f70 < net_time_us[0] - s2->f74) {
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
