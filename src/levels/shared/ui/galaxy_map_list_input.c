#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/galaxy_map_list_input.h"

typedef struct {
    int f0;
    char pad[64];
} S_002EA318;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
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
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} Entry_00483CD8;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } E_4848A8;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} E_4858E8;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} S_002C5640;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} Ent4876B0;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct ImageLoaderObject ImageLoaderObject;
typedef struct {
    u8 pad[12];
    void (*fn)(ImageLoaderObject *self);
} ImageLoaderVtable;
struct ImageLoaderObject {
    s32 pad;
    ImageLoaderVtable *vtbl;
};

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern void gui_screen_set_next(s32);
extern s32 pause_menu_exit_screen(void);
extern Obj *image_loader_get(s32);
extern void buffer_pool_release(s32);
extern void disc_read_update(s32);
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern void buffer_pool_release(s32 a0);
extern void disc_read_update(s32 a0);
extern int libc_sprintf(char *, char *, ...);
extern u8 *hero_pad;
extern s32 level_sound_play(s32, s32, s32);
extern s32 level_current;
extern s32 list_widget_get(s32);
extern void save_screen_request_level(s32);
extern void galaxy_map_release(void);

/* localdecomp:start func_L01_0048AF28 */

extern Ent4876B0 galaxy_map_entries[];
extern s32 galaxy_map_shown_entry;
extern u8 *objective_log_find_open_category1(s32);

/* Selects in the planet list the visitable entry for the level of the first record in
   `objective_log_open_category1`, probably the current objective. */
void galaxy_map_select_objective_level(void) {
    u8 *objective = objective_log_find_open_category1(-1);
    s32 level = *objective - 1;
    s32 i;
    if (objective == 0) return;
    for (i = 0; i < 60; i++) {
        if (galaxy_map_entries[i].id != level) continue;
        if (!galaxy_map_entries[i].flag) continue;
        galaxy_map_shown_entry = i;
        break;
    }
}
/* localdecomp:end func_L01_0048AF28 */

/* localdecomp:start func_L01_0048AFB8 */
extern int libc_sprintf(char *, char *, ...);
extern u8 *objective_log_find_open_category1(s32);
extern Ent4876B0 galaxy_map_entries[];

extern s32 galaxy_map_cursor_entry;
extern char galaxy_map_entry_objectives[];
extern char galaxy_map_text_format[];
extern s32 objective_log_find_open_other(s32);
extern u8 *objective_record_get_by_pair(s32);
extern s32 text_get(s32);

/* Writes into planet table entry i the text of that level's objective, looked up in the two
   96-record lists, or an empty string if there is none. */
void galaxy_map_set_objective_text(s32 index) {
    s32 level;
    s32 record;
    u8 *info;

    if (galaxy_map_cursor_entry < 0) {
        return;
    }
    level = ((Slot_00487740 *)&galaxy_map_entries)[index].obj;
    record = ((s32 (*)(s32))objective_log_find_open_category1)(level);
    if (record == 0) {
        record = objective_log_find_open_other(level);
    }
    if (record != 0) {
        info = objective_record_get_by_pair(record);
    } else {
        info = 0;
    }
    if (info != 0) {
        record = text_get(*(s16 *)(info + 8));
        ((void (*)(char *, char *, s32))libc_sprintf)(galaxy_map_entry_objectives + index * 176, galaxy_map_text_format, record);
        return;
    }
    ((Slot_00487740 *)&galaxy_map_entries)[index].name[0] = 0;
}
/* localdecomp:end func_L01_0048AFB8 */

/* localdecomp:start func_L01_0048B080 */
typedef struct {
    s32 id;
    u8 flag;
    char text[0xAB];
} E_0048B080;
typedef struct { s32 w0; s32 w4; } PlanetTitleTextIds;
extern void *func_0011A264(void *, s32, s32);
extern s32 save_screen_text_buffer(s32);
typedef struct {
    s32 base;
    s32 end;
    s32 slot[6];
} GalaxyMapTextBuffers;
extern GalaxyMapTextBuffers galaxy_map_text_buffers __attribute__((section(".sdata")));
extern s32 galaxy_map_entry_count;
extern E_0048B080 galaxy_map_entries_0048B080[];
extern PlanetTitleTextIds level_name_text_table[];
extern s32 text_get(s32);
extern int libc_sprintf(char *, char *, ...);
extern void galaxy_map_set_objective_text(s32);

/* Hands out the map page's small text buffers, then writes each listed planet's title into the
   planet table and adds its objective text. */
