#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L01_004BE628 */
extern struct VendorScreen vendor_screen_us;
extern Pads memory_card_state;
extern s32 player_bolts_us[];
extern u8 story_flags_us[];
extern u32 D_L01_001E0FE0_004BE628;
extern s32 popup_close(void);
extern s32 vendor_popup_show_us(s32);
extern s32 vendor_flags_refresh(void);
extern void skin_list(void);
extern void vendor_weapon_list(s32);
extern s32 objectives_refresh_all_us(void);
extern s32 skin_available(s32);
extern void skin_unlock_forward(u32);

/* Runs the ordinary weapon vendor's message sequence: checks the memory cards, probably for an
   earlier game's save, applies the vendor bonus and shows whether the discount applies, using the
   popup box. */
void vendor_discount_messages_us(void) {
    switch (((struct VendorScreen *)&vendor_screen_us)->state) {
    case 0:
    case 1: {
        Pads *p;
        if (((struct VendorScreen *)&vendor_screen_us)->unk_77C) { ((struct VendorScreen *)&vendor_screen_us)->state = 6; break; }
        p = &memory_card_state;
        if (p->unk_15C < 3 && p->unk_164 < 0 && ASIA_OR(p->pad[0].type == 2, p->pad[0].type == 2 && p->pad[0].val) && popup_close()) {
            if (p->unk_164 < 0) {
                p->unk_168 = 0;
                p->unk_164 = 24;
            }
            vendor_popup_show_us(0x17F4);
            ((struct VendorScreen *)&vendor_screen_us)->state = ((struct VendorScreen *)&vendor_screen_us)->state == 1 ? 3 : 2;
        } else {
            if (((struct VendorScreen *)&vendor_screen_us)->state == 1) vendor_popup_show_us(0x5C5);
            ((struct VendorScreen *)&vendor_screen_us)->state = 6;
        }
        break;
    }
    case 2:
    case 3: {
        struct VendorScreen *v;
        Pads *p = &memory_card_state;
        if (p->unk_15C >= 3 || p->unk_164 >= 0 || !popup_close()) return;
        if (vendor_flags_refresh()) {
            if (((struct VendorScreen *)&vendor_screen_us)->type == 5) skin_list();
            else vendor_weapon_list(0);
        }
        v = (struct VendorScreen *)&vendor_screen_us;
        if (v->state == 3) {
            if (!(player_bolts_us[18] & 0x40)) {
                vendor_popup_show_us(0x5C5);
                goto state_six;
            }
            if (v->unk_77C == 0) {
                vendor_popup_show_us(0x17F8);
                v->state = 7;
            } else {
                vendor_popup_show_us(0x17F7);
                v->state = 7;
            }
        } else {
            if (!v->unk_77C || story_flags_us[0xE2]) {
                goto state_six;
            } else if (vendor_popup_show_us(0x17F7)) {
                story_flags_us[0xE2] |= 1;
                objectives_refresh_all_us();
                v->state = 7;
            } else {
                goto state_six;
            }
        }
        break;
    }
    case 4: {
        Pads *p = &memory_card_state;
        if (p->unk_15C >= 3 || p->unk_164 >= 0) return;
        if (ASIA_OR(p->pad[1].type == 2, p->pad[1].type == 2 && p->pad[1].val)) {
            p->unk_164 = 24;
            p->unk_168 = 1;
            vendor_popup_show_us(0x1B90);
            ((struct VendorScreen *)&vendor_screen_us)->state = 5;
        } else {
            ((struct VendorScreen *)&vendor_screen_us)->state = 1;
        }
        break;
    }
    case 5: {
        Pads *p = &memory_card_state;
        struct VendorScreen *v;
        if (p->unk_15C >= 3 || p->unk_164 >= 0 || !popup_close()) return;
        if (vendor_flags_refresh()) vendor_weapon_list(0);
        if (!(player_bolts_us[18] & 0x40)) {
            ((struct VendorScreen *)&vendor_screen_us)->state = 1;
            break;
        }
        v = (struct VendorScreen *)&vendor_screen_us;
#ifdef VERSION_ASIA
        if (v->unk_77C == 0) {
            vendor_popup_show_us(0x17F8);
            v->state = 7;
        } else {
            vendor_popup_show_us(0x17F7);
            v->state = 7;
        }
#else
        if (v->unk_77C) {
            vendor_popup_show_us(0x17F7);
            v->state = 6;
        }
#endif
        break;
    }
    case 6: break;
    case 7:
        if (skin_available(5)) goto state_six;
        else if (D_L01_001E0FE0_004BE628 < 2 && vendor_popup_show_us(0x17F9)) {
            skin_unlock_forward(5);
#ifdef VERSION_ASIA
            vendor_weapon_list(0);
#endif
            goto state_six;
        }
        break;
    }
    return;
state_six:
    ((struct VendorScreen *)&vendor_screen_us)->state = 6;
}
/* localdecomp:end func_L01_004BE628 */
