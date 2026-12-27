#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "pvars/obani_moons.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L11_0033C080 */
extern s32 obani_triggered_moby_idle_color_us;
extern s32 obani_triggered_moby_blink_color_us;
extern u8 *damage_queue_get(struct Moby *, s32, s32);
extern void alert_group_e81e0(s32, s32);
extern void moby_group_set_triggered(s32, s32);
extern void moby_anim_blend_us(struct Moby *, s32, s32, s32);
extern void moby_anim_cut_us(struct Moby *, s32, s32);
extern s32 timer_tick_us(void *);


/*
 * Steps a moby with three states: it notifies an alert group when a target of class 0xD0 or 0x825
 * is found, cuts or blends its animations as they end, and toggles flag 0xBC and a timer swapping
 * a value.
 */
void obani_triggered_moby_update_us(struct Moby *a0)
{
    struct ObaniTriggeredMobyVars *s1;
    ObaniTriggeredMobyUpdateDamage *p;

    s1 = a0->pvar;
    p = damage_queue_get(a0, 0x10000, 0);
    if (p != 0 && p->unk_20 != 0) {
        s32 h = ((struct Moby *)p->unk_20)->oclass;
        if (h == 0xD0 || h == 0x825) {
            if (a0->group != 0xFF) {
                if (s1->unk_88 == 0) {
                    alert_group_e81e0(a0->group, 2);
                } else {
                    alert_group_e81e0(a0->group, 2);
                    moby_group_set_triggered(a0->group, 1);
                }
            }
        }
    }
    a0->hit = 0xFF;

    switch (a0->state) {
    case 0:
        s1->rotation_x = a0->rotation.x;
        a0->state = 1;
        if (a0->cur_seq != 0)
            moby_anim_blend_us(a0, 0, 0, 0xC);
        s1->unk_40 = 0;
        a0->mode_flags |= 0x1000;
        break;
    case 1:
        if ((a0->anim_flags & 2) != 0) {
            if (a0->cur_seq != 0)
                moby_anim_cut_us(a0, 0, 0);
        }
        if (a0->class_byte == 0)
            break;
        a0->mode_flags &= 0xEFFF;
        moby_anim_cut_us(a0, 1, 0);
        if (s1->unk_70 != 0) {
            s1->timer_74 = 10;
            a0->state = 2;
            s1->timer_84 = s1->unk_80;
        } else {
            a0->glow_color = obani_triggered_moby_blink_color_us;
            a0->state = 2;
        }
        break;
    case 2:
        if (s1->unk_70 != 0) {
            if (timer_tick_us(&s1->timer_74) != 0) {
                if (a0->glow_color == obani_triggered_moby_idle_color_us)
                    a0->glow_color = obani_triggered_moby_blink_color_us;
                else
                    a0->glow_color = obani_triggered_moby_idle_color_us;
                s1->timer_74 = 10;
            }
            if (timer_tick_us(&s1->timer_84) != 0)
                a0->class_byte = 0;
        }
        if ((a0->anim_flags & 2) != 0) {
            if (a0->cur_seq == 1)
                moby_anim_cut_us(a0, 2, 0);
        }
        if (a0->class_byte != 0)
            break;
        if ((a0->anim_flags & 2) != 0) {
            a0->mode_flags |= 0x1000;
            moby_anim_cut_us(a0, 3, 0);
            a0->glow_color = obani_triggered_moby_idle_color_us;
            a0->state = 1;
            if (s1->unk_88 != 0) {
                if (a0->group != 0xFF)
                    moby_group_set_triggered(a0->group, 0);
            }
        }
        break;
    }
}
/* localdecomp:end func_L11_0033C080 */
