#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/map_icon_label.h"
#include "structs/globals_ui.h"
#include "structs/weapon.h"


/* localdecomp:start func_L01_00431150 */
extern struct MapState map_state;
extern struct WeaponRow weapon_table_l01[];
extern u8 item_weapon_rows[];
extern char D_L01_001D7268[];
extern char D_L01_001D7270[];
extern u8 *text_get(s32);
extern void libc_sprintf(char *, char *, ...);

/* Writes the label text of map icon `icon` to `out`, filling a `%` escape: `%b` becomes the
   amount from the item's weapon-table row. The text is cut off at the escape if nothing follows
   it. */
void map_icon_label(int icon, unsigned char *out)
{
    unsigned char insert[80];
    const unsigned char *text = text_get(map_state.list[icon].text_id);
#ifdef VERSION_KR
    /* Copies the text as it is: a byte from 0xFC on is the first of two. */
    if (!text)
        return;
    while (*text) {
        s32 two_bytes = *text >= 0xFC;
        *out++ = *text++;
        if (two_bytes)
            *out++ = *text++;
    }
    *out = *text;
#else
    unsigned char *p = insert;
    if (!text)
        return;
    while (*text && *text != '%')
        *out++ = *text++;
    if (!*text) {
        *out = *text;
        return;
    }
    ++text;
    if (*text == 'b') {
        int item = map_state.list[icon].mapped_key;
        struct WeaponRow *row = &weapon_table_l01[item_weapon_rows[item]];
        libc_sprintf(insert, D_L01_001D7268, row->price);
    } else {
        libc_sprintf(insert, D_L01_001D7270);
    }
    ++text;
    while (*p)
        *out++ = *p++;
    while (*text)
        *out++ = *text++;
    *out = 0;
#endif
}
/* localdecomp:end func_L01_00431150 */

/* localdecomp:start func_L01_004312D8 */
__asm__(".extern D_001D545C, 16");
extern int level_current;
extern int map_icon_level_first_slot[];
extern int map_icon_mobys[];

/* from rac2-decomp's func_L00_00309140 */
void store_current_level_table_value(int value, int slot) {
    int level = level_current;
    if (level < 19) {
        slot += map_icon_level_first_slot[level];
        map_icon_mobys[slot] = value;
    }
}
/* localdecomp:end func_L01_004312D8 */
