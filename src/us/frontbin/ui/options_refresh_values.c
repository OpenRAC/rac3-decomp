#include "common.h"
#include "version.h"
#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"
#include "structs/globals_ui.h"
#include "structs/globals_system.h"

/*
 * NTSC-U version of `options_refresh_values` in src/frontbin/ui/options_build_list.c: one more
 * line, D_001D5520 yes/no, and the fifth line at base + 0x80.
 */
/* localdecomp:start func_U_003B0A60 */
extern u8 options_value_texts_us[];
extern s32 D_00143950_003B0A60[];
extern char options_cell_format_us[];
extern char options_label_format_us[];
extern s32 D_001D5520_003B0A60;
__asm__(".extern D_001D5520_003B0A60, 16");
extern struct OptionsListRows options_list_rows_us[];
extern s32 text_get();
extern void libc_sprintf();
extern s32 *list_widget_get(s32);
extern s32 language_name_text_id(void);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 gui_element_set_text_by_id(s32, s32);

/* The rows are near $gp in the Asian versions, where the table is small. */
#ifdef VERSION_ASIA
extern s32 options_list_rows_near[2];
__asm__(".extern options_list_rows_near, 8");

#define OPTION_ROWS ((struct OptionsListRows *)options_list_rows_near)
#else
#define OPTION_ROWS options_list_rows_us
#endif
/* Refreshes the option list: formats the four current settings as text, writes each row's label
   and value into the list cells and sets the hint text. */
void options_refresh_values(void) {
    s32 i = 0;
    u8 *base = options_value_texts_us;
    struct GameSettingsB *b = (struct GameSettingsB *)D_00143950_003B0A60;
    char *fmt = options_cell_format_us;
    s32 yes = 0x175;
    s32 no;
    u8 *p1 = base + 0x20;
    u8 *p2 = base + 0x40;
    u8 *p3 = base + 0x60;
    struct OptionsListRows *e;
    u8 *p;
    void *text;
    libc_sprintf(base, fmt, text_get(b->unk_AD == 0 ? 0x176 : yes));
    no = 0x176;
#ifdef VERSION_ASIA
    /* These versions have no language row; Japan has no display mode row, Korea no row after it. */
    libc_sprintf(p1, fmt, text_get(BY_VERSION(0, b->unk_00[6], D_001D5520_003B0A60) ? yes : no));
    ((s32 (*)())libc_sprintf)(p2, fmt, text_get(b->unk_08 ? 0x237 : 0x236));
#else
    ((s32 (*)())libc_sprintf)(p1, fmt, text_get(D_001D5520_003B0A60 ? yes : no));
    libc_sprintf(p2, fmt, text_get(b->unk_00[6] ? yes : no));
    libc_sprintf(p3, fmt, text_get(b->unk_08 ? 0x237 : 0x236));
    ((s32 (*)())libc_sprintf)(options_value_texts_us + 0x80, fmt, text_get(language_name_text_id()));
#endif
#ifdef VERSION_ASIA
    if (OPTION_ROWS[0].unk_00) {
      p = base;
      do {
        text = (void *)list_widget_cell(list_widget_get(0), 0, i);
        libc_sprintf(text, options_label_format_us, text_get(OPTION_ROWS[i].unk_00));
        text = (void *)list_widget_cell(list_widget_get(0), 1, i);
        i++;
        ((s32 (*)())libc_sprintf)(text, options_cell_format_us, p);
        p += 0x20;
      } while (OPTION_ROWS[i].unk_00);
    }
#else
    e = options_list_rows_us;
    if (e->unk_00) {
      p = base;
      do {
        text = (void *)list_widget_cell(list_widget_get(0), 0, i);
        libc_sprintf(text, options_label_format_us, text_get(e->unk_00));
        e++;
        text = (void *)list_widget_cell(list_widget_get(0), 1, i);
        i++;
        ((s32 (*)())libc_sprintf)(text, options_cell_format_us, p);
        p += 0x20;
      } while (e->unk_00);
    }
#endif
    gui_element_set_text_by_id(0x1C0004, text_get(0x1EBD));
}
/* localdecomp:end func_U_003B0A60 */
