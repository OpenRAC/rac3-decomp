#include "common.h"
#include "version.h"
#include "names/us/boot_elf.h"
#include "structs/boot_elf_records.h"
#include "structs/globals_ui.h"
#include "structs/frontbin_records.h"
#include "structs/globals_system.h"

/*
 * NTSC-U version of `options_refresh_values` in src/boot_elf/text/ui/options_list_setup.c: one
 * more row (`video_wide_buffer_us`), the rows and the table 0x20 further on.
 */
/* localdecomp:start func_U_003B6220 */
#ifdef VERSION_ASIA
extern u8 options_value_texts_us[];
extern s32 D_00143950_003B6220[];
extern char options_cell_format_us[];
extern char options_label_format_us[];
extern s32 D_001D5520_003B6220;
__asm__(".extern D_001D5520_003B6220, 16");
extern struct OptionsListRows options_list_rows_us[];
extern s32 text_get();
extern void libc_sprintf();
extern s32 *list_widget_get(s32);
extern s32 language_name_text_id(void);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 gui_element_set_text_by_id(s32, s32);

extern s32 options_list_rows_near[2];
__asm__(".extern options_list_rows_near, 8");

#define OPTION_ROWS ((struct OptionsListRows *)options_list_rows_near)
void options_refresh_values(void) {
    s32 i = 0;
    u8 *base = options_value_texts_us;
    struct GameSettingsB *b = (struct GameSettingsB *)D_00143950_003B6220;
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
        libc_sprintf(p1, fmt, text_get(BY_VERSION(0, b->unk_00[6], D_001D5520_003B6220) ? yes : no));
    ((s32 (*)())libc_sprintf)(p2, fmt, text_get(b->unk_08 ? 0x237 : 0x236));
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
    gui_element_set_text_by_id(0x1C0004, text_get(0x1EBD));
}
#else
typedef struct {
    /* 0x00 */ s32 a, b, c, d;
} E_U_003B6220;
extern E_U_003B6220 D_U_0037F8B0[];
extern s32 language_name_text_id(void);
extern s32 list_widget_cell(void *, s32, s32);
extern s32 gui_element_set_text_by_id(s32, s32);
extern s32 *list_widget_get(s32);
extern s32 text_get();
extern void libc_sprintf();
extern u8 options_value_texts_us[];
extern char options_label_format_us[];
extern char options_cell_format_us[];
extern s32 display_is_50hz_us[];
__asm__(".extern D_001D5520, 16");
extern s32 video_wide_buffer_us;

/* Refreshes the option list: formats the four current settings as text, writes each row's label
   and value into the list cells and sets the hint text. */
void options_refresh_values(void) {
    s32 i = 0;
    u8 *base = options_value_texts_us;
    struct DisplayIs50hz *b = (struct DisplayIs50hz *)display_is_50hz_us;
    char *fmt = options_cell_format_us;
    s32 yes = 0x175;
    s32 no;
    u8 *p1 = base + 0x20;
    u8 *p2 = base + 0x40;
    u8 *p3 = base + 0x60;
    E_U_003B6220 *e;
    u8 *p;
    void *text;
    libc_sprintf(base, fmt, text_get(b->unk_AD == 0 ? 0x176 : yes));
    no = 0x176;
    ((s32 (*)())libc_sprintf)(p1, fmt, text_get(video_wide_buffer_us ? yes : no));
    libc_sprintf(p2, fmt, text_get(b->unk_06 ? yes : no));
    libc_sprintf(p3, fmt, text_get(b->unk_08 ? 0x237 : 0x236));
    ((s32 (*)())libc_sprintf)(base + 0x80, fmt, text_get(language_name_text_id()));
    e = D_U_0037F8B0;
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
#endif
/* localdecomp:end func_U_003B6220 */
