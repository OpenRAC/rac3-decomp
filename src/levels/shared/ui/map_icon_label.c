#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/map_icon_label.h"

typedef struct MapIconRow {
    /* 0x00 */ u8 pad0[0xA];
    /* 0x0A */ s16 text_id;
    /* 0x0C */ s16 mapped_key;
    /* 0x0E */ u8 pad1[0x28 - 0xE];
} MapIconRow;
typedef struct MapIconTable {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ MapIconRow *rows;
} MapIconTable;
typedef struct MapIconWeaponRow {
    /* 0x00 */ u8 pad0[0x7C];
    /* 0x7C */ s32 amount;
    /* 0x80 */ u8 pad1[0xF0 - 0x80];
} MapIconWeaponRow;

/* localdecomp:start func_L01_00431150 */
extern MapIconTable map_state;
extern MapIconWeaponRow weapon_table_l01[];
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
    const unsigned char *text = text_get(map_state.rows[icon].text_id);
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
        int item = map_state.rows[icon].mapped_key;
        MapIconWeaponRow *row = &weapon_table_l01[item_weapon_rows[item]];
        libc_sprintf((char *)insert, D_L01_001D7268, row->amount);
    } else {
        libc_sprintf((char *)insert, D_L01_001D7270);
    }
    ++text;
    while (*p)
        *out++ = *p++;
    while (*text)
        *out++ = *text++;
    *out = 0;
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
