#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/galaxy_map_preselect.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} ItemsScreenEntry;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct MissionImageLoader MissionImageLoader;
typedef struct {
    void *pad0[3];
    void (*fn)(MissionImageLoader *);
} MissionImageLoaderVtable;
struct MissionImageLoader {
    s32 pad0;
    MissionImageLoaderVtable *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} MissionDiscTableView;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* localdecomp:start func_L01_0048BF00 */
extern s32 galaxy_map_pan_step[] __attribute__((section(".sdata")));
extern s32 galaxy_map_zoom_step;

/* Zeroes the planet map's pan and zoom steps. */
void galaxy_map_clear_pan_zoom_step(void) {
    galaxy_map_pan_step[0] = 0;
    galaxy_map_pan_step[1] = 0;
    galaxy_map_pan_step[2] = 0;
    galaxy_map_pan_step[3] = 0;
    galaxy_map_zoom_step = 0;
}
/* localdecomp:end func_L01_0048BF00 */

/* localdecomp:start func_L01_0048BF28 */
extern s32 galaxy_map_preselected_level;

/* Asks the planet map to start with a level selected. */
void galaxy_map_preselect(s32 level) {
    galaxy_map_preselected_level = level;
}
/* localdecomp:end func_L01_0048BF28 */

/* localdecomp:start func_L01_0048BF30 */
extern s32 galaxy_map_preselected_level;
/* Cancels any level preselected for the planet map. */
void galaxy_map_clear_preselect(void) {
    galaxy_map_preselected_level = -1;
}
/* localdecomp:end func_L01_0048BF30 */

/* localdecomp:start func_L01_0048BF40 */
typedef struct {
    s32 id;
    u8 on;
    u8 pad5[0xB0 - 5];
} S_0048BF40;

extern s32 galaxy_map_preselected_level;
extern s32 galaxy_map_shown_entry;
extern S_0048BF40 galaxy_map_entries[];

/* Selects the preselected level in the planet list if it is there and visitable, returning 1;
   the request is cleared either way. */
s32 galaxy_map_select_preselected(void) {
    s32 level = galaxy_map_preselected_level;
    s32 found = 0;
    s32 i = 0;

    if (level >= 0) {
        for (i = 0; i < 30; i++) {
            if (galaxy_map_entries[i].id == level && galaxy_map_entries[i].on) {
                galaxy_map_shown_entry = i;
                found = 1;
                break;
            }
        }
    }
    galaxy_map_preselected_level = -1;
    return found;
}
/* localdecomp:end func_L01_0048BF40 */

/* localdecomp:start func_L01_0048BFC8 */

extern s32 collection_screen_cursor;
extern struct U_488750 items_screen_slot_items __attribute__((section(".sdata")));
extern struct U_488750 items_screen_name_text __attribute__((section(".sdata")));
extern char D_L01_001D8BE8[];
extern char items_screen_name_format[];
extern ItemsScreenEntry items_screen_item_table[];
extern char *text_get(s32 id);
extern void gui_element_set_text(s32 id, char *s);
extern void gui_element_set_sprite(s32 id, s32 v);
extern void gui_element_set_visible(s32 id, s32 v);
extern void libc_sprintf(char *dst, char *fmt, char *s);

/* Shows the name, description and picture of the item in the selected slot of the menu's
   ten-item list, or blank ones for an empty slot. */
void items_screen_show_selected(void) {
    s32 item = ((s32 *)&items_screen_slot_items)[collection_screen_cursor];
    ItemsScreenEntry *entry;

    if (item == -1) {
        **(char **)&items_screen_name_text = 0;
        gui_element_set_text(29, D_L01_001D8BE8);
        gui_element_set_sprite(28, 17);
        return;
    }
    entry = &items_screen_item_table[item];
    gui_element_set_visible(28, 1);
    if (entry->w0 != -1) {
        libc_sprintf(*(char **)&items_screen_name_text, items_screen_name_format, text_get(entry->w0));
    }
    if (entry->w4 != -1) {
        gui_element_set_text(29, text_get(entry->w4));
    } else {
        gui_element_set_text(29, D_L01_001D8BE8);
    }
    if (entry->w12 != -1) {
        gui_element_set_visible(28, 1);
        gui_element_set_sprite(28, entry->w12);
    } else {
        gui_element_set_sprite(28, 17);
    }
}
/* localdecomp:end func_L01_0048BFC8 */

/* localdecomp:start func_L01_0048C0F0 */
typedef struct {
    s32 w0;
    u8 pad4[0x3C];
    s16 h40;
    s16 h42;
} S_0048C0F0;

