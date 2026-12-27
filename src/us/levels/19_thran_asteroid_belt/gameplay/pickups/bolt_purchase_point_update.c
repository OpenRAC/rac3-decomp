#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/thran_asteroid_belt_records.h"

#include "vu0.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L19_003D10C0 */
extern struct Hero hero_us;
extern BoltPurchaseHelpState help_slots_us;
extern u8 gadget_pickup_item_owned_us[];
extern s32 player_bolts_us[];
extern u8 *hero_moby[];
__asm__(".extern D_001D4C38, 4");
extern s32 play_time_ticks_us;
__asm__(".extern D_001D52FC, 4");
extern struct Pad *hero_pad_us;
__asm__(".extern D_L19_001DECA0, 4");
extern f32 bolt_purchase_height_limit_us;
__asm__(".extern D_L19_001DECA4, 4");
extern f32 bolt_purchase_range_us;
extern u8 *D_L19_001DF71C_003D10C0;
extern u8 bolt_purchase_anim13_message_first_us[];
extern u8 bolt_purchase_cross_message_first_us[];
extern u8 bolt_purchase_anim13_message_second_us[];
extern u8 bolt_purchase_cross_message_second_us[];
extern void moby_set_state(void *, s32, s32);
extern f32 vec3_dot_us(void *, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void help_show(s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void message_slot_release(s32, s32);
extern s32 hero_standing_on_moby_thran(struct BoltPurchasePointRecord *);
extern void hud_message_show(void *, s32);

/* Per-frame update of a purchasable object: when the hero is close and in front, shows a help text
 * (`help_show`) and, if the global counter `player_bolts_us` is at least 250000 and a prompt is
 * confirmed, deducts 250000 and changes state; also times a hint message after 9000 and 10800
 * frames. */
void bolt_purchase_point_update_us(struct BoltPurchasePointRecord *obj) {
    vu0_v4 d;
    f32 dot;
    f32 top;
    f32 dist;
    BoltPurchaseHelpState *g;
    u32 n;
    s32 s;

    switch (obj->state) {
    case 0:
        if (gadget_pickup_item_owned_us[0] != 0)
            obj->bangles &= ~1;
        else
            obj->bangles |= 1;
        obj->behavior = 0;
        obj->state_time = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (gadget_pickup_item_owned_us[0] != 0) {
            obj->bangles &= ~1;
            break;
        }
        if (((u8)obj->bangles ^ 1) & 1) {
            moby_set_state(obj, 3, -1);
            break;
        }
        vec_sub_ab(&d, &obj->unk_10, &hero_us.body_moby->position);
        dot = vec3_dot_us(&d, hero_us.body_moby->matrix);
        top = obj->unk_10.z + bolt_purchase_height_limit_us;
        dist = vec_distance_xy_us(&obj->unk_10, &hero_us.body_moby->position);
        if (0.0f < dot && hero_us.body_moby->position.z <= top && dist < bolt_purchase_range_us) {
            g = &help_slots_us;
            if (g->unk_5C4 != 0) {
                u32 sum = g->unk_5C8 + g->unk_5C6;
                n = play_time_ticks_us;
                if (sum >= n - 2) {
                    g->unk_5C6 = g->unk_5C6 + 1;
                    if (g->unk_5C6 >= 3600) {
                        help_show(0xCD1, 0x7B);
                        g->unk_5C6 = 0;
                    }
                } else {
                    if (g->unk_5C8 < n)
                        g->unk_5C8 = n;
                    g->unk_5C6 = 0;
                }
            } else {
                help_show(0xCD1, 0x7B);
            }
            if (player_bolts_us[0] >= 250000) {
                if (message_slot_show(0, 0, 0xF02, 1, 0, 0, 0) != 0 && (hero_pad_us->pressed & 0x10)) {
                    moby_set_triggered(D_L19_001DF71C_003D10C0 + (**(s32 **)&obj->pvar << 8), 1);
                    obj->bangles &= ~1;
                    message_slot_release(0, 0);
                    moby_set_state(obj, 3, -1);
                    player_bolts_us[0] -= 250000;
                }
            } else {
                message_slot_show(0, 0, 0xF03, 1, 0, 0, 0);
            }
        }
        break;
    case 2:
        break;
    }
    if (hero_standing_on_moby_thran(obj) != 0) {
        if (hero_moby[0][0x42] == 13)
            s = 1;
        else
            s = (hero_pad_us->held & 0x40) ? 2 : 0;
        if (s != obj->behavior) {
            obj->behavior = s;
            obj->state_time = 0;
        } else if (s != 0) {
            obj->state_time = obj->state_time + 1;
        }
        if (obj->state_time == 9000) {
            if (obj->behavior == 1)
                hud_message_show(bolt_purchase_anim13_message_first_us, 120);
            else if (obj->behavior == 2)
                hud_message_show(bolt_purchase_cross_message_first_us, 120);
        } else if (obj->state_time == 10800) {
            if (obj->behavior == 1)
                hud_message_show(bolt_purchase_anim13_message_second_us, 120);
            else if (obj->behavior == 2)
                hud_message_show(bolt_purchase_cross_message_second_us, 120);
            obj->state_time = 0;
        }
    } else {
        obj->state_time = 0;
    }
}
/* localdecomp:end func_L19_003D10C0 */
