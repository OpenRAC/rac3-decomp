#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L11_0033CD20 */
extern s32 obani_triggered_moby_idle_color;
extern s32 obani_triggered_moby_blink_color;
extern u8 *damage_queue_get(struct Moby *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern void moby_group_set_triggered(s32, s32);
extern void moby_anim_blend(struct Moby *, s32, s32, s32);
extern void moby_anim_cut(struct Moby *, s32, s32);
extern s32 timer_tick(void *);


/*
 * Update of a triggerable moby. A hit from class 0xD0 or 0x825 alerts its group. Once the byte is
 * set it plays its opening animation, optionally blinks between two colors for a while, and
 * returns to the idle state when that byte is cleared.
 */
void obani_triggered_moby_update(struct Moby *moby)
{
    struct ObaniTriggeredMobyVars *pvars;
    ObaniTriggeredMobyUpdateDamage *damage;

    pvars = moby->pvar;
    damage = damage_queue_get(moby, 0x10000, 0);
    if (damage != 0 && damage->unk_20 != 0) {
        s32 attacker_class = ((struct Moby *)damage->unk_20)->oclass;
        if (attacker_class == 0xD0 || attacker_class == 0x825) {
            if (moby->group != 0xFF) {
                if (pvars->unk_88 == 0) {
                    alert_group_e81e0(moby->group, 2);
                } else {
                    alert_group_e81e0(moby->group, 2);
                    moby_group_set_triggered(moby->group, 1);
                }
            }
        }
    }
    moby->hit = 0xFF;

    switch (moby->state) {
    case 0:
        pvars->rotation_x = moby->rotation.x;
        moby->state = 1;
        if (moby->cur_seq != 0)
            moby_anim_blend(moby, 0, 0, 0xA);
        pvars->unk_40 = 0;
        moby->mode_flags |= 0x1000;
        break;
    case 1:
        if ((moby->anim_flags & 2) != 0) {
            if (moby->cur_seq != 0)
                moby_anim_cut(moby, 0, 0);
        }
        if (moby->class_byte == 0)
            break;
        moby->mode_flags &= 0xEFFF;
        moby_anim_cut(moby, 1, 0);
        if (pvars->unk_70 != 0) {
            pvars->timer_74 = 8;
            moby->state = 2;
            pvars->timer_84 = (pvars->unk_80 * 5 + 2) / 6;
        } else {
            moby->glow_color = obani_triggered_moby_blink_color;
            moby->state = 2;
        }
        break;
    case 2:
        if (pvars->unk_70 != 0) {
            if (timer_tick(&pvars->timer_74) != 0) {
                if (moby->glow_color == obani_triggered_moby_idle_color)
                    moby->glow_color = obani_triggered_moby_blink_color;
                else
                    moby->glow_color = obani_triggered_moby_idle_color;
                pvars->timer_74 = 8;
            }
            if (timer_tick(&pvars->timer_84) != 0)
                moby->class_byte = 0;
        }
        if ((moby->anim_flags & 2) != 0) {
            if (moby->cur_seq == 1)
                moby_anim_cut(moby, 2, 0);
        }
        if (moby->class_byte != 0)
            break;
        if ((moby->anim_flags & 2) != 0) {
            moby->mode_flags |= 0x1000;
            moby_anim_cut(moby, 3, 0);
            moby->glow_color = obani_triggered_moby_idle_color;
            moby->state = 1;
            if (pvars->unk_88 != 0) {
                if (moby->group != 0xFF)
                    moby_group_set_triggered(moby->group, 0);
            }
        }
        break;
    }
}
/* localdecomp:end func_L11_0033CD20 */
