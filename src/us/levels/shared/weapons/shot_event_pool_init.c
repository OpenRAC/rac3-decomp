#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0066B500 */

typedef struct S_0066DE08i {
    u8 pad0[0x2C];
    u8 unk_2C;
} S_0066DE08i;

typedef struct S_0066DE08 {
    u8 pad0[0x10];
    ShotEventPoolInitView *unk_10;
    void (*fn14)(ShotEventPoolInitView *, s32);
    s32 unk_18;
} S_0066DE08;

extern s32 net_time_us[];
extern ShotEventPoolInitView *D_L39_0024C06C;
extern S_0066DE08i *moby_get_guber(ShotEventPoolInitView *);

/* Calls the entry's callback with its target object once more than 0x104 ticks have passed since
 * its stored time, when the target is valid or its own slot is still in use. */
void shot_event_expire_check_us(S_0066DE08 *a0) {
    ShotEventPoolInitView *e = a0->unk_10;
    S_0066DE08i *i;
    if (e != 0) {
        if (a0->fn14 != 0) {
            if (net_time_us[0] > a0->unk_18 + 0x104) {
                if (e->unk_28 != 0 || e == D_L39_0024C06C) {
                    a0->fn14(e, 0);
                } else {
                    i = moby_get_guber(e);
                    if (i != 0 && i->unk_2C != 0) {
                        a0->fn14(a0->unk_10, 0);
                    }
                }
            }
        }
    }
}
/* localdecomp:end func_L39_0066B500 */