extern S_0048C0F0 player_bolts;
extern u8 story_flags[];
extern u8 item_owned[];
extern s32 D_00142C18[];
extern u8 vidcomic_issue_1_available[] __attribute__((section(".sdata")));
extern u8 vidcomic_issue_2_available[] __attribute__((section(".sdata")));
extern u8 vidcomic_issue_3_available[] __attribute__((section(".sdata")));
extern u8 vidcomic_issue_4_available[] __attribute__((section(".sdata")));
extern u8 vidcomic_issue_5_available[] __attribute__((section(".sdata")));
extern s32 items_screen_slot_items_0048C0F0;
extern char *items_screen_counter_texts[] __attribute__((section(".sdata")));
extern char *items_screen_counter_texts_0048C0F0;
extern char items_screen_count_format[];
extern s32 gui_sprite_set_image_and_param(s32, s32, s32);
extern s32 titanium_bolts_found(void);
extern s32 titanium_bolts_spent(void);
extern s32 libc_sprintf_0048C0F0(char *, char *, s32);

/* Fills the ten item slots of the menu's items and statistics page from what the player has,
   sets each slot's icon, writes the collection counters and selects the first slot. */
void items_screen_fill(void) {
    s32 i;
    s32 element;
    s32 count, spent, remaining;

    for (i = 9; i >= 0; i--) {
        ((s32 *)&items_screen_slot_items)[i] = -1;
    }
    items_screen_slot_items_0048C0F0 = player_bolts.h40 + 11;
    if (item_owned[0x14]) {
        ((s32 *)&items_screen_slot_items)[1] = 0;
    } else if (item_owned[0x21]) {
        if (!(D_00142C18[0] & 0x1000000)) {
            ((s32 *)&items_screen_slot_items)[1] = 3;
        }
    }
    if (item_owned[7]) ((s32 *)&items_screen_slot_items)[2] = 2;
    if (item_owned[5]) ((s32 *)&items_screen_slot_items)[3] = 1;
    if (item_owned[0x20]) ((s32 *)&items_screen_slot_items)[4] = 0x10;
    if (vidcomic_issue_1_available[0]) ((s32 *)&items_screen_slot_items)[5] = 5;
    if (vidcomic_issue_3_available[0]) ((s32 *)&items_screen_slot_items)[6] = 6;
    if (vidcomic_issue_4_available[0]) ((s32 *)&items_screen_slot_items)[7] = 7;
    if (vidcomic_issue_2_available[0]) ((s32 *)&items_screen_slot_items)[8] = 8;
    if (item_owned[0x22]) ((s32 *)&items_screen_slot_items)[9] = 4;
    if (vidcomic_issue_5_available[0]) ((s32 *)&items_screen_slot_items)[9] = 9;

    for (i = 0; i < 10; i++) {
        element = i + 0x30;
        if (((s32 *)&items_screen_slot_items)[i] == -1 || items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w8 == -1) {
            ((s32 (*)(s32, s32))gui_element_set_visible)(element, 0);
        } else {
            ((s32 (*)(s32, s32))gui_element_set_visible)(element, 1);
            if (items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w0 == 0xC6E) {
                gui_sprite_set_image_and_param(element, items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w8, 0);
            } else if (items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w0 == 0xC6F) {
                gui_sprite_set_image_and_param(element, items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w8, 1);
            } else if (items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w0 == 0xC70) {
                gui_sprite_set_image_and_param(element, items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w8, 2);
            } else if (items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w0 == 0xC71) {
                gui_sprite_set_image_and_param(element, items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w8, 3);
            } else if (items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w0 == 0xC72) {
                gui_sprite_set_image_and_param(element, items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w8, 4);
            } else {
                gui_element_set_sprite(element, items_screen_item_table[((s32 *)&items_screen_slot_items)[i]].w8);
            }
        }
    }

    count = titanium_bolts_found();
    spent = titanium_bolts_spent();
    remaining = 40 - count;
    libc_sprintf_0048C0F0(items_screen_counter_texts_0048C0F0, items_screen_count_format, count);
    libc_sprintf_0048C0F0(items_screen_counter_texts[1], items_screen_count_format, remaining);
    libc_sprintf_0048C0F0(items_screen_counter_texts[2], items_screen_count_format, spent);
    count = player_bolts.h42;
    spent = story_flags[0x7E];
    remaining = 101 - count - spent;
    libc_sprintf_0048C0F0(items_screen_counter_texts[3], items_screen_count_format, count);
    libc_sprintf_0048C0F0(items_screen_counter_texts[4], items_screen_count_format, remaining);
    libc_sprintf_0048C0F0(items_screen_counter_texts[5], items_screen_count_format, spent);
    libc_sprintf_0048C0F0(items_screen_counter_texts[6], items_screen_count_format, player_bolts.w0);
    collection_screen_cursor = 0;
    items_screen_show_selected();
}
/* localdecomp:end func_L01_0048C0F0 */
