#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066DE08 */
typedef struct S_0066DE08e {
    u8 pad0[0x28];
    s32 w28;
} S_0066DE08e;

typedef struct S_0066DE08i {
    u8 pad0[0x2C];
    u8 b2C;
} S_0066DE08i;

typedef struct S_0066DE08 {
    u8 pad0[0x10];
    S_0066DE08e *w10;
    void (*fn14)(S_0066DE08e *, s32);
    s32 w18;
} S_0066DE08;

extern s32 net_time[];
extern S_0066DE08e *D_L39_0024BF6C;
extern s32 moby_get_guber(S_0066DE08e *);

/* Once more than 260 clock units have passed since the time at +0x18, calls the reference's
   handler with 0, provided the moby has a nonzero word at +0x28, is the one in D_L39_0024BF6C,
   or its guber has the byte at +0x2C set. */
void func_L39_0066DE08(S_0066DE08 *ref) {
    S_0066DE08e *moby = ref->w10;
    S_0066DE08i *guber;
    if (moby != 0) {
        if (ref->fn14 != 0) {
            if (net_time[0] > ref->w18 + 0x104) {
                if (moby->w28 != 0 || moby == D_L39_0024BF6C) {
                    ref->fn14(moby, 0);
                } else {
                    guber = moby_get_guber(moby);
                    if (guber != 0 && guber->b2C != 0) {
                        ref->fn14(ref->w10, 0);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0066DE08 */

/* localdecomp:start func_L39_0066DEB0 */
typedef struct ShotEvent {
    u8 pad0[0x20];
    struct ShotEvent *prev;
    struct ShotEvent *next;
    s32 w28;
    s32 w2C;
    s32 w30;
    u8 pad34[0x40 - 0x34];
    s32 w40;
    s32 w44;
    s32 w48;
    s32 w4C;
    u8 pad50[0x60 - 0x50];
    s32 w60;
    u8 pad64[0x70 - 0x64];
} ShotEvent;

extern ShotEvent shot_event_pool[];
extern ShotEvent D_L39_003512F0[];
extern ShotEvent *shot_event_free_list;
extern ShotEvent *shot_event_active_list;

/* Initializes the pool of 50 shot event records: clears their state, links them into a free list
   and empties the active list. */
void shot_event_pool_init(void) {
    s32 i;
    for (i = 0; i < 50; i++) {
        ShotEvent *shot = &shot_event_pool[i];
        shot->w28 = 0;
        shot->w4C = 0;
        shot->w40 = 0;
        shot->w44 = 0;
        shot->w48 = 0;
        shot->w2C = 0;
        shot->w30 = 0;
        shot->w60 = 0;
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
