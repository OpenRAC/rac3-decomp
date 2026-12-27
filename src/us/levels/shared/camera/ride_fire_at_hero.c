#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_camera_records.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/hero.h"


/* localdecomp:start func_L01_003D1068 */
extern s32 hero_moby __attribute__((section(".data")));
typedef struct {
    u8 pad0[0x30];
    f32 t;              /* 0x30 */
    u8 pad1[4];         /* 0x34 */
    s32 sel;            /* 0x38 */
    u8 pad2[0xB4];      /* 0x3C */
    f32 times[4];       /* 0xF0 */
    s32 values[4];      /* 0x100 */
} RideHeroShotVars;

/* While progress lies between the first and last keys (or the timer is still running), fires at
   the hero and sets the delay to the next shot, interpolated from the four progress/interval
   keys. */
void ride_fire_at_hero_us(void *obj, struct RideFireRecord *sv) {
    RideHeroShotVars *s = sv;
    extern s32 timer_tick_us(s32 *);
    s32 i;

    if (s->sel == 0) {
        if (s->t < s->times[0]) return;
        if (s->times[3] < s->t) return;
    } else if (!timer_tick_us(&s->sel)) {
        return;
    }
    ride_fire_shot_us(obj, s, hero_moby);
    for (i = 1; i < 4; i++) {
        if (s->t < s->times[i]) {
            f32 lower = s->times[i - 1];
            s32 base = s->values[i - 1];
            s32 delta = s->values[i] - base;
            s32 value = (s32)((f32)delta * ((s->t - lower) / (s->times[i] - lower))) + base;
            s->sel = (value);
            break;
        }
    }
}
/* localdecomp:end func_L01_003D1068 */
