#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004BD618 (src/levels/shared/L01_004BD618.c). */
#include "common.h"
typedef struct {
    s32 id;
    u8 pad4[12];
    u8 b16;
    u8 b17;
    u8 pad18[2];
} VendorPriceSlot;
typedef struct {
    u8 pad0[128];
    s32 cur;
    u8 pad84[188];
    VendorPriceSlot slots[79];
    u8 pad76C[16];
    s32 unk77C;
} VendorScreenState;
typedef struct {
    u8 pad0[124];
    s32 value;
    u8 pad80[112];
} VendorPricedRow;
extern VendorScreenState vendor_screen_us[];
extern u8 item_weapon_rows_us[];
extern VendorPricedRow weapon_table_l01_us[];
extern char *hero_pad_us;
extern s32 vendor_prev_pressed_buttons_us;
extern void vendor_close(void);
/* localdecomp:start func_L01_004B9A80 */
typedef struct { s32 id; u8 b4; u8 p5[13]; u8 b18; u8 b19; } VendorButtonRow;
typedef struct { s32 a; s32 b; s32 id; s32 d; } VendorButtonItemRow;
typedef struct {
    u8 p0[0x28]; s32 f28; u8 p2C[0x24]; s32 f50; u8 p54[8]; s32 f5C; u8 p60[0xC]; s32 f6C; u8 p70[8];
    s32 f78; u8 p7C[4]; s32 cur; s32 f84; u8 f88; u8 p89[3]; s32 f8C; u8 p90[0xB0];
    union { VendorButtonRow e[1]; VendorButtonItemRow i[1]; } u;
    u8 p154[0x5EC]; s32 count; u8 p744[0x10]; s32 cost; u8 f758; u8 p759[3]; s32 f75C; s32 f760;
} M_4BD618;
typedef struct { u8 b0; u8 p1[0x37]; u16 h38; u8 p3A[0x4A]; u16 h84; u8 p86[4]; u16 h8A; u8 p8C[0x64]; } VendorButtonWeaponInfo;
__asm__(".extern D_L01_001DABE0_004B9A80, 4");
__asm__(".extern D_L01_001DAC1C, 1");
extern u32 D_L01_001E0FE0_004B9A80;
extern s32 vendor_right_hold_frames_us;
extern s32 D_L01_001E1008_004B9A80;
extern s32 D_L01_001DABE0_004B9A80;
extern s32 level_current_us;
extern s32 player_bolts_us[];
extern s32 item_ammo_us[];
extern u8 item_owned_us[];
extern s32 vendor_close_argument_us;
extern u8 vendor_followup_had_argument_us;
extern s32 vendor_price(void);
extern void func_0039FE80(s32, s32, s32);
extern void func_0038ED78(s32, s32);
extern void hud_weapon_icon_set(s32, s32);
extern void hud_weapon_ammo_text_us(s32, s32);
extern void hud_weapon_xp_update(s32);

