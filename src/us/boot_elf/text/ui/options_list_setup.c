#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/globals_ui.h"

/* NTSC-U version of `options_build_list`: (boot_elf): 0.0847467 -> 0.06356. */
#include "common.h"
#include "structs/ui_types.h"


extern void options_build_list();
extern void *menu_buffer(s32);
typedef struct {
    /* 0x00 */ s32 a, b, c, d;
} OptionRow;
extern OptionRow D_U_0037F8B0[];


extern void libc_sprintf();
extern s32 D_U_001D89F0;
extern s32 D_U_001D89F4;
extern s32 D_U_001D89F8;
extern s32 D_U_001D89FC;
extern f32 options_label_column_x_us;
extern f32 options_value_column_x_us;
extern f32 options_label_column_width_us;
extern char options_cell_format_us[];
extern s32 *list_widget_get(s32);
extern s32 list_widget_setup();
extern void list_widget_set_highlight(s32 *arg0, float float1, float float2, float float3, float float4, float float5);
extern void list_widget_set_rect(void *, f32, f32, f32, f32);
extern void list_widget_set_panel_style(void *, s32, f32, f32, f32);
extern void list_widget_set_column_alignment();
extern s32 func_U_003BA110_003B6128(void *, s32, s32);
extern s32 text_get();
/* localdecomp:start func_U_003B5F78 */
#ifdef VERSION_ASIA
extern s32 func_003BA1E8(void *, s32, s32);
__asm__(".extern D_U_001D89F0, 4");
__asm__(".extern D_U_001D89F4, 4");
__asm__(".extern D_U_001D89F8, 4");
__asm__(".extern D_U_001D89FC, 4");
__asm__(".extern D_U_001D8A08, 4");
__asm__(".extern D_U_001D8A0C, 4");
__asm__(".extern D_U_001D8A10, 4");
extern s32 options_list_rows_near[2];
__asm__(".extern options_list_rows_near, 8");

#define OPTION_ROWS ((struct OptionsListRows *)options_list_rows_near)
void options_build_list(void) {
    OptionListLayout s;
    s32 n, i, j;
    f32 c1 = 0.572f;
    f32 c2 = BY_VERSION(0.0635600016f, 0.08474667f, 0.10593334f);
    struct OptionsListRows *rows = OPTION_ROWS;
    i = 0;
    D_U_001D89F8 = -1;
    D_U_001D89FC = -1;
    D_U_001D89F0 = -1;
    D_U_001D89F4 = -1;
    for (n = 0; rows[n].unk_00 > 0; n++);
    s.unk_00 = 0x9000;
    s.unk_04 = (s32)menu_buffer(4);
    s.unk_08 = 0x14;
    s.row_count = n;
    s.unk_10 = n < 7 ? n : 6;
    s.unk_14 = 2;
    s.unk_18 = 1.0f;
    s.unk_1C = c1;
    s.unk_20 = c2;
    s.unk_24[0] = options_label_column_x_us;
    s.unk_24[1] = options_value_column_x_us;
    s.unk_24[2] = 1.0f;
    s.unk_24[3] = 1.0f;
    s.unk_34[0] = options_label_column_width_us;
    s.unk_34[1] = options_value_column_x_us - options_label_column_x_us - options_label_column_width_us;
    s.unk_34[2] = 0.0f;
    s.unk_34[3] = 0.0f;
    s.unk_44[0] = 0.0f;
    s.unk_44[1] = 0.0f;
    s.unk_44[2] = 0.0f;
    s.unk_44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &s);
    ((void (*)(void *, s32, f32, f32, f32, f32, f32))list_widget_set_highlight)(list_widget_get(0), 0, 0.500369f, 0.816536f, 0.045f, 0.0425f, 0.35f);
    list_widget_set_rect(list_widget_get(0), 0.500369f, 0.698703f, 0.816536f, 0.314706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.033f, 0.00666f, 0.03f);
    list_widget_set_column_alignment(list_widget_get(0), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(0), 1, 2, 3);
    for (j = 0; j < n; j++) {
        libc_sprintf(func_003BA1E8(list_widget_get(0), 0, i++), options_cell_format_us, text_get(rows[j].unk_00));
    }
}
#else
/* the copy of the equivalent routine */
__asm__(".extern D_U_001D89F0, 4");
__asm__(".extern D_U_001D89F4, 4");
__asm__(".extern D_U_001D89F8, 4");
__asm__(".extern D_U_001D89FC, 4");
__asm__(".extern D_U_001D8A08, 4");
__asm__(".extern D_U_001D8A0C, 4");
__asm__(".extern D_U_001D8A10, 4");
/* Sets up the two-column option list widget: up to six visible rows, its layout, colors and
   column alignment, and the label of each row from the `options_list_rows` table. */
void options_build_list(void) {
    OptionListLayout s;
    s32 n, i, j;
    f32 c1 = 0.572f;
    f32 c2 = 0.0635600016f;
    i = 0;
    D_U_001D89F8 = -1;
    D_U_001D89FC = -1;
    D_U_001D89F0 = -1;
    D_U_001D89F4 = -1;
    for (n = 0; D_U_0037F8B0[n].a > 0; n++);
    s.unk_00 = 0x9000;
    s.unk_04 = (s32)menu_buffer(4);
    s.unk_08 = 0x14;
    s.row_count = n;
    s.unk_10 = n < 7 ? n : 6;
    s.unk_14 = 2;
    s.unk_18 = 1.0f;
    s.unk_1C = c1;
    s.unk_20 = c2;
    s.unk_24[0] = options_label_column_x_us;
    s.unk_24[1] = options_value_column_x_us;
    s.unk_24[2] = 1.0f;
    s.unk_24[3] = 1.0f;
    s.unk_34[0] = options_label_column_width_us;
    s.unk_34[1] = options_value_column_x_us - options_label_column_x_us - options_label_column_width_us;
    s.unk_34[2] = 0.0f;
    s.unk_34[3] = 0.0f;
    s.unk_44[0] = 0.0f;
    s.unk_44[1] = 0.0f;
    s.unk_44[2] = 0.0f;
    s.unk_44[3] = 0.0f;
    list_widget_setup(list_widget_get(0), &s);
    ((void (*)(void *, s32, f32, f32, f32, f32, f32))list_widget_set_highlight)(list_widget_get(0), 0, 0.500369f, 0.816536f, 0.045f, 0.0425f, 0.35f);
    list_widget_set_rect(list_widget_get(0), 0.500369f, 0.698703f, 0.816536f, 0.314706f);
    list_widget_set_panel_style(list_widget_get(0), 1, 0.033f, 0.00666f, 0.03f);
    list_widget_set_column_alignment(list_widget_get(0), 0, 1, 3);
    list_widget_set_column_alignment(list_widget_get(0), 1, 2, 3);
    for (j = 0; j < n; j++) {
        libc_sprintf(func_U_003BA110_003B6128(list_widget_get(0), 0, i++), options_cell_format_us, text_get(D_U_0037F8B0[j].a));
    }
}
#endif
/* localdecomp:end func_U_003B5F78 */
