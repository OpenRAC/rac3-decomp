#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_l01_handlers_find_small_value.h"
#include "structs/ui_types.h"
#include "structs/gui_handlers.h"

typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 n;
    /* 0x08 */ GuiHandler slots[3];
} GuiSmallHandlerTable;

/* localdecomp:start func_L01_005195E0 */
extern void gui_set_screen_size();

/* Calls `gui_set_screen_size` and nothing else. */
void gui_set_screen_size_forward_l01(void) {
    gui_set_screen_size();
}
/* localdecomp:end func_L01_005195E0 */

/* localdecomp:start func_L01_00519600 */
extern u8 gui_l01_removed_handler_f32x2;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_f32x2(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_f32x2) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519600 */

/* localdecomp:start func_L01_00519680 */
extern u8 gui_l01_removed_handler_get_pair;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_get_pair(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_get_pair) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519680 */

/* localdecomp:start func_L01_00519700 */
extern u8 gui_l01_removed_handler_small_f32x2;
/* Looks a key up in a 3-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_small_f32x2(GuiSmallHandlerTable *table, u32 key) {
    s32 step_offset;
    s32 capacity;
    void *removed_marker;
    s32 probe;
    s32 slot;
    void * handler;
    s32 next_offset;
    probe = 0;
    capacity = 3;
    removed_marker = &gui_l01_removed_handler_small_f32x2;
    step_offset = 0;
    for (; probe < 3; probe++) {
        slot = ((key % capacity) + step_offset) % capacity;
        handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != removed_marker) return handler;
        next_offset = step_offset + 1;
        step_offset = (key & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_L01_00519700 */

/* localdecomp:start func_L01_00519788 */
extern u8 gui_l01_removed_handler_small_f32;
/* Looks a key up in a 3-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_small_f32(GuiSmallHandlerTable *table, u32 key) {
    s32 step_offset;
    s32 capacity;
    void *removed_marker;
    s32 probe;
    s32 slot;
    void * handler;
    s32 next_offset;
    probe = 0;
    capacity = 3;
    removed_marker = &gui_l01_removed_handler_small_f32;
    step_offset = 0;
    for (; probe < 3; probe++) {
        slot = ((key % capacity) + step_offset) % capacity;
        handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != removed_marker) return handler;
        next_offset = step_offset + 1;
        step_offset = (key & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_L01_00519788 */

/* localdecomp:start func_L01_00519810 */
extern u8 gui_l01_removed_handler_f32;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_f32(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_f32) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519810 */

/* localdecomp:start func_L01_00519890 */
extern u8 gui_l01_removed_handler_s32x2;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_s32x2(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_s32x2) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519890 */

/* localdecomp:start func_L01_00519910 */
extern u8 gui_l01_removed_handler_get_flag;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_get_flag(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_get_flag) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519910 */

/* localdecomp:start func_L01_00519990 */
extern u8 gui_l01_removed_handler_alignment;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_alignment(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_alignment) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519990 */

/* localdecomp:start func_L01_00519A10 */
extern u8 gui_l01_removed_handler_get_bounds;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_get_bounds(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_get_bounds) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519A10 */

/* localdecomp:start func_L01_00519A90 */
extern u8 gui_l01_removed_handler_set_text;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_set_text(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_set_text) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519A90 */

/* localdecomp:start func_L01_00519B10 */
extern u8 gui_l01_removed_handler_s32_s16_s16_s32;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_s32_s16_s16_s32(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_s32_s16_s16_s32) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519B10 */

/* localdecomp:start func_L01_00519B90 */
extern u8 gui_l01_removed_handler_value;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_value(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_value) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519B90 */

/* localdecomp:start func_L01_00519C10 */
extern u8 gui_l01_removed_handler_small_value;
/* Looks a key up in a 3-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_small_value(GuiSmallHandlerTable *table, u32 key) {
    s32 step_offset;
    s32 capacity;
    void *removed_marker;
    s32 probe;
    s32 slot;
    void * handler;
    s32 next_offset;
    probe = 0;
    capacity = 3;
    removed_marker = &gui_l01_removed_handler_small_value;
    step_offset = 0;
    for (; probe < 3; probe++) {
        slot = ((key % capacity) + step_offset) % capacity;
        handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != removed_marker) return handler;
        next_offset = step_offset + 1;
        step_offset = (key & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_L01_00519C10 */

/* localdecomp:start func_L01_00519C98 */
extern u8 gui_l01_removed_handler_corner_colors;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_corner_colors(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_corner_colors) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519C98 */

/* localdecomp:start func_L01_00519D18 */
extern u8 D_L01_001E2457;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_handler_table_find_a(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &D_L01_001E2457) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519D18 */

/* localdecomp:start func_L01_00519D98 */
extern u8 gui_l01_removed_handler_f32x4;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_handler_table_find_b(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_f32x4) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519D98 */

/* localdecomp:start func_L01_00519E18 */
extern u8 gui_l01_removed_handler_get_value;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_l01_handlers_find_get_value(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &gui_l01_removed_handler_get_value) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519E18 */

/* localdecomp:start func_L01_00519E98 */
extern u8 D_L01_001E245A;
/* Looks a key up in a 8-entry open-addressed handler table and returns its handler, or 0. An
   empty slot ends the search; slots holding the table's removed-entry marker are skipped. */
void *gui_handler_table_find_c(GuiHandlerTable *table, u32 key) {
    s32 probe;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *handler = table->slots[slot].handler;
        if (handler == 0) return 0;
        if (table->slots[slot].key == key && handler != &D_L01_001E245A) return handler;
    }
    return 0;
}
/* localdecomp:end func_L01_00519E98 */
