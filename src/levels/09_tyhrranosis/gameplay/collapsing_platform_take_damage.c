#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L09_003E91B8 */
void moby_colour_pulse_update(void *, void *);
u8 *damage_queue_get(u8 *, s32, s32);
void moby_hit_flash_start_front(void *, void *);
void moby_set_state(s32, s32, s32);

/* Takes a pending hit on a collapsing platform. Only shots (class 0x1C0C) do damage; when health
   runs out the platform starts to collapse (state 3). */
void collapsing_platform_take_damage(u8 *moby) {
    u8 *pvars;
    u8 *hit;

    if (moby[0x20] == 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    moby_colour_pulse_update(moby, pvars + 0x30);
    hit = damage_queue_get(moby, 0x80000, 0);
    if (hit != 0) {
        if (*(s16 *)(*(u8 **)(hit + 0x20) + 0xAA) == 0x1C0C) {
            f32 damage = *(f32 *)(hit + 0x2C);
            pvars[0x37] = 0xFF;
            *(s16 *)(pvars + 0x64) = (s32)*(u16 *)(pvars + 0x64) - (s32)damage;
            moby_hit_flash_start_front(moby, pvars + 0x30);
            if (*(s16 *)(pvars + 0x64) <= 0) {
                if (moby[0x20] != 3) {
                    if (moby[0x20] != 4) {
                        moby_set_state((s32)moby, 3, -1);
                    }
                }
            }
            moby[0xA8] = 0xFF;
            return;
        }
    }
    moby[0xA8] = 0xFF;
}
/* localdecomp:end func_L09_003E91B8 */

/* localdecomp:start func_L09_003E9298 */
void moby_set_state(s32, s32, s32);
/* Arms a collapsing platform: stores the delay in frames (-1 gives the default 125) and moves it
   to state 2. */
void collapsing_platform_trigger(void *moby, s32 delay) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    if (delay != -1) {
        *(s32 *)((u8 *)pvars + 0x70) = delay;
    } else {
        *(s32 *)((u8 *)pvars + 0x70) = 0x7D;
    }
    moby_set_state((s32) moby, 2, -1);
}
/* localdecomp:end func_L09_003E9298 */