void galaxy_map_build_entry_texts(void) {
    char fmt[32];
    s32 buffer;
    s32 i;
    s32 title;

    func_0011A264(fmt, 0, 32);
    buffer = save_screen_text_buffer(0);
    galaxy_map_text_buffers.base = buffer;
    buffer += 0x10;
    for (i = 0; i < 6; i++) {
        galaxy_map_text_buffers.slot[i] = buffer;
        buffer += 0x20;
    }
    galaxy_map_text_buffers.end = buffer;
    for (i = 0; i < galaxy_map_entry_count; i++) {
        s32 level = galaxy_map_entries_0048B080[i].id;
        if (level == 1 || level == 2 || level == 4 || level == 8 || level == 27 || level == 28 || level == 9 || level == 29 ||
            level == 5 || level == 13 || level == 23 || level == 10 || level == 18 || level == 14) {
            title = level > 0 ? level_name_text_table[level % 60].w4 : level_name_text_table[1].w4;
        } else {
            title = level > 0 ? level_name_text_table[level % 60].w0 : level_name_text_table[1].w0;
        }
        if (title != 0) {
            fmt[0] = '%';
            fmt[1] = 's';
            fmt[2] = 0;
            libc_sprintf(galaxy_map_entries_0048B080[i].text, fmt, text_get(title));
        } else {
            fmt[0] = ' ';
            fmt[1] = 0;
            libc_sprintf(galaxy_map_entries_0048B080[i].text, fmt);
        }
        galaxy_map_set_objective_text(i);
    }
}
/* localdecomp:end func_L01_0048B080 */

/* localdecomp:start func_L01_0048B270 */
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
} GalaxyMapDiscToc;
extern GalaxyMapDiscToc disc_toc;
extern s32 galaxy_map_loader0_buffer_a_0048B270;
extern s32 galaxy_map_loader0_buffer_b_0048B270;
extern s32 galaxy_map_loader1_buffer_0048B270;
extern s32 D_L01_001D8A4C_0048B270;
extern s32 galaxy_map_loader2_buffer_0048B270;
extern s32 D_L01_001D8A54_0048B270;
extern void *buffer_pool_take(s32);
extern Obj *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);

/* Takes the planet map page's buffers and sets up its three image loaders. */
void galaxy_map_images_init(void) {
    s32 half_size = 0x9600;
    galaxy_map_loader0_buffer_a_0048B270 = (s32)buffer_pool_take(1);
    galaxy_map_loader0_buffer_b_0048B270 = (s32)buffer_pool_take(1);
    galaxy_map_loader1_buffer_0048B270 = (s32)buffer_pool_take(0);
    D_L01_001D8A4C_0048B270 = galaxy_map_loader1_buffer_0048B270 + half_size;
    galaxy_map_loader2_buffer_0048B270 = (s32)buffer_pool_take(0);
    D_L01_001D8A54_0048B270 = galaxy_map_loader2_buffer_0048B270 + half_size;
    image_loader_configure(image_loader_get(0), galaxy_map_loader0_buffer_a_0048B270, galaxy_map_loader0_buffer_b_0048B270, disc_toc.f4954, (s32)&disc_toc + 0x6C68);
    image_loader_configure(image_loader_get(1), galaxy_map_loader1_buffer_0048B270, D_L01_001D8A4C_0048B270, disc_toc.f4954, (s32)&disc_toc + 0x6C78);
    image_loader_configure(image_loader_get(2), galaxy_map_loader2_buffer_0048B270, D_L01_001D8A54_0048B270, disc_toc.f4954, (s32)&disc_toc + 0x7080);
}
/* localdecomp:end func_L01_0048B270 */

/* localdecomp:start func_L01_0048B338 */
extern Obj *image_loader_get(s32);

extern s32 galaxy_map_loader0_buffer_a;
extern s32 galaxy_map_loader0_buffer_b;
extern s32 galaxy_map_loader1_buffer;
extern s32 galaxy_map_loader2_buffer;
extern s32 galaxy_map_sound_slot;

extern void buffer_pool_release(s32 a);
extern void sound_stop(s32 a);
extern void disc_read_update(s32 a);

/* Frees the planet map page's buffers, stops its looping sound if one plays, calls the release
   method of the three image loaders and resets the menu state with `disc_read_update`. */
void galaxy_map_release(void) {
    ImageLoaderObject *loader;
    buffer_pool_release(galaxy_map_loader0_buffer_a);
    buffer_pool_release(galaxy_map_loader0_buffer_b);
    buffer_pool_release(galaxy_map_loader1_buffer);
    buffer_pool_release(galaxy_map_loader2_buffer);
    if (galaxy_map_sound_slot != -1) {
        sound_stop(galaxy_map_sound_slot);
        galaxy_map_sound_slot = -1;
    }
    loader = ((ImageLoaderObject * (*)(s32 i))image_loader_get)(0);
    loader->vtbl->fn(loader);
    loader = ((ImageLoaderObject * (*)(s32 i))image_loader_get)(1);
    loader->vtbl->fn(loader);
    loader = ((ImageLoaderObject * (*)(s32 i))image_loader_get)(2);
    loader->vtbl->fn(loader);
    disc_read_update(1);
}
/* localdecomp:end func_L01_0048B338 */

