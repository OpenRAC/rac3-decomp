#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L19_003D3388 */
extern struct Hero hero;
extern BoltPurchaseHelpState help_slots;
extern u8 item_owned_23[];
extern s32 player_bolts[];
extern u8 *hero_moby[];
__asm__(".extern D_001D4C38, 4");
extern s32 play_time_ticks;
__asm__(".extern D_001D52FC, 4");
extern struct Pad *hero_pad;
__asm__(".extern D_L19_001DEC60, 4");
extern f32 bolt_purchase_height_limit;
__asm__(".extern D_L19_001DEC64, 4");
extern f32 bolt_purchase_range;
extern u8 *moby_array;
extern u8 bolt_purchase_anim13_message_first[];
extern u8 bolt_purchase_cross_message_first[];
extern u8 bolt_purchase_anim13_message_second[];
extern u8 bolt_purchase_cross_message_second[];
extern void moby_set_state(void *, s32, s32);
extern f32 vec3_dot(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern void help_show(s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void message_slot_release(s32, s32);
extern s32 hero_standing_on_moby_thran(struct Moby *);
extern void hud_message_show(void *, s32);

/* Update of a purchase point: while the hero stands in front of it, it offers something for
   250,000 bolts and on confirmation triggers the moby named in its pvars. It is switched off
   once item 0x23 is owned. Standing on it for 7,500 and 9,000 frames, holding the cross button
   or in animation 13, also shows extra messages. */
void bolt_purchase_point_update(struct Moby *moby) {
    vu0_v4 to_hero;
    f32 facing;
    f32 max_height;
    f32 distance;
    BoltPurchaseHelpState *help;
    u32 now;
    s32 idle_kind;

    switch (moby->state) {
    case 0:
        if (item_owned_23[0] != 0)
            moby->bangles &= ~1;
        else
            moby->bangles |= 1;
        moby->behavior = 0;
        moby->state_time = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (item_owned_23[0] != 0) {
            moby->bangles &= ~1;
            break;
        }
        if (((u8)moby->bangles ^ 1) & 1) {
            moby_set_state(moby, 3, -1);
            break;
        }
        vec_sub_ab(&to_hero, &moby->position, &hero.body_moby->position);
        facing = vec3_dot(&to_hero, hero.body_moby->matrix);
        max_height = moby->position.z + bolt_purchase_height_limit;
        distance = vec_distance_xy(&moby->position, &hero.body_moby->position);
        if (0.0f < facing && hero.body_moby->position.z <= max_height && distance < bolt_purchase_range) {
            help = &help_slots;
            if (help->unk_5C4 != 0) {
                now = (play_time_ticks * 5 + 2) / 6;
                if (help->unk_5C8 + help->unk_5C6 >= now - 2) {
                    help->unk_5C6 = help->unk_5C6 + 1;
                    if (help->unk_5C6 >= 3000) {
                        help_show(0xCD1, 0x7B);
                        help->unk_5C6 = 0;
                    }
                } else {
                    if (help->unk_5C8 < now)
                        help->unk_5C8 = now;
                    help->unk_5C6 = 0;
                }
            } else {
                help_show(0xCD1, 0x7B);
            }
            if (player_bolts[0] >= 250000) {
                if (message_slot_show(0, 0, 0xF02, 1, 0, 0, 0) != 0 && (hero_pad->pressed & 0x10)) {
                    moby_set_triggered(moby_array + (*(s32 *)moby->pvar << 8), 1);
                    moby->bangles &= ~1;
                    message_slot_release(0, 0);
                    moby_set_state(moby, 3, -1);
                    player_bolts[0] -= 250000;
                }
            } else {
                message_slot_show(0, 0, 0xF03, 1, 0, 0, 0);
            }
        }
        break;
    case 2:
        break;
    }
    if (hero_standing_on_moby_thran(moby) != 0) {
        if (hero_moby[0][0x42] == 13)
            idle_kind = 1;
        else
            idle_kind = (hero_pad->held & 0x40) ? 2 : 0;
        if (idle_kind != moby->behavior) {
            moby->behavior = idle_kind;
            moby->state_time = 0;
        } else if (idle_kind != 0) {
            moby->state_time = moby->state_time + 1;
        }
        if (moby->state_time == 7500) {
            if (moby->behavior == 1)
                hud_message_show(bolt_purchase_anim13_message_first, 100);
            else if (moby->behavior == 2)
                hud_message_show(bolt_purchase_cross_message_first, 100);
        } else if (moby->state_time == 9000) {
            if (moby->behavior == 1)
                hud_message_show(bolt_purchase_anim13_message_second, 100);
            else if (moby->behavior == 2)
                hud_message_show(bolt_purchase_cross_message_second, 100);
            moby->state_time = 0;
        }
    } else {
        moby->state_time = 0;
    }
}
/* localdecomp:end func_L19_003D3388 */
