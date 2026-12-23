#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L19_003D3388 */
typedef struct { u8 pad[0x25C0]; u8 *x25C0; } BoltPurchaseHero;
typedef struct { u8 pad[0x5C4]; u16 x5C4; u16 x5C6; u32 x5C8; } BoltPurchaseHelpState;
extern BoltPurchaseHero hero;
extern BoltPurchaseHelpState help_slots;
extern u8 item_owned_23[];
extern s32 player_bolts[];
extern u8 *hero_moby[];
__asm__(".extern D_001D4C38, 4");
extern s32 play_time_ticks;
__asm__(".extern D_001D52FC, 4");
extern u8 *hero_pad;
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
extern s32 hero_standing_on_moby_thran(u8 *);
extern void hud_message_show(void *, s32);

/* Update of a purchase point: while the hero stands in front of it, it offers something for
   250,000 bolts and on confirmation triggers the moby named in its pvars. It is switched off
   once item 0x23 is owned. Standing on it for 7,500 and 9,000 frames, holding the cross button
   or in animation 13, also shows extra messages. */
void bolt_purchase_point_update(u8 *moby) {
    vu0_v4 to_hero;
    f32 facing;
    f32 max_height;
    f32 distance;
    BoltPurchaseHelpState *help;
    u32 now;
    s32 idle_kind;

    switch (moby[0x20]) {
    case 0:
        if (item_owned_23[0] != 0)
            *(u16 *)(moby + 0x7C) &= ~1;
        else
            *(u16 *)(moby + 0x7C) |= 1;
        moby[0x95] = 0;
        *(u16 *)(moby + 0x96) = 0;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (item_owned_23[0] != 0) {
            *(u16 *)(moby + 0x7C) &= ~1;
            break;
        }
        if ((moby[0x7C] ^ 1) & 1) {
            moby_set_state(moby, 3, -1);
            break;
        }
        vec_sub_ab(&to_hero, moby + 0x10, hero.x25C0 + 0x10);
        facing = vec3_dot(&to_hero, hero.x25C0 + 0xC0);
        max_height = *(f32 *)(moby + 0x18) + bolt_purchase_height_limit;
        distance = vec_distance_xy(moby + 0x10, hero.x25C0 + 0x10);
        if (0.0f < facing && *(f32 *)(hero.x25C0 + 0x18) <= max_height && distance < bolt_purchase_range) {
            help = &help_slots;
            if (help->x5C4 != 0) {
                now = (play_time_ticks * 5 + 2) / 6;
                if (help->x5C8 + help->x5C6 >= now - 2) {
                    help->x5C6 = help->x5C6 + 1;
                    if (help->x5C6 >= 3000) {
                        help_show(0xCD1, 0x7B);
                        help->x5C6 = 0;
                    }
                } else {
                    if (help->x5C8 < now)
                        help->x5C8 = now;
                    help->x5C6 = 0;
                }
            } else {
                help_show(0xCD1, 0x7B);
            }
            if (player_bolts[0] >= 250000) {
                if (message_slot_show(0, 0, 0xF02, 1, 0, 0, 0) != 0 && (*(u32 *)(hero_pad + 0x1A4) & 0x10)) {
                    moby_set_triggered(moby_array + (**(s32 **)(moby + 0x68) << 8), 1);
                    *(u16 *)(moby + 0x7C) &= ~1;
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
            idle_kind = (*(u32 *)(hero_pad + 0x1A0) & 0x40) ? 2 : 0;
        if (idle_kind != moby[0x95]) {
            moby[0x95] = idle_kind;
            *(u16 *)(moby + 0x96) = 0;
        } else if (idle_kind != 0) {
            *(u16 *)(moby + 0x96) = *(u16 *)(moby + 0x96) + 1;
        }
        if (*(u16 *)(moby + 0x96) == 7500) {
            if (moby[0x95] == 1)
                hud_message_show(bolt_purchase_anim13_message_first, 100);
            else if (moby[0x95] == 2)
                hud_message_show(bolt_purchase_cross_message_first, 100);
        } else if (*(u16 *)(moby + 0x96) == 9000) {
            if (moby[0x95] == 1)
                hud_message_show(bolt_purchase_anim13_message_second, 100);
            else if (moby[0x95] == 2)
                hud_message_show(bolt_purchase_cross_message_second, 100);
            *(u16 *)(moby + 0x96) = 0;
        }
    } else {
        *(u16 *)(moby + 0x96) = 0;
    }
}
/* localdecomp:end func_L19_003D3388 */
