#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_options_handle_buttons.h"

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
extern void pause_options_image_loader_stop(void);

/* localdecomp:start func_L01_00491DD0 */
extern PauseImageToc disc_toc[];
extern void *pause_options_image_buffer;
extern void *pause_options_image_work_buffer;
extern void *buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
/* Takes two pool buffers and gives them to image loader 0 for the pause options menu. */
void pause_options_image_loader_start(void) {
    pause_options_image_buffer = buffer_pool_take(0);
    pause_options_image_work_buffer = buffer_pool_take(0);
    image_loader_configure(image_loader_get(0), (s32)pause_options_image_buffer, (s32)pause_options_image_work_buffer, disc_toc->f4954, (s32)disc_toc->fX);
}
/* localdecomp:end func_L01_00491DD0 */

/* localdecomp:start func_L01_00491E28 */
extern void *pause_options_image_work_buffer;
extern void *pause_options_image_buffer;
extern void *image_loader_get(s32);
extern void buffer_pool_release(s32);
/* Shuts down image loader 0 and returns its two buffers to the pool. */
void pause_options_image_loader_stop(void) {
    ImageLoader *loader = ((ImageLoader * (*)(s32))image_loader_get)(0);
    loader->vt->fn(loader);
    buffer_pool_release((*(s32 *)&pause_options_image_buffer));
    buffer_pool_release((*(s32 *)&pause_options_image_work_buffer));
}
/* localdecomp:end func_L01_00491E28 */

/* localdecomp:start func_L01_00491E68 */
extern s32 pause_options_selected_row[2];
extern PauseMenuRow pause_options_rows_00491E68[];
extern MenuPadButtons *hero_pad_l01;
__asm__(".extern D_L01_001D52FC_00491E68, 16");
extern u8 D_L01_001D672C;
extern s32 gui_context_index(void);
extern void level_sound_play(s32, s32, s32);
extern s32 pause_menu_main_screen(void);
extern s32 pause_menu_exit_screen(void);
extern s32 pause_options_menu_get(s32);
extern s32 pause_menu_collection_screen(void);
extern s32 menu_106_get_screen(void);
extern void gui_screen_set_next(s32);
extern void gui_screen_set_stopped(s32);

/* Handles the pause options menu's buttons: Cross runs the selected row's action if enabled,
   Triangle goes to the pause main screen, Start or Select closes the menu, L2 and R2 switch to
   other screens. */
void pause_options_handle_buttons(s32 screen, s32 buttons) {
    PauseMenuRow *rows;
    s32 *selected_rows;

    if (buttons & 0x40) {
        selected_rows = pause_options_selected_row;
        rows = pause_options_rows_00491E68;
        if (rows[selected_rows[gui_context_index()]].b4 != 0 && pause_options_rows_00491E68[selected_rows[gui_context_index()]].fn != 0) {
            rows[selected_rows[gui_context_index()]].fn();
        } else {
            level_sound_play(5, 0, 0);
        }
    }
    if (buttons & 0x10) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_menu_main_screen());
        gui_screen_set_stopped(pause_options_menu_get(0));
    } else if (buttons & 0x900) {
        if (D_L01_001D672C == 0) {
            level_sound_play(4, 0, 0);
            gui_screen_set_next(pause_menu_exit_screen());
            gui_screen_set_stopped(pause_options_menu_get(0));
        }
    } else if (hero_pad_l01->w1C4 & 1) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(pause_menu_collection_screen());
        gui_screen_set_stopped(screen);
    } else if (hero_pad_l01->w1C4 & 2) {
        level_sound_play(4, 0, 0);
        gui_screen_set_next(menu_106_get_screen());
        gui_screen_set_stopped(screen);
    }
}
/* localdecomp:end func_L01_00491E68 */

/* localdecomp:start func_L01_00492028 */

extern s32 pause_options_selected_row[2];
extern s32 pause_options_previous_row[2];
extern s32 pause_options_help_delay;
extern E_002EB338 pause_options_rows[];
extern s32 gui_context_index(void);
extern s32 list_widget_get(s32);
extern s32 list_widget_selected_row(s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_visible(s32, s32);

/* Remembers the menu's selected row and, 30 frames after it changes, shows that row's help
   picture. */
void pause_options_update_help_picture(void)
{
    s32 context;

    pause_options_selected_row[gui_context_index()] = list_widget_selected_row(list_widget_get(0));
    context = gui_context_index();
    if (pause_options_previous_row[context] != pause_options_selected_row[gui_context_index()]) {
        pause_options_help_delay = 30;
    }
    if (pause_options_help_delay != 0) {
        if (--pause_options_help_delay == 0) {
            gui_element_set_sprite(0x1C0003, pause_options_rows[pause_options_selected_row[gui_context_index()]].unkC);
            gui_element_set_visible(0x1C0003, 1);
        }
    }
    pause_options_previous_row[gui_context_index()] = pause_options_selected_row[gui_context_index()];
}
/* localdecomp:end func_L01_00492028 */
