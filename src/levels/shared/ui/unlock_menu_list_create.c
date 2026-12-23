#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x7058 - 0x4958];
    u8 fX[1];
} S_func_00498868;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockEntry;
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } MenuPadButtons;
extern MenuPadButtons *hero_pad[] __attribute__((section(".sdata")));

/* declared by functions of L01_0049BE80.c, which this file was cut from */
extern UnlockEntry unlock_menu_entries[];
extern s32 *list_widget_get(s32);
extern s32 text_get(s32);

/* localdecomp:start func_L01_0049C338 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } ListWidgetDesc;
extern s32 unlock_menu_has_locked_row;
__asm__(".extern D_L01_001D9400, 4");
extern char unlock_menu_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern void list_widget_setup(void *, ListWidgetDesc *);
extern void list_widget_set_highlight(void *, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_row_state(void *, s32, s32);
extern s32 list_widget_cell(void *, s32, s32);
extern void libc_sprintf(s32, char *, s32);
extern void list_widget_select_row(s32 *, s32);

/* Sets up the list widget of the unlockable-entries menu: one row per entry, with locked ones
   greyed and named by string 0x1C8. If any is locked, row 1 is selected. */
void unlock_menu_list_create(void) {
    ListWidgetDesc desc;
    s32 entry_count;
    s32 row;
    f32 list_width;

    for (entry_count = 0; unlock_menu_entries[entry_count].x0 > 0; entry_count++) {
    }
    list_width = 0.699119985f;
    desc.f0 = pause_menu_list_buffer_size();
    desc.f4 = save_screen_text_buffer(0);
    desc.f8 = 0x14;
    desc.fC = entry_count;
    desc.f10 = entry_count < 6 ? entry_count : 5;
    desc.f14 = 1;
    desc.f18 = 1.0f;
    desc.f1C = list_width;
    desc.f20 = 0.0635600016f;
    desc.a24[0] = 0.5f;
    desc.a24[1] = 1.0f;
    desc.a24[2] = 1.0f;
    desc.a24[3] = 1.0f;
    desc.a34[0] = 0.79520601f;
    desc.a34[1] = 0.0f;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight(list_widget_get(0), 0.5f, 0.816536009f, 0.0450000018f, 0.0425000004f, 0.349999994f, 0);
    list_widget_set_rect(list_widget_get(0), 0.500369012f, 0.764262974f, 0.816536009f, 0.185586005f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0329999998f, 0.00665999996f, 0.0299999993f);
    unlock_menu_has_locked_row = 0;
    for (row = 0; row < entry_count; row++) {
        if (unlock_menu_entries[row].x14) {
            list_widget_set_row_state(list_widget_get(0), row, 0);
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), unlock_menu_label_format, text_get(unlock_menu_entries[row].x0));
        } else {
            unlock_menu_has_locked_row = 1;
            list_widget_set_row_state(list_widget_get(0), row, 1);
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, row), unlock_menu_label_format, text_get(0x1C8));
        }
    }
    if (unlock_menu_has_locked_row) {
        list_widget_select_row(list_widget_get(0), 1);
    }
}
/* localdecomp:end func_L01_0049C338 */
