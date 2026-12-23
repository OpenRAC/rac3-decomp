#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/galaxy_map_list_build.h"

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
} VendorPricedRow;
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
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern int libc_sprintf(char *, char *, ...);
extern s32 list_widget_get(s32);

/* localdecomp:start func_L01_0048AAE8 */
typedef struct {
    s32 id;
    u8 flag;
    char text[0xA3];
    s32 name;
    void *fn;
} GalaxyMapEntry;
typedef struct { s32 w0; s32 w4; } LevelNameTextIds;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 a24[4];
    f32 a34[4];
    f32 a44[4];
} ListWidgetDesc;
extern void *func_0011A264(void *, s32, s32);
extern s32 galaxy_map_entry_count;
extern s32 galaxy_map_level_list[];
extern s32 galaxy_map_level_name_texts[];
extern GalaxyMapEntry galaxy_map_entries[];
extern LevelNameTextIds level_name_text_table[];
extern char galaxy_map_text_format[];
extern f32 galaxy_map_list_center_x;
extern f32 D_L01_001D8B30;
extern f32 D_L01_001D8B34;
extern f32 D_L01_001D8B38;
extern f32 D_L01_001D8B3C;
__asm__(".extern D_L01_001D8A3C, 4");
__asm__(".extern D_L01_001D8B2C, 4");
__asm__(".extern D_L01_001D8B30, 4");
__asm__(".extern D_L01_001D8B34, 4");
__asm__(".extern D_L01_001D8B38, 4");
__asm__(".extern D_L01_001D8B3C, 4");
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern s32 list_widget_get(s32);
extern void galaxy_map_travel(s32, s32);
extern void list_widget_setup(s32, void *);
extern void list_widget_set_highlight(s32, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(s32, f32, f32, f32, f32);
extern void list_widget_set_panel_style(s32, s32, f32, f32, f32);
extern void list_widget_set_column_font(s32, s32, s32);
extern void list_widget_set_row_state(s32, s32, s32);
extern char *list_widget_cell(s32, s32, s32);
extern s32 text_get(s32);
extern int libc_sprintf(char *, char *, ...);

static __inline__ s32 name_0048AAE8(s32 t) {
    if (t == 1 || t == 2 || t == 4 || t == 8 || t == 27 || t == 28 || t == 9 || t == 29 ||
        t == 5 || t == 13 || t == 23 || t == 10 || t == 18 || t == 14) {
        return t > 0 ? level_name_text_table[t % 60].w4 : level_name_text_table[1].w4;
    }
    return t > 0 ? level_name_text_table[t % 60].w0 : level_name_text_table[1].w0;
}

/* Fills the planet table `galaxy_map_entries` from the levels listed in `galaxy_map_level_list`, leaving some level
   numbers out, then sets up the list widget and writes each entry's name into it. */
void galaxy_map_list_build(void) {
    ListWidgetDesc layout;
    s32 i = 0;
    s32 available = 1;
    s32 count;
    s32 level;

    galaxy_map_entry_count = 0;
    func_0011A264(galaxy_map_entries, 0x14A0, 0); /* size and fill value swapped, as in retail */
    for (; i < 60; i++) {
        level = galaxy_map_level_list[i];
        if (level == 0) {
            continue;
        }
        if (level == 1 || level == 28 || level == 27 || level == 6 || level == 29 || level == 23 || level == 26) {
            continue;
        }
        if (level == 20) {
            continue;
        }
        if (galaxy_map_entry_count < 0 && level >= 2) {
            galaxy_map_entry_count = 0;
        }
        count = galaxy_map_entry_count;
        galaxy_map_entry_count = count + 1;
        galaxy_map_entries[count].id = galaxy_map_level_list[i];
        galaxy_map_entries[count].name = galaxy_map_level_name_texts[galaxy_map_level_list[i] - 1];
        galaxy_map_entries[count].fn = (void *)galaxy_map_travel;
        galaxy_map_entries[count].flag = available != 0;
    }
    layout.f0 = pause_menu_list_buffer_size() - 0x800;
    layout.f4 = save_screen_text_buffer(1);
    layout.f8 = 20;
    layout.fC = galaxy_map_entry_count;
    layout.f10 = galaxy_map_entry_count < 8 ? galaxy_map_entry_count : 7;
    layout.f14 = 1;
    layout.f18 = 1.0f;
    layout.f1C = 0.385096014f;
    layout.f20 = 0.0553999990f;
    layout.a24[0] = galaxy_map_list_center_x;
    layout.a24[1] = 1.0f;
    layout.a24[2] = 1.0f;
    layout.a24[3] = 1.0f;
    layout.a34[0] = D_L01_001D8B34 - (D_L01_001D8B3C + D_L01_001D8B3C);
    layout.a34[1] = 0;
    layout.a34[2] = 0;
    layout.a34[3] = 0;
    layout.a44[0] = 0;
    layout.a44[1] = 0;
    layout.a44[2] = 0;
    layout.a44[3] = 0;
    list_widget_setup(list_widget_get(0), &layout);
    list_widget_set_highlight(list_widget_get(0), galaxy_map_list_center_x, layout.a34[0], 0.0450000018f, 0.0425000004f, 0.349999994f, 0);
    list_widget_set_rect(list_widget_get(0), galaxy_map_list_center_x, D_L01_001D8B30, D_L01_001D8B34 - 0.008f, D_L01_001D8B38 - 0.01f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0265f, 0.00666f, 0.03f);
    list_widget_set_column_font(list_widget_get(0), 0, 1);
    for (i = 0; i < galaxy_map_entry_count; i++) {
        list_widget_set_row_state(list_widget_get(0), i, 0);
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, i), galaxy_map_text_format,
                      text_get(name_0048AAE8(galaxy_map_entries[i].id)));
    }
}
/* localdecomp:end func_L01_0048AAE8 */
