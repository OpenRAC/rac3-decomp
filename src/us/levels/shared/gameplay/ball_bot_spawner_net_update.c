#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_003D9530 (src/levels/shared/L40_003D88A8.c): 8 -> 10 */
extern void moby_sounds_stop_mp(void *, s32);
extern void ball_bot_spawner_net_update_us(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_guber_destroy_us(void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void *team_code_table_us[];

/* localdecomp:start func_L40_003D9328 */
typedef struct { u8 pad[0x88]; s32 a[1]; } S_003D9530;
extern void *team_code_table_us[];
extern void ball_bot_spawner_tick(u8 *, u8 *, s32);
extern void moby_guber_destroy_us(void *);
extern void net_msg_send_destroy_us(s32);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void func_003BE4F0(void *, s32, s32, s32);
extern s32 enemy_knockback_update(void *, void *);

/* Updates a networked moby: copies a value into its net record, runs `ball_bot_spawner_tick`, and on a
 * flag value 2 cleans up and enters state 0x25; otherwise switches animations by state (2, 1, 3)
 * and returns to state 1 when they finish. */
void ball_bot_spawner_net_update_us(u8 *a0) {
    u8 *r;
    u8 *m;
    s32 v;

    r = *(u8 **)(a0 + 0x68);
    m = *(u8 **)(a0 + 0x90);
    v = *(s32 *)m;
    *(s32 *)(m + 0x18) = ((S_003D9530 *)team_code_table_us[0])->a[*(s32 *)(r + 0x1A0)];
    ball_bot_spawner_tick(a0, r, v);
    if (r[0x3E] == 2) {
        moby_guber_destroy_us(a0);
        net_msg_send_destroy_us(v);
        *(s32 *)(a0 + 0x98) = 0;
        *(u16 *)(a0 + 0x34) = (*(u16 *)(a0 + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop_mp(a0, 1);
        moby_set_state(a0, 0x25, -1);
    }
    switch (a0[0x20]) {
    case 2:
        if (moby_state_entered(a0) != 0 && a0[0x43] != 2) {
            func_003BE4F0(a0, 2, 0, 10);
        }
        if (a0[0x60] & 2) {
            moby_set_state(a0, 1, -1);
        }
        break;
    case 1:
        if (moby_state_entered(a0) != 0 && a0[0x43] != 0) {
            func_003BE4F0(a0, 0, 0, 10);
        }
        break;
    case 3:
        if (moby_state_entered(a0) != 0 && a0[0x43] != 3) {
            func_003BE4F0(a0, 3, 0, 10);
        }
        if (enemy_knockback_update(a0, r + 0xE0) & 2) {
            moby_set_state(a0, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L40_003D9328 */
