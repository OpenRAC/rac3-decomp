#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_0052B740 */
typedef struct { u8 pad0[0x170]; s32 w170; u8 pad174[0x604 - 0x174]; s32 w604; u8 pad608[0x638 - 0x608]; s16 h638; } MatchClockNetState;
typedef struct { u8 pad0[0x20]; u8 b20; u8 pad21[0xF]; u8 b30; u8 pad31[0x37]; u8 *p68; } MatchControllerMoby;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; u8 pad10[0x10]; s32 f20; } MatchClockRules;
typedef struct { s32 f0; u8 pad4[0x214]; } MatchStateClock;
extern MatchClockNetState mp_network_state_us;
extern MatchStateClock D_L39_00352A40;
extern MatchClockRules mp_match_rules_us __attribute__((section(".sdata")));
extern void mp_match_state_init_us(s32, void *, s32, void *);
extern void mp_l39_match_update(void);

void mp_match_controller_update_us(MatchControllerMoby *o) {
    s32 v;
    s32 a;
    MatchClockNetState *g = &mp_network_state_us;

    if (g->h638 != 0) {
        D_L39_00352A40.f0 = -1;
    }
    if (o->b20 == 0) {
        if (g->w170 == 0) {
            v = (g->w604 & 7) * 300000;
        } else {
            v = mp_match_rules_us.f8 * 60000;
        }
        a = -1;
        if (v != 0) {
            a = v;
        }
        mp_match_state_init_us(a, o->p68, (s32)(o->p68 + 0x1B0), o->p68 + 0x200);
        o->b20 = 1;
        o->b30 = 0xFF;
    } else {
        mp_l39_match_update();
    }
}
/* localdecomp:end func_L39_0052B740 */
