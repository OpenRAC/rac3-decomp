#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 w0;
    u8 b4;
    u8 pad5[3];
    void (*fn)(void);
    s32 wC;
} PauseMenuRow;
typedef struct {
    u8 pad0[0x1C4];
    s32 w1C4;
} MenuPadButtons;
typedef struct O_490778 O_490778;
typedef struct {
    u8 pad0[12];
    void (*fn)(O_490778 *);
} V_490778;
struct O_490778 {
    u8 pad0[4];
    V_490778 *vt;
};

/* declared by functions of L01_00492C80.c, which this file was cut from */
extern PauseMenuRow pause_list_menu_rows[];
extern s32 list_widget_get(s32);

/* localdecomp:start func_L01_004931E0 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } ListWidgetDesc;
typedef struct { u8 pad0[0x25E4]; u8 f25E4; } H_004931E0;
extern f32 pause_list_menu_top_y;
extern f32 pause_list_menu_row_spacing;
__asm__(".extern D_L01_001D8E80, 4");
__asm__(".extern D_L01_001D8E84, 4");
extern char pause_list_menu_label_format[];
extern H_004931E0 hero;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 level_visited[] __attribute__((section(".sdata")));
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern void list_widget_setup(s32, ListWidgetDesc *);
extern void list_widget_set_highlight_with_offset(s32, f32, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(s32, f32, f32, f32, f32);
extern void list_widget_set_panel_style(s32, s32, f32, f32, f32);
extern s32 challenge_mode_active(void);
extern void list_widget_set_row_state(s32, s32, s32);
extern char *text_get(s32);
extern char *list_widget_cell(s32, s32, s32);
extern s32 libc_sprintf(char *, char *, ...);

/* Sets up the `pause_list_menu_rows` menu's list and writes its rows. Row text 0x526 shows a replacement
   text outside challenge mode and is disabled on two levels until a flag is set; row 0x139E is
   disabled while hero +0x25E4 is nonzero. */
void pause_list_menu_list_create(void) {
    ListWidgetDesc desc;
    s32 row_count;
    s32 cell_row;
    s32 j;

    cell_row = 0;
    for (row_count = 0; pause_list_menu_rows[row_count].w0 > 0; row_count++)
        ;
    desc.f0 = pause_menu_list_buffer_size();
    desc.f4 = save_screen_text_buffer(0);
    desc.f8 = 0x14;
    desc.fC = 4;
    desc.f10 = 4;
    desc.f14 = 1;
    desc.f18 = 1.0f;
    desc.f1C = pause_list_menu_top_y;
    desc.f20 = pause_list_menu_row_spacing;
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
    list_widget_set_highlight_with_offset(list_widget_get(0), 0.500369012f, 0.816536009f, 0.0649999976f, 0.00824999996f, 0.0425000004f, 0.349999994f, 0);
    list_widget_set_rect(list_widget_get(0), 0.500369012f, 0.698702991f, 0.816536009f, 0.304706007f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.0329999998f, 0.00665999996f, 0.0299999993f);
    for (j = 0; j < row_count; j++) {
        if (pause_list_menu_rows[j].w0 == 0x526 && !challenge_mode_active()) {
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, cell_row), pause_list_menu_label_format, text_get(0x16F));
            list_widget_set_row_state(list_widget_get(0), cell_row, 1);
        } else {
            pause_list_menu_rows[j].b4 = 1;
            libc_sprintf(list_widget_cell(list_widget_get(0), 0, cell_row), pause_list_menu_label_format, text_get(pause_list_menu_rows[j].w0));
            if (pause_list_menu_rows[j].w0 == 0x526) {
                if ((level_current == 0x17 && level_visited[13] == 0) || (level_current == 0x1B && level_visited[28] == 0)) {
                    pause_list_menu_rows[j].b4 = 0;
                    list_widget_set_row_state(list_widget_get(0), cell_row, 1);
                }
            }
        }
        if (pause_list_menu_rows[j].w0 == 0x139E && hero.f25E4 != 0) {
            pause_list_menu_rows[j].b4 = 0;
            list_widget_set_row_state(list_widget_get(0), cell_row, 1);
        }
        cell_row++;
    }
}
/* localdecomp:end func_L01_004931E0 */
