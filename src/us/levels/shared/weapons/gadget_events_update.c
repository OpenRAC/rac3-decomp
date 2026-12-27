#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

#include "vu0.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006702E0 */


typedef struct Pl_00672C30 {
    u8 pad0[0x2544];
    s32 unk_2544;
} Pl_00672C30;

typedef struct Me_00672C30 {
    u8 pad0[0x360];
    u8 timer;
    u8 pad361[3];
    WeaponOverrideIntView *event;
    Pl_00672C30 *unk_368;
    s16 unk_36C;
    s16 counter;
    s16 pending[2];
} Me_00672C30;

extern struct MpNetworkState D_001A5E50_006702E0;
extern s32 mp_app_channel_1_us;
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/*
 * Per-frame multiplayer update: sends and clears up to two queued 13-type messages, counts frames
 * since the player's flag and clears a flag after 61, and advances the pending event list when its
 * timestamp has passed.
 */
void gadget_events_update_us(Me_00672C30 *a0) {
    GadgetEventsUpdateView m;
    s32 i;
    s32 r;
    s16 *p = a0->pending;
    WeaponOverrideIntView *e;

    for (i = 1; i >= 0; i--, p++) {
        if (*p != -1) {
            m.unk_1C = 13;
            m.unk_18 = (a0->unk_368->unk_2544 << 16) | *p;
            m.unk_10 = 16;
            m.time = D_001A5E50_006702E0.time;
            m.unk_14 = 0;
            if (D_001A5E50_006702E0.offline == 0) {
                dme_send_app_us(D_001A5E50_006702E0.reliable | 0x40, D_001A5E50_006702E0.connection, -1, mp_app_channel_1_us, 0x20, &m);
            }
            *p = -1;
        }
    }
    if (a0->unk_368->pad0[1112] == 0) {
        a0->counter++;
    } else {
        a0->counter = 0;
    }
    if (a0->unk_36C != 0) {
        if (a0->counter >= 0x3D) {
            a0->unk_36C = 0;
        }
    }
    e = a0->event;
    if (e != 0) {
        if (D_001A5E50_006702E0.time < e->unk_04) return;
        switch (e->state) {
        case 1:
            a0->unk_36C = 1;
            a0->counter = 0;
            r = 1;
            break;
        case 2:
            a0->unk_36C = 0;
            a0->counter = 0;
            r = 1;
            break;
        default:
            r = D_001A5E50_006702E0.time > a0->event->unk_04 + 0x1770;
            break;
        }
        if (r) {
            a0->event->unk_02 = 0xFF;
            a0->event = a0->event->event;
            a0->timer--;
        }
    }
}
/* localdecomp:end func_L39_006702E0 */