void vendor_list_buttons_us(void) {
    s32 changed;
    s32 changed2;
    s32 r;
    s32 id;
    s32 buy;
    VendorButtonRow *e;

    if (((M_4BD618 *)vendor_screen_us)->f84 == 0 && D_L01_001E0FE0_004B9A80 < 2) {
        if ((*(s32 *)(hero_pad_us + 0x1C4) & 0x2000) ||
            ((r = vendor_right_hold_frames_us) >= 16 && r % 10 == 1)) {
            if (((M_4BD618 *)vendor_screen_us)->f6C < 57) {
                changed = 0;
                if (((M_4BD618 *)vendor_screen_us)->cur < ((M_4BD618 *)vendor_screen_us)->count - 1) {
                    ((M_4BD618 *)vendor_screen_us)->cur++;
                    changed = 1;
                }
                if (changed) {
                    if (((M_4BD618 *)vendor_screen_us)->f88) {
                        ((M_4BD618 *)vendor_screen_us)->f8C = 1;
                        D_L01_001DABE0_004B9A80 = 5;
                    }
                    ((M_4BD618 *)vendor_screen_us)->f6C += 56;
                    func_0039FE80(1, 0x11, ((M_4BD618 *)vendor_screen_us)->f28);
                    if (((M_4BD618 *)vendor_screen_us)->f78 != -1 && ((M_4BD618 *)vendor_screen_us)->f50 == 0) {
                        func_0038ED78(((M_4BD618 *)vendor_screen_us)->f78, 0);
                    }
                    ((M_4BD618 *)vendor_screen_us)->f78 = -1;
                }
            }
        }
        if ((*(s32 *)(hero_pad_us + 0x1C4) & 0x8000) ||
            ((r = D_L01_001E1008_004B9A80) >= 16 && r % 10 == 1)) {
            if (((M_4BD618 *)vendor_screen_us)->f6C >= -56) {
                changed2 = 0;
                if (((M_4BD618 *)vendor_screen_us)->cur > 0) {
                    ((M_4BD618 *)vendor_screen_us)->cur--;
                    changed2 = 1;
                }
                if (changed2) {
                    if (((M_4BD618 *)vendor_screen_us)->f88) {
                        ((M_4BD618 *)vendor_screen_us)->f8C = 1;
                    }
                    ((M_4BD618 *)vendor_screen_us)->f6C -= 56;
                    func_0039FE80(1, 0x11, ((M_4BD618 *)vendor_screen_us)->f28);
                    if (((M_4BD618 *)vendor_screen_us)->f78 != -1 && ((M_4BD618 *)vendor_screen_us)->f50 == 0) {
                        func_0038ED78(((M_4BD618 *)vendor_screen_us)->f78, 0);
                    }
                    ((M_4BD618 *)vendor_screen_us)->f78 = -1;
                }
            }
        }
        if (*(s32 *)(hero_pad_us + 0x1C4) & 0x40) {
            if ((!(vendor_prev_pressed_buttons_us & 0x40) && ((M_4BD618 *)vendor_screen_us)->f50 != 3 && ((M_4BD618 *)vendor_screen_us)->f50 != 5) ||
                ((*(s32 *)(hero_pad_us + 0x1C4) & 0x40) && !(vendor_prev_pressed_buttons_us & 0x40) &&
                 (((M_4BD618 *)vendor_screen_us)->f50 == 3 || ((M_4BD618 *)vendor_screen_us)->f50 == 5) &&
                 ((M_4BD618 *)vendor_screen_us)->u.i[((M_4BD618 *)vendor_screen_us)->cur].b != 0)) {
                if (((M_4BD618 *)vendor_screen_us)->f50 != 0) {
                    goto accept;
                }
                if (!((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].b18) {
                    if (((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].b4 == 0 &&
                        player_bolts_us[0] >= vendor_price()) {
                        goto accept;
                    }
                    if (((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].b4 == 1) {
                        buy = ((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].id;
                        if (item_ammo_us[buy] < ((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[buy]].h8A &&
                            player_bolts_us[0] >= ((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[buy]].h84) {
                            goto accept;
                        }
                    }
                }
                if (((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].b18 == 1 &&
                    ((M_4BD618 *)vendor_screen_us)->cost != 0 &&
                    player_bolts_us[0] >= ((M_4BD618 *)vendor_screen_us)->cost) {
                accept:
                    ((M_4BD618 *)vendor_screen_us)->f84 = 1;
                    if (((M_4BD618 *)vendor_screen_us)->f50 == 3 || ((M_4BD618 *)vendor_screen_us)->f50 == 5) {
                        func_0039FE80(0, 0x11, ((M_4BD618 *)vendor_screen_us)->f28);
                    }
                } else {
                    func_0039FE80(2, 0x11, ((M_4BD618 *)vendor_screen_us)->f28);
                }
            }
        }
        if (level_current_us == 3 && ((M_4BD618 *)vendor_screen_us)->f5C == 0 &&
            !((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].b18 &&
            !((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].b19) {
            e = &((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur];
            if (e->id != 0x67 && e->id != 0x16 && ((M_4BD618 *)vendor_screen_us)->f50 == 0 &&
                (*(s32 *)(hero_pad_us + 0x1C4) & 0x80)) {
                ((M_4BD618 *)vendor_screen_us)->f758 = 1;
                ((M_4BD618 *)vendor_screen_us)->f760 = e->id;
                ((M_4BD618 *)vendor_screen_us)->f75C = e->id;
                if (vendor_close_argument_us) {
                    vendor_followup_had_argument_us = 1;
                }
                vendor_close_argument_us = 0;
                vendor_close();
            }
        }
        if (*(s32 *)(hero_pad_us + 0x1C4) & 0x10) {
            vendor_close();
        }
    }
    if (((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].b4 == 1) {
        id = ((M_4BD618 *)vendor_screen_us)->u.e[((M_4BD618 *)vendor_screen_us)->cur].id;
        if (((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[id]].b0 && item_owned_us[id]) {
            hud_weapon_icon_set(((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[id]].h38, 0);
            hud_weapon_ammo_text_us(item_ammo_us[id], ((VendorButtonWeaponInfo *)weapon_table_l01_us)[item_weapon_rows_us[id]].h8A);
            hud_weapon_xp_update(id);
        }
    }
}
/* localdecomp:end func_L01_004B9A80 */
