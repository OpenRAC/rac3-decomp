#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* declared by functions of L39_005DA870.c, which this file was cut from */
extern void gui_context_select(s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_colour(s32, s32);

/* localdecomp:start func_L39_005DADF8 */
extern unsigned char mp_hud_morph_meter_active[8];
extern int mp_hud_morph_meter_fraction[2];
extern unsigned char D_L39_00243668[8];
extern int mp_hud_ammo_latched_count[2];
extern int mp_hud_ammo_latched_max[2];
extern char mp_hud_ammo_strings[][24];
extern char mp_hud_ammo_empty_format[];
extern char mp_hud_ammo_format[];
extern int mp_sprintf(char *, char *, ...);

/* Formats a pair of numbers (probably a count and its maximum, such as ammo) into player
   `player`'s HUD counter string, using a different format when both are 0. */
void mp_hud_ammo_counter_set(int value, int max_value, int player)
{
    if (mp_hud_morph_meter_active[player])
        mp_hud_morph_meter_fraction[player] = 0;
    mp_hud_morph_meter_active[player] = 0;
    if (D_L39_00243668[player]) {
        mp_hud_ammo_latched_count[player] = value;
        mp_hud_ammo_latched_max[player] = max_value;
    }
    if (value == 0 && max_value == 0)
        mp_sprintf(mp_hud_ammo_strings[player], mp_hud_ammo_empty_format);
    else
        mp_sprintf(mp_hud_ammo_strings[player], mp_hud_ammo_format, value, max_value);
}
/* localdecomp:end func_L39_005DADF8 */

/* localdecomp:start func_L39_005DAEB8 */
typedef union {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} U_005DAEB8;

/* one byte of a value stored encrypted: its key into a scramble table */
typedef struct {
    u8 key;
} MpScrambledByte;

typedef struct {
    u8 pad0[0x1A41];
    MpScrambledByte max_flags;
    u8 pad1A42[0x20];
    MpScrambledByte levels[8];
} MpHudUpgradeHero;

extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_kills_decode_table[];
extern s32 text_get(s32);
extern s32 gui_element_set_text(s32, s32);
extern s32 gui_model_set_frame(s32, f32);

/* Decodes a scrambled 16-bit value through the table `hero_weapon_bits_decode_table`, using the key byte and its
   address. Returns 0 when the key is 0. */
static __inline__ u16 DecA_005DAEB8(MpScrambledByte *value) {
    U_005DAEB8 buf;
    u8 *key = &value->key;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dest;

    if (*key == 0) {
        return 0;
    }
    n = *key;
    k = ((u32)key - n) & 7;
    m = n + 1;
    dest = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dest++ = hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m];
    }
    a = buf.w[0] ^ (u32)key;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* The same decoding as DecA_005DAEB8 through the table `hero_weapon_kills_decode_table`. */
static __inline__ u16 DecB_005DAEB8(MpScrambledByte *value) {
    U_005DAEB8 buf;
    u8 *key = &value->key;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dest;

    if (*key == 0) {
        return 0;
    }
    n = *key;
    k = ((u32)key - n) & 7;
    m = n + 1;
    dest = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dest++ = hero_weapon_kills_decode_table[m + ((k + i) & 7) * 129];
    }
    a = buf.w[0] ^ (u32)key;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Updates player `item`'s HUD gauge and label for an item: if the item's bit is set in the flags
   it shows text 0x18B9 and a full gauge, otherwise text 0x18B8 and the item's level out of 3
   (probably a weapon upgrade). Both values are stored scrambled. */
void mp_hud_weapon_upgrade_gauge_set(s32 item, MpHudUpgradeHero *player_data)
{
    f32 fraction;

    if (((s16)DecA_005DAEB8(&player_data->max_flags) >> item) & 1) {
        gui_element_set_text(0x2000A, text_get(0x18B9));
        gui_model_set_frame(0x20009, 1.0f);
    } else {
        gui_element_set_text(0x2000A, text_get(0x18B8));
        fraction = (s16)DecB_005DAEB8(&player_data->levels[item]) / 3.0f;
        if (fraction > 1.0f)
            fraction = 1.0f;
        if (fraction < 0.0f)
            fraction = 0.0f;
        gui_model_set_frame(0x20009, fraction);
    }
}
/* localdecomp:end func_L39_005DAEB8 */

