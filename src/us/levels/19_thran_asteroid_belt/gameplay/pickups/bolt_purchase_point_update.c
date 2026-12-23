#include "common.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L19_003D3388 (src/levels/19_thran_asteroid_belt/L19_003D3388.c) */
#include "vu0.h"

/* localdecomp:start func_L19_003D10C0 */
typedef struct { u8 pad[0x25C0]; u8 *x25C0; } BoltPurchaseHero;
typedef struct { u8 pad[0x5C4]; u16 x5C4; u16 x5C6; u32 x5C8; } BoltPurchaseHelpState;
extern BoltPurchaseHero hero_us;
extern BoltPurchaseHelpState help_slots_us;
extern u8 gadget_pickup_item_owned_us[];
extern s32 player_bolts_us[];
extern u8 *hero_moby[];
__asm__(".extern D_001D4C38, 4");
extern s32 play_time_ticks_us;
__asm__(".extern D_001D52FC, 4");
extern u8 *hero_pad_us;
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
extern f32 func_00388730(void *, void *);
extern f32 func_00388800(void *, void *);
extern void help_show(s32, s32);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_triggered(void *, s32);
extern void message_slot_release(s32, s32);
extern s32 hero_standing_on_moby_thran(u8 *);
extern void hud_message_show(void *, s32);

/* Per-frame update of a purchasable object: when the hero is close and in front, shows a help text
 * (`help_show`) and, if the global counter `player_bolts_us` is at least 250000 and a prompt is
 * confirmed, deducts 250000 and changes state; also times a hint message after 9000 and 10800
 * frames. */
void bolt_purchase_point_update_us(u8 *obj) {
    vu0_v4 d;
    f32 dot;
    f32 top;
    f32 dist;
    BoltPurchaseHelpState *g;
    u32 n;
    s32 s;

    switch (obj[0x20]) {
    case 0:
        if (gadget_pickup_item_owned_us[0] != 0)
            *(u16 *)(obj + 0x7C) &= ~1;
        else
            *(u16 *)(obj + 0x7C) |= 1;
        obj[0x95] = 0;
        *(u16 *)(obj + 0x96) = 0;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (gadget_pickup_item_owned_us[0] != 0) {
            *(u16 *)(obj + 0x7C) &= ~1;
            break;
        }
        if ((obj[0x7C] ^ 1) & 1) {
            moby_set_state(obj, 3, -1);
            break;
        }
        vec_sub_ab(&d, obj + 0x10, hero_us.x25C0 + 0x10);
        dot = func_00388730(&d, hero_us.x25C0 + 0xC0);
        top = *(f32 *)(obj + 0x18) + bolt_purchase_height_limit_us;
        dist = func_00388800(obj + 0x10, hero_us.x25C0 + 0x10);
        if (0.0f < dot && *(f32 *)(hero_us.x25C0 + 0x18) <= top && dist < bolt_purchase_range_us) {
            g = &help_slots_us;
            if (g->x5C4 != 0) {
                u32 sum = g->x5C8 + g->x5C6;
                n = play_time_ticks_us;
                if (sum >= n - 2) {
                    g->x5C6 = g->x5C6 + 1;
                    if (g->x5C6 >= 3600) {
                        help_show(0xCD1, 0x7B);
                        g->x5C6 = 0;
                    }
                } else {
                    if (g->x5C8 < n)
                        g->x5C8 = n;
                    g->x5C6 = 0;
                }
            } else {
                help_show(0xCD1, 0x7B);
            }
            if (player_bolts_us[0] >= 250000) {
                if (message_slot_show(0, 0, 0xF02, 1, 0, 0, 0) != 0 && (*(u32 *)(hero_pad_us + 0x1A4) & 0x10)) {
                    moby_set_triggered(D_L19_001DF71C_003D10C0 + (**(s32 **)(obj + 0x68) << 8), 1);
                    *(u16 *)(obj + 0x7C) &= ~1;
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
            s = (*(u32 *)(hero_pad_us + 0x1A0) & 0x40) ? 2 : 0;
        if (s != obj[0x95]) {
            obj[0x95] = s;
            *(u16 *)(obj + 0x96) = 0;
        } else if (s != 0) {
            *(u16 *)(obj + 0x96) = *(u16 *)(obj + 0x96) + 1;
        }
        if (*(u16 *)(obj + 0x96) == 9000) {
            if (obj[0x95] == 1)
                hud_message_show(bolt_purchase_anim13_message_first_us, 120);
            else if (obj[0x95] == 2)
                hud_message_show(bolt_purchase_cross_message_first_us, 120);
        } else if (*(u16 *)(obj + 0x96) == 10800) {
            if (obj[0x95] == 1)
                hud_message_show(bolt_purchase_anim13_message_second_us, 120);
            else if (obj[0x95] == 2)
                hud_message_show(bolt_purchase_cross_message_second_us, 120);
            *(u16 *)(obj + 0x96) = 0;
        }
    } else {
        *(u16 *)(obj + 0x96) = 0;
    }
}
/* localdecomp:end func_L19_003D10C0 */
