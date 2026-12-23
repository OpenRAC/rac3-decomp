#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "vu0.h"
void lobber_enemy_set_state(void *, s32);

typedef struct LobberStateMoby { u8 pad0[0x34]; u16 h34; u8 pad36[0xD]; u8 b43; u8 pad44[0x24]; s32 *p68; u8 pad6c[0x50]; u8 bBC; } LobberStateMoby;
typedef struct Q_003A1158 { u8 pad[0x20]; f32 f20; f32 f24; f32 f28; u8 pad2c[0xC]; s32 w38; } Q_003A1158;
typedef struct LobberStateVars { u8 pad[0x150]; f32 pad150[8]; f32 f170; f32 f174; f32 f178; s32 w188; } LobberStateVars;

/* localdecomp:start func_L03_003A1158 */
void moby_anim_blend();
void enemy_group_attack_order_release(void *);
void enemy_group_spread_angle(void *);
s32 rand_below();
void moby_set_state();

/* Enters a lobber state: sets its animation and movement speeds (state 10 also starts a random
   50-99 frame timer), then stores the state. */
void lobber_enemy_set_state(void *moby_ptr, s32 state) {
    LobberStateMoby *moby = moby_ptr;
    u8 *pvars;
    pvars = (u8 *)moby->p68;
    switch (state) {
    case 1:
    case 2:
        if (moby->b43 != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        break;
    case 3:
        moby->h34 |= 0x5000;
        break;
    case 4:
        break;
    case 5:
        enemy_group_attack_order_release(moby);
        *(s32 *)(pvars + 0x188) &= ~0x10;
        if (moby->b43 != 0) {
            moby_anim_blend(moby, 0, 0, 2);
        }
        break;
    case 6:
        { f32 *q = (f32 *)(pvars + 0x150);
        q[8] = 0.020000001f;
        q[10] = 0.20000002f;
        q[9] = 0.020000001f;
        }
        if (moby->b43 != 2) {
            moby_anim_blend(moby, 2, 0, 2);
        }
        break;
    case 7:
        enemy_group_spread_angle(moby);
        if (moby->b43 != 3) {
            moby_anim_blend(moby, 3, 0, 2);
        }
        break;
    case 8:
        if (moby->b43 != 4) {
            moby_anim_blend(moby, 4, 0, 2);
        }
        break;
    case 9:
        { f32 *q = (f32 *)(pvars + 0x150);
        q[8] = 0.0012000001f;
        ((s32 *)q)[14] |= 0x10;
        q[10] = 0.060000002f;
        q[9] = 0.0012000001f;
        }
        enemy_group_spread_angle(moby);
        if (moby->b43 != 1) {
            moby_anim_blend(moby, 1, 0, 7);
        }
        break;
    case 10:
        moby->bBC = 0xFF;
        *(s16 *)(pvars + 0x310) = rand_below(0x32) + 0x32;
        *(s32 *)(pvars + 0x304) = 0;
        break;
    case 11:
        if (moby->b43 != 5) {
            moby_anim_blend(moby, 5, 0, 2);
        }
        break;
    case 12:
        if (moby->b43 != 0) {
            moby_anim_blend(moby, 0, 0, 2);
        }
        break;
    case 13:
        if (moby->b43 != 6) {
            moby_anim_blend(moby, 6, 5, 2);
        }
        break;
    case 14:
        { f32 *q = (f32 *)(pvars + 0x150);
        q[8] = 0.00080000004f;
        ((s32 *)q)[14] |= 0x10;
        q[10] = 0.040000003f;
        q[9] = 0.00080000004f;
        }
        if (moby->b43 != 1) {
            moby_anim_blend(moby, 1, 0, 2);
        }
        break;
    }
    moby_set_state(moby, state, -1);
}
/* localdecomp:end func_L03_003A1158 */
