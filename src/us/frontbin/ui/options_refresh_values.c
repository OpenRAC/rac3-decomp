#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U counterpart of func_003B6018 (src/frontbin/3B5D70.c): one more line, D_001D5520 yes/no, and the fifth line at base + 0x80 */
/* localdecomp:start func_U_003B0A60 */
typedef struct { s32 a, b, c, d; } OptionRow;
extern u8 options_value_texts_us[];
extern s32 D_00143950_003B0A60[];
extern char options_cell_format_us[];
extern char options_label_format_us[];
extern s32 D_001D5520_003B0A60;
__asm__(".extern D_001D5520_003B0A60, 16");
extern OptionRow options_list_rows_us[];
extern s32 text_get();
extern void libc_sprintf();
extern s32 *list_widget_get(s32);
extern s32 language_name_text_id(void);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 gui_element_set_text_by_id(s32, s32);

void options_refresh_values(void) {
    s32 i = 0;
    u8 *base = options_value_texts_us;
    u8 *b = (u8 *)D_00143950_003B0A60;
    char *fmt = options_cell_format_us;
    s32 yes = 0x175;
    s32 no;
    u8 *p1 = base + 0x20;
    u8 *p2 = base + 0x40;
    u8 *p3 = base + 0x60;
    OptionRow *e;
    u8 *p;
    void *text;
    libc_sprintf(base, fmt, text_get(b[0xAD] == 0 ? 0x176 : yes));
    no = 0x176;
    ((s32 (*)())libc_sprintf)(p1, fmt, text_get(D_001D5520_003B0A60 ? yes : no));
    libc_sprintf(p2, fmt, text_get(b[6] ? yes : no));
    libc_sprintf(p3, fmt, text_get(*(s32 *)(b + 8) ? 0x237 : 0x236));
    ((s32 (*)())libc_sprintf)(options_value_texts_us + 0x80, fmt, text_get(language_name_text_id()));
    e = options_list_rows_us;
    if (e->a) {
      p = base;
      do {
        text = (void *)list_widget_cell(list_widget_get(0), 0, i);
        libc_sprintf(text, options_label_format_us, text_get(e->a));
        e++;
        text = (void *)list_widget_cell(list_widget_get(0), 1, i);
        i++;
        ((s32 (*)())libc_sprintf)(text, options_cell_format_us, p);
        p += 0x20;
      } while (e->a);
    }
    gui_element_set_text_by_id(0x1C0004, text_get(0x1EBD));
}
/* localdecomp:end func_U_003B0A60 */