/* localdecomp:start func_L39_005DB0E0 */
extern int mp_hud_morph_meter_fraction[2];
extern u8 mp_hud_morph_meter_active[8];
extern s32 mp_hud_morph_meter_value[2];
/* Flags `player` and stores 1 - `amount`, clamped to 0..1, together with `value`. */
void mp_hud_morph_meter_set(s32 value, s32 player, f32 amount) {
    f32 *remaining;
    mp_hud_morph_meter_active[player] = 1;
    remaining = &((f32 *)&mp_hud_morph_meter_fraction)[player];
    *remaining = 1.0f - amount;
    if (*remaining > 1.0f) {
        *remaining = 1.0f;
    }
    if (*remaining < 0.0f) {
        *remaining = 0.0f;
    }
    mp_hud_morph_meter_value[player] = value;
}
/* localdecomp:end func_L39_005DB0E0 */

/* localdecomp:start func_L39_005DB148 */
extern f32 mp_hud_morph_victim_fraction[2];
extern s32 mp_hud_morph_victim_timer[2];

/* Stores 1 - `amount`, clamped to 0..1, for `player` and sets its two-frame timer. */
void mp_hud_morph_victim_meter_set(s32 player, f32 amount)
{
    f32 *remaining;

    remaining = &mp_hud_morph_victim_fraction[player];
    *remaining = 1.0f - amount;
    if (*remaining > 1.0f) {
        *remaining = 1.0f;
    }
    if (*remaining < 0.0f) {
        *remaining = 0.0f;
    }
    mp_hud_morph_victim_timer[player] = 2;
}
/* localdecomp:end func_L39_005DB148 */

/* localdecomp:start func_L39_005DB1A8 */
typedef struct {
    u8 pad0[0x12];
    u16 h12;
    u8 pad14[0x6C];
} MpHudIconWeapon;
extern MpHudIconWeapon mp_weapon_table[];
extern s32 D_001D7FD8_sda[2];
extern void gui_context_select(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_colour(s32, s32);

/* Shows up to nine of the 16 entries of `slots` that are nonzero as a centered row of icons on
   `player`'s HUD for 100 frames; entries equal to 2 are tinted differently. */
void mp_hud_weapon_icon_row_show(s32 *slots, s32 player)
{
    s32 icons[9];
    u8 highlighted[9];
    s32 count = 0;
    s32 i;
    s32 item;
    s32 element;
    s32 j;
    s32 start;
    s32 end;
    MpHudIconWeapon *items = mp_weapon_table;

    for (item = 0; item < 16 && count < 9; item++) {
        if (slots[item] != 0) {
            icons[count] = items[item].h12;
            highlighted[count] = slots[item] == 2;
            count++;
        }
    }
    if (count != 0) {
        gui_context_select(player);
        for (i = 0; i <= 16; i++)
            gui_element_set_visible(0x2001B + i, 0);
        gui_element_set_visible(0x20019, count & 1);
        gui_element_set_visible(0x2001A, (count ^ 1) & 1);
        start = 9 - count;
        end = count + 7;
        element = start;
        for (; element <= end; element += 2) {
            gui_element_set_visible(0x2001B + element, 1);
            j = (element - start) >> 1;
            gui_element_set_sprite(0x2001B + element, icons[j]);
            if (highlighted[j])
                gui_element_set_colour(0x2001B + element, 0x70D04040);
            else
                gui_element_set_colour(0x2001B + element, 0x706EC8FF);
        }
        D_001D7FD8_sda[player] = 100;
    }
}
/* localdecomp:end func_L39_005DB1A8 */
