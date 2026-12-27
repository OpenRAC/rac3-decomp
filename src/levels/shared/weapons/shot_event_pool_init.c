#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_0066DE08 */

typedef struct S_0066DE08i {
    u8 pad0[0x2C];
    u8 unk_2C;
} S_0066DE08i;

typedef struct S_0066DE08 {
    u8 pad0[0x10];
    ShotEventPoolInitView *moby;
    void (*fn14)(ShotEventPoolInitView *, s32);
    s32 unk_18;
} S_0066DE08;

extern s32 net_time[];
extern ShotEventPoolInitView *D_L39_0024BF6C;
extern s32 moby_get_guber(ShotEventPoolInitView *);

/*
 * Once more than 260 clock units have passed since the time, calls the reference's handler with 0,
 * provided the moby has a nonzero word, is the one in D_L39_0024BF6C, or its guber has the byte
 * set.
 */
void shot_event_expire_check(S_0066DE08 *ref) {
    struct Moby *moby = ref->moby;
    S_0066DE08i *guber;
    if (moby != 0) {
        if (ref->fn14 != 0) {
            if (net_time[0] > ref->unk_18 + 0x104) {
                if ((s32)moby->next != 0 || moby == D_L39_0024BF6C) {
                    ref->fn14(moby, 0);
                } else {
                    guber = moby_get_guber(moby);
                    if (guber != 0 && guber->unk_2C != 0) {
                        ref->fn14(ref->moby, 0);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0066DE08 */

/* localdecomp:start func_L39_0066DEB0 */
typedef struct ShotEventPoolInitShotEvent {
    u8 pad0[0x20];
    struct ShotEventPoolInitShotEvent *prev;
    struct ShotEventPoolInitShotEvent *next;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    u8 pad34[0x40 - 0x34];
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    u8 pad50[0x60 - 0x50];
    s32 unk_60;
    u8 pad64[0x70 - 0x64];
} ShotEventPoolInitShotEvent;

extern ShotEventPoolInitShotEvent shot_event_pool[];
extern ShotEventPoolInitShotEvent D_L39_003512F0[];
extern ShotEventPoolInitShotEvent *shot_event_free_list;
extern ShotEventPoolInitShotEvent *shot_event_active_list;

/* Initializes the pool of 50 shot event records: clears their state, links them into a free list
   and empties the active list. */
void shot_event_pool_init(void) {
    s32 i;
    for (i = 0; i < 50; i++) {
        ShotEventPoolInitShotEvent *shot = &shot_event_pool[i];
        shot->unk_28 = 0;
        shot->unk_4C = 0;
        shot->unk_40 = 0;
        shot->unk_44 = 0;
        shot->unk_48 = 0;
        shot->unk_2C = 0;
        shot->unk_30 = 0;
        shot->unk_60 = 0;
        if (i == 0) {
            shot_event_pool[0].prev = 0;
        } else {
            shot->prev = &D_L39_003512F0[i];
        }
        if (i == 49) {
            (shot_event_pool + 49)->next = 0;
        } else {
            shot->next = &shot_event_pool[i + 1];
        }
    }
    shot_event_active_list = 0;
    shot_event_free_list = shot_event_pool;
}
/* localdecomp:end func_L39_0066DEB0 */
