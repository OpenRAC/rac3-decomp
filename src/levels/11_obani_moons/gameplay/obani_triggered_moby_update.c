#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_0033CD20 */
extern s32 obani_triggered_moby_idle_color;
extern s32 obani_triggered_moby_blink_color;
extern u8 *damage_queue_get(u8 *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern void moby_group_set_triggered(s32, s32);
extern void moby_anim_blend(u8 *, s32, s32, s32);
extern void moby_anim_cut(u8 *, s32, s32);
extern s32 timer_tick(void *);

/* Update of a triggerable moby. A hit from class 0xD0 or 0x825 alerts its group. Once the byte
   at +0xBC is set it plays its opening animation, optionally blinks between two colors for a
   while, and returns to the idle state when that byte is cleared. */
void obani_triggered_moby_update(u8 *moby)
{
    u8 *pvars;
    u8 *damage;

    pvars = *(u8 **)(moby + 0x68);
    damage = damage_queue_get(moby, 0x10000, 0);
    if (damage != 0 && *(u8 **)(damage + 0x20) != 0) {
        s32 attacker_class = *(s16 *)(*(u8 **)(damage + 0x20) + 0xAA);
        if (attacker_class == 0xD0 || attacker_class == 0x825) {
            if (moby[0x21] != 0xFF) {
                if (*(s32 *)(pvars + 0x88) == 0) {
                    alert_group_e81e0(moby[0x21], 2);
                } else {
                    alert_group_e81e0(moby[0x21], 2);
                    moby_group_set_triggered(moby[0x21], 1);
                }
            }
        }
    }
    moby[0xA8] = 0xFF;

    switch (moby[0x20]) {
    case 0:
        *(f32 *)(pvars + 0x78) = *(f32 *)(moby + 0xF0);
        moby[0x20] = 1;
        if (moby[0x43] != 0)
            moby_anim_blend(moby, 0, 0, 0xA);
        *(s32 *)(pvars + 0x40) = 0;
        *(u16 *)(moby + 0x34) |= 0x1000;
        break;
    case 1:
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] != 0)
                moby_anim_cut(moby, 0, 0);
        }
        if (moby[0xBC] == 0)
            break;
        *(u16 *)(moby + 0x34) &= 0xEFFF;
        moby_anim_cut(moby, 1, 0);
        if (*(s32 *)(pvars + 0x70) != 0) {
            *(s32 *)(pvars + 0x74) = 8;
            moby[0x20] = 2;
            *(s32 *)(pvars + 0x84) = (*(s32 *)(pvars + 0x80) * 5 + 2) / 6;
        } else {
            *(s32 *)(moby + 0x78) = obani_triggered_moby_blink_color;
            moby[0x20] = 2;
        }
        break;
    case 2:
        if (*(s32 *)(pvars + 0x70) != 0) {
            if (timer_tick(pvars + 0x74) != 0) {
                if (*(s32 *)(moby + 0x78) == obani_triggered_moby_idle_color)
                    *(s32 *)(moby + 0x78) = obani_triggered_moby_blink_color;
                else
                    *(s32 *)(moby + 0x78) = obani_triggered_moby_idle_color;
                *(s32 *)(pvars + 0x74) = 8;
            }
            if (timer_tick(pvars + 0x84) != 0)
                moby[0xBC] = 0;
        }
        if ((moby[0x60] & 2) != 0) {
            if (moby[0x43] == 1)
                moby_anim_cut(moby, 2, 0);
        }
        if (moby[0xBC] != 0)
            break;
        if ((moby[0x60] & 2) != 0) {
            *(u16 *)(moby + 0x34) |= 0x1000;
            moby_anim_cut(moby, 3, 0);
            *(s32 *)(moby + 0x78) = obani_triggered_moby_idle_color;
            moby[0x20] = 1;
            if (*(s32 *)(pvars + 0x88) != 0) {
                if (moby[0x21] != 0xFF)
                    moby_group_set_triggered(moby[0x21], 0);
            }
        }
        break;
    }
}
/* localdecomp:end func_L11_0033CD20 */
