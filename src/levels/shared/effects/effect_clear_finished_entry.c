#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x28];
    s32 w28;
} S_311A18m;
typedef struct {
    u8 pad0[0x10];
    s128 q10;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    S_311A18m *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
} ExplosionDrawMoby;

/* localdecomp:start func_L01_003104B8 */
typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} EffectTimerEntry;
extern EffectTimerEntry *effect_timer_entries;
extern s32 timer_tick(void *);

/* Goes through the ten-entry table and, for each entry tagged with `key`, counts its timer down;
   an entry whose timer has run out is cleared. */
void func_L01_003104B8(s32 key) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (effect_timer_entries[i].b == key && timer_tick(&effect_timer_entries[i].c)) {
            effect_timer_entries[i].b = 0;
            effect_timer_entries[i].a = 0;
        }
    }
}
/* localdecomp:end func_L01_003104B8 */
