#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_options_menu_list_create.h"

typedef struct {
    s32 pad[3];
    s32 val;
} S_48DA70;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6EC0 - 0x4958];
    u8 fX[1];
} PauseImageToc;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} E_002EB338;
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

/* declared by functions of L01_00491A30.c, which this file was cut from */
extern s32 list_widget_get(s32);

/* localdecomp:start func_L01_00492140 */
typedef struct {
    s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14;
    f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4];
} ListWidgetDesc;
extern PauseMenuRow pause_options_rows[];
extern s32 D_L01_001D8E08;
extern s32 D_L01_001D8E0C;
extern s32 D_L01_001D8E10;
extern s32 D_L01_001D8E14;
__asm__(".extern D_L01_001D8E08, 4");
__asm__(".extern D_L01_001D8E0C, 4");
__asm__(".extern D_L01_001D8E10, 4");
__asm__(".extern D_L01_001D8E14, 4");
extern f32 pause_options_menu_top_y;
extern f32 pause_options_menu_row_spacing;
__asm__(".extern D_L01_001D8E3C, 4");
__asm__(".extern D_L01_001D8E40, 4");
extern s32 level_current;
extern char pause_options_menu_label_format[];
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern void list_widget_setup(s32, ListWidgetDesc *);
extern void list_widget_set_highlight(s32, s32, f32, f32, f32, f32, f32);
extern void list_widget_set_rect(s32, f32, f32, f32, f32);
extern void list_widget_set_panel_style(s32, s32, f32, f32, f32);
extern char *list_widget_cell(s32, s32, s32);
extern s32 text_get(s32);
extern int libc_sprintf(char *, char *, ...);
extern void list_widget_set_row_state(s32, s32, s32);

/* layout as frontbin's func_003B5D70 (same menu setup) */
void pause_options_menu_list_create(void) {
    ListWidgetDesc desc;
    s32 row_count = 0;
    s32 cell_row = 0;
    s32 j;
    s32 hidden;
    f32 center_x;
    f32 width;

    D_L01_001D8E10 = -1;
    D_L01_001D8E14 = -1;
    D_L01_001D8E08 = -1;
    D_L01_001D8E0C = -1;
    while (pause_options_rows[row_count].w0 > 0) {
        switch (pause_options_rows[row_count].w0) {
        case 0x507: D_L01_001D8E10 = row_count; break;
        case 0x18D: D_L01_001D8E14 = row_count; break;
        case 0x18E: D_L01_001D8E08 = row_count; break;
        case 0x148: D_L01_001D8E0C = row_count; break;
        }
        row_count++;
    }
    if (level_current == 0x18) {
        pause_options_rows[0].b4 = 0;
    } else {
        pause_options_rows[0].b4 = 1;
    }
    center_x = 0.500369f;
    width = 0.816536f;
    desc.f0 = pause_menu_list_buffer_size();
    desc.f4 = save_screen_text_buffer(0);
    desc.f8 = 0x14;
    desc.fC = row_count;
    desc.f10 = row_count < 7 ? row_count : 6;
    desc.f14 = 1;
    desc.f18 = 1.0f;
    desc.f1C = pause_options_menu_top_y;
    desc.f20 = pause_options_menu_row_spacing;
    desc.a24[0] = 0.5f;
    desc.a24[1] = 1.0f;
    desc.a24[2] = 1.0f;
    desc.a24[3] = 1.0f;
    desc.a34[0] = 0.795206f;
    desc.a34[1] = 0.0f;
    desc.a34[2] = 0.0f;
    desc.a34[3] = 0.0f;
    desc.a44[0] = 0.0f;
    desc.a44[1] = 0.0f;
    desc.a44[2] = 0.0f;
    desc.a44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &desc);
    list_widget_set_highlight(list_widget_get(0), 0, center_x, width, 0.045f, 0.0425f, 0.35f);
    list_widget_set_rect(list_widget_get(0), center_x, 0.698703f, width, 0.314706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.033f, 0.00666f, 0.03f);
    for (j = 0; j < row_count; j++) {
        libc_sprintf(list_widget_cell(list_widget_get(0), 0, cell_row++), pause_options_menu_label_format, text_get(pause_options_rows[j].w0));
        hidden = !pause_options_rows[j].b4;
        list_widget_set_row_state(list_widget_get(0), j, hidden);
    }
}
/* localdecomp:end func_L01_00492140 */
