#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005DB1A8 (src/levels/shared/L39_005DA870.c): 100 -> 120 */
extern void func_003E82F8_005D8C00(s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_colour(s32, s32);

/* localdecomp:start func_L39_005D8C00 */
typedef struct {
    u8 pad0[0x12];
    u16 h12;
    u8 pad14[0x6C];
} MpHudIconWeapon;
extern MpHudIconWeapon mp_weapon_table_us[];
extern s32 D_001D7F90_sda[2];
extern void func_003E82F8_005D8C00(s32);
extern s32 gui_element_set_visible(s32, s32);
extern void gui_element_set_sprite(s32, s32);
extern void gui_element_set_colour(s32, s32);

/* Builds a HUD row of up to 9 icons from a list of 16 entries (nonzero entries kept, value 2 shown
 * red, others blue), shows or hides 17 widgets to centre them, and starts a 120-frame timer for
 * slot a1. */
void mp_hud_weapon_icon_row_show_us(s32 *a0, s32 a1)
{
    s32 vals[9];
    u8 flags[9];
    s32 n = 0;
    s32 i;
    s32 m;
    s32 k;
    s32 j;
    s32 start;
    s32 end;
    MpHudIconWeapon *e = mp_weapon_table_us;

    for (m = 0; m < 16 && n < 9; m++) {
        if (a0[m] != 0) {
            vals[n] = e[m].h12;
            flags[n] = a0[m] == 2;
            n++;
        }
    }
    if (n != 0) {
        func_003E82F8_005D8C00(a1);
        for (i = 0; i <= 16; i++)
            gui_element_set_visible(0x2001B + i, 0);
        gui_element_set_visible(0x20019, n & 1);
        gui_element_set_visible(0x2001A, (n ^ 1) & 1);
        start = 9 - n;
        end = n + 7;
        k = start;
        for (; k <= end; k += 2) {
            gui_element_set_visible(0x2001B + k, 1);
            j = (k - start) >> 1;
            gui_element_set_sprite(0x2001B + k, vals[j]);
            if (flags[j])
                gui_element_set_colour(0x2001B + k, 0x70D04040);
            else
                gui_element_set_colour(0x2001B + k, 0x706EC8FF);
        }
        D_001D7F90_sda[a1] = 120;
    }
}
/* localdecomp:end func_L39_005D8C00 */