/* localdecomp:start func_L01_0048B3F0 */
extern Ent4876B0 galaxy_map_entries[];
extern char galaxy_map_entry_objectives[];
extern s32 galaxy_map_shown_entry;
extern s32 galaxy_map_cursor_entry;
extern char *galaxy_map_text_buffers_0048B3F0[] __attribute__((section(".sdata")));
extern char galaxy_map_bolt_count_format[];
extern s32 titanium_bolts_found_in_level(s32);
extern s32 titanium_bolts_in_level(s32);
extern int libc_sprintf(char *, char *, ...);
extern s32 gui_element_set_text(s32, void *);

/* Updates the map page's texts for the selected planet: its collected count out of the total
   (probably titanium bolts), adding the levels that belong to the same planet, and its
   objective. */
void galaxy_map_update_texts(void) {
    s32 collected = titanium_bolts_found_in_level(galaxy_map_entries[galaxy_map_shown_entry].id);
    s32 total = titanium_bolts_in_level(galaxy_map_entries[galaxy_map_shown_entry].id);

    switch (galaxy_map_entries[galaxy_map_shown_entry].id) {
    case 3:
        collected += titanium_bolts_found_in_level(6);
        total += titanium_bolts_in_level(6);
        break;
    case 8:
        collected += titanium_bolts_found_in_level(0x1B);
        total += titanium_bolts_in_level(0x1B);
        collected += titanium_bolts_found_in_level(0x1C);
        total += titanium_bolts_in_level(0x1C);
        break;
    case 9:
        collected += titanium_bolts_found_in_level(0x1D);
        total += titanium_bolts_in_level(0x1D);
        break;
    case 13:
        collected += titanium_bolts_found_in_level(0x17);
        total += titanium_bolts_in_level(0x17);
        break;
    case 16:
        collected += titanium_bolts_found_in_level(0x1A);
        total += titanium_bolts_in_level(0x1A);
        break;
    case 20:
        collected += titanium_bolts_found_in_level(0x16);
        total += titanium_bolts_in_level(0x16);
        break;
    }
    libc_sprintf(galaxy_map_text_buffers_0048B3F0[0], galaxy_map_bolt_count_format, collected, total);
    gui_element_set_text(0x13000A, galaxy_map_text_buffers_0048B3F0[0]);
    gui_element_set_text(0x130005, galaxy_map_entry_objectives + galaxy_map_cursor_entry * 0xB0);
}
/* localdecomp:end func_L01_0048B3F0 */

/* localdecomp:start func_L01_0048B588 */
typedef struct {
    s32 id;
    u8 flag;
    u8 pad5[0xA7];
    void (*fn)(void *, s32);
} GalaxyMapEntry;

typedef struct {
    u8 pad[0x1C4];
    s32 x1C4;
} GalaxyMapPad;

extern GalaxyMapEntry galaxy_map_entries_0048B588[];
extern s32 galaxy_map_cursor_entry;
extern s32 galaxy_map_scroll_top;
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern s32 level_sound_play(s32, s32, s32);
extern void save_screen_request_level(s32);
extern s32 mission_screen_get(void);
extern s32 menu_19e1_screen(void);
extern void mission_screen_set_mode(s32, s32);
extern void gui_screen_set_stopped(void *);
extern void gui_screen_set_next(s32);
extern s32 pause_menu_exit_screen(void);

/* Handles the planet list's input: cross chooses the entry, square opens another screen, and
   start, select or triangle leave. Also keeps the seven-row scroll window around the selection. */
void galaxy_map_list_input(void *screen) {
    s32 sound;
    galaxy_map_cursor_entry = list_widget_selected_row(list_widget_get(0));
    if (((GalaxyMapPad *)hero_pad)->x1C4 & 0x40) {
        s32 index = galaxy_map_cursor_entry;
        if (galaxy_map_entries_0048B588[index].flag && galaxy_map_entries_0048B588[index].fn) {
            galaxy_map_entries_0048B588[index].fn(screen, galaxy_map_entries_0048B588[index].id);
            sound = 4;
        } else {
            sound = 1;
        }
        level_sound_play(sound, 0, 0);
    } else if (((GalaxyMapPad *)hero_pad)->x1C4 & 0x80) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(mission_screen_get());
        mission_screen_set_mode(1, -1);
        gui_screen_set_stopped(screen);
    }
    if (galaxy_map_cursor_entry < galaxy_map_scroll_top) {
        galaxy_map_scroll_top = galaxy_map_cursor_entry;
    } else if (galaxy_map_cursor_entry >= galaxy_map_scroll_top + 7) {
        galaxy_map_scroll_top = galaxy_map_cursor_entry - 6;
    }
    if (galaxy_map_scroll_top < 0) {
        galaxy_map_scroll_top = 0;
    }
    if (((GalaxyMapPad *)hero_pad)->x1C4 & 0x910) {
        if (level_current == 12 || level_current == 18) {
            level_sound_play(5, 0, 0);
            gui_screen_set_next(menu_19e1_screen());
            gui_screen_set_stopped(screen);
        } else {
            save_screen_request_level(level_current);
            gui_screen_set_next(pause_menu_exit_screen());
            level_sound_play(20, 0, 0);
            gui_screen_set_stopped(screen);
        }
    }
}
/* localdecomp:end func_L01_0048B588 */
