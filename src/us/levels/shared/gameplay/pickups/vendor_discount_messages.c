#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_004C21D0 (src/levels/shared/L01_004C21D0.c): 7 -> 6 */
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[15];
} E_004BF8A0;
typedef struct {
    u8 pad0[92];
    s32 w92;
    u8 pad96[32];
    s32 w128;
    s32 w132;
    u8 pad136[184];
    E_004BF8A0 e[1];
} G_004BF8A0;

/* localdecomp:start func_L01_004BE628 */
typedef struct {
    s32 mode;
    u8 pad4[0x34];
    s32 state;
    u8 pad3C[0x740];
    s32 active;
} Vendor_004C21D0;
typedef struct {
    s32 type;
    u8 p4[8];
    s32 val;
    u8 p10[0x90];
} PadE_004C21D0;
typedef struct {
    u8 p0[8];
    PadE_004C21D0 pad[2];
    u8 p148[0x14];
    s32 w15C;
    u8 p160[4];
    s32 w164;
    s32 w168;
} Pads_004C21D0;
extern G_004BF8A0 vendor_screen_us;
extern Pads_004C21D0 memory_card_state;
extern s32 player_bolts_us[];
extern u8 story_flags_us[];
extern u32 D_L01_001E0FE0_004BE628;
extern s32 popup_close(void);
extern s32 vendor_popup_show_us(s32);
extern s32 vendor_flags_refresh(void);
extern void skin_list(void);
extern void vendor_weapon_list(s32);
extern s32 func_00399F90(void);
extern s32 skin_available(s32);
extern void skin_unlock_forward(u32);

void vendor_discount_messages(void) {
    switch (((Vendor_004C21D0 *)&vendor_screen_us)->state) {
    case 0:
    case 1: {
        Pads_004C21D0 *p;
        if (((Vendor_004C21D0 *)&vendor_screen_us)->active) { ((Vendor_004C21D0 *)&vendor_screen_us)->state = 6; break; }
        p = &memory_card_state;
        if (p->w15C < 3 && p->w164 < 0 && p->pad[0].type == 2 && p->pad[0].val && popup_close()) {
            if (p->w164 < 0) {
                p->w168 = 0;
                p->w164 = 24;
            }
            vendor_popup_show_us(0x17F4);
            ((Vendor_004C21D0 *)&vendor_screen_us)->state = ((Vendor_004C21D0 *)&vendor_screen_us)->state == 1 ? 3 : 2;
        } else {
            if (((Vendor_004C21D0 *)&vendor_screen_us)->state == 1) vendor_popup_show_us(0x5C5);
            ((Vendor_004C21D0 *)&vendor_screen_us)->state = 6;
        }
        break;
    }
    case 2:
    case 3: {
        Vendor_004C21D0 *v;
        Pads_004C21D0 *p = &memory_card_state;
        if (p->w15C >= 3 || p->w164 >= 0 || !popup_close()) return;
        if (vendor_flags_refresh()) {
            if (((Vendor_004C21D0 *)&vendor_screen_us)->mode == 5) skin_list();
            else vendor_weapon_list(0);
        }
        v = (Vendor_004C21D0 *)&vendor_screen_us;
        if (v->state == 3) {
            if (!(player_bolts_us[18] & 0x40)) {
                vendor_popup_show_us(0x5C5);
                goto state_six;
            }
            if (v->active == 0) {
                vendor_popup_show_us(0x17F8);
                v->state = 7;
            } else {
                vendor_popup_show_us(0x17F7);
                v->state = 7;
            }
        } else {
            if (!v->active || story_flags_us[0xE2]) {
                goto state_six;
            } else if (vendor_popup_show_us(0x17F7)) {
                story_flags_us[0xE2] |= 1;
                func_00399F90();
                v->state = 7;
            } else {
                goto state_six;
            }
        }
        break;
    }
    case 4: {
        Pads_004C21D0 *p = &memory_card_state;
        if (p->w15C >= 3 || p->w164 >= 0) return;
        if (p->pad[1].type == 2 && p->pad[1].val) {
            p->w164 = 24;
            p->w168 = 1;
            vendor_popup_show_us(0x1B90);
            ((Vendor_004C21D0 *)&vendor_screen_us)->state = 5;
        } else {
            ((Vendor_004C21D0 *)&vendor_screen_us)->state = 1;
        }
        break;
    }
    case 5: {
        Pads_004C21D0 *p = &memory_card_state;
        Vendor_004C21D0 *v;
        if (p->w15C >= 3 || p->w164 >= 0 || !popup_close()) return;
        if (vendor_flags_refresh()) vendor_weapon_list(0);
        if (!(player_bolts_us[18] & 0x40)) {
            ((Vendor_004C21D0 *)&vendor_screen_us)->state = 1;
            break;
        }
        v = (Vendor_004C21D0 *)&vendor_screen_us;
        if (v->active) {
            vendor_popup_show_us(0x17F7);
            v->state = 6;
        }
        break;
    }
    case 6: break;
    case 7:
        if (skin_available(5)) goto state_six;
        else if (D_L01_001E0FE0_004BE628 < 2 && vendor_popup_show_us(0x17F9)) {
            skin_unlock_forward(5);
            goto state_six;
        }
        break;
    }
    return;
state_six:
    ((Vendor_004C21D0 *)&vendor_screen_us)->state = 6;
}
/* localdecomp:end func_L01_004BE628 */
