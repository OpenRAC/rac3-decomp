#include "common.h"
#include "version.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/mp_widgets.h"
#include "structs/globals_ui.h"

/* declared by functions of L39_006C99F0.c, which this file was cut from */
s32 level_sound_play_now(s32, s32, s32);
extern struct MpMenuManager *mp_menu_manager;

/* localdecomp:start func_L39_006CA6C8 */
extern u8 mp_titled_list_methods[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* Restore the Titled List method table and call the base destructor with the supplied flags. */
void mp_titled_list_destroy(struct MpErrorDialogScreen2 *screen, s32 flags)
{
    screen->unk_60 = mp_titled_list_methods;
    mp_menu_destroy(screen, flags);
}
/* localdecomp:end func_L39_006CA6C8 */

/* localdecomp:start func_L39_006CA6F0 */
extern f32 D_001DE21C_sda;
extern f32 D_001DE220_sda;
extern f32 D_001DE224_sda;
extern f32 D_001DE228_sda;
extern f32 D_001DE22C_sda;
extern void mp_menu_elements_create(void *a0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);

/*
 * Create the shared frame and highlight elements for Titled List. Same shape as
 * `mp_two_choice_frame` (task 4); constants from the $gp slots 0x196C..0x197C.
 */
void mp_titled_list_frame(void *screen)
{
    s32 scratch[4];
    mp_menu_elements_create(screen, D_001DE21C_sda, D_001DE220_sda, D_001DE224_sda, D_001DE228_sda, D_001DE22C_sda, scratch, scratch, scratch, scratch, scratch);
}
/* localdecomp:end func_L39_006CA6F0 */

/* localdecomp:start func_L39_006CA730 */
#ifdef VERSION_KR
__asm__(".extern D_001DE230_sda, 4");
__asm__(".extern D_001DE234_sda, 4");
__asm__(".extern D_001DE238_sda, 4");
__asm__(".extern D_001DE23C_sda, 4");
__asm__(".extern D_001DE240_sda, 4");
__asm__(".extern D_001DE244_sda, 4");
__asm__(".extern D_001DE248_sda, 4");
__asm__(".extern D_001DE24C_sda, 4");
__asm__(".extern D_001DE250_sda, 4");
#endif
extern f32 D_001DE230_sda;
extern f32 D_001DE234_sda;
extern f32 D_001DE238_sda;
extern f32 D_001DE23C_sda;
extern f32 D_001DE240_sda;
extern f32 D_001DE244_sda;
extern f32 D_001DE248_sda;
extern f32 D_001DE24C_sda;
extern f32 D_001DE250_sda;
void mp_menu_slot_push(s32);
void mp_menu_enter(void *);
void mp_menu_row_bars_set(void *, s32, s32, s32, f32, f32, f32, f32);
void mp_menu_highlight_set(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
void mp_titled_list_select(void *, s32);

typedef struct TitledListWidgetMethods {
    u8 pad[0x20];
    void (*changeState)(void *, s32, s32);
    u8 pad24[0x40 - 0x24];
    void (*setFont)(void *, s32);
    void (*setTextOffset)(void *, s32, void *, f32, f32);
    void (*setAlignment)(void *, s32, s32);
    void (*setFlags)(void *, s32, s32);
} TitledListWidgetMethods;

typedef struct TitledListWidget {
    u8 pad[0x60];
    TitledListWidgetMethods *methods;
} TitledListWidget;

typedef struct TitledListScreen {
    u8 pad[0x110];
    TitledListWidget *items[7];
    u8 pad12C[0x6B0 - 0x12C];
    s32 selection;
    u8 cancelled;
} TitledListScreen;

/*
 * Screen 37 (Titled List). Style six rows, clear the cancel flag and display the initial
 * selection.
 */
void mp_titled_list_open(TitledListScreen *screen)
{
    TitledListWidget **row;
    f32 top;
    s32 i;

    mp_menu_slot_push(0x2E0000);
    mp_menu_enter(screen);
    top = D_001DE234_sda + ((D_001DE23C_sda - D_001DE240_sda) * -2.5f) / 7.0f;
    mp_menu_row_bars_set(screen, 0, 6, 0x332299DE, D_001DE230_sda, top + D_001DE244_sda,
                      (D_001DE234_sda + ((D_001DE23C_sda - D_001DE240_sda) * -1.5f) / 7.0f) - top, D_001DE238_sda - D_001DE240_sda);
    mp_menu_highlight_set(screen, 0, 3, 3, 1.5f, 1.5f, D_001DE238_sda - D_001DE240_sda, D_001DE248_sda, D_001DE24C_sda, D_001DE250_sda);
    screen->items[0]->methods->setFlags(screen->items[0], 0x40, 1);
    screen->items[0]->methods->changeState(screen->items[0], 1, 0);
    screen->items[0]->methods->setTextOffset(screen->items[0], 1, screen->items[0], D_001DE238_sda - D_001DE240_sda, 0.0f);
    row = &screen->items[1];
    for (i = 5; i >= 0; i--) {
        (*row)->methods->setFont(*row, 1);
        (*row)->methods->setAlignment(*row, 1, 3);
        row++;
    }
    screen->cancelled = 0;
    mp_titled_list_select(screen, screen->selection);
}
/* localdecomp:end func_L39_006CA730 */

/* localdecomp:start func_L39_006CA8C8 */
extern void mp_menu_close(void *);
extern void mp_titled_list_close(void *);

extern void mp_menu_slot_pop();
/* Pop the GUI slot and close the Titled List widgets. */
void mp_titled_list_close(void *screen) {
    mp_menu_slot_pop(screen);
    mp_menu_close(screen);
}
/* localdecomp:end func_L39_006CA8C8 */

/* localdecomp:start func_L39_006CA8F8 */
__asm__(".extern D_L39_00247914, 16");
extern f32 D_001DE254_sda;
void mp_profile_editor_set_preview_clip(s32 a, s32 b, s32 c, s32 d, s32 e);
s32 level_sound_play_now(s32, s32, s32);
void mp_titled_list_up(void *);
void mp_titled_list_down(void *);
s32 mp_menu_input(void *, s32);
void mp_menu_highlight_move(void *, s32, s32, s32, f32, f32);

typedef struct {
    /* 0x000 */ u8 pad[0x110];
    /* 0x110 */ u8 *items[0x60];
    /* 0x290 */ s32 focus;
} TitledListScreen4;

/*
 * Scroll through the choices. Accept closes the dialog and Back records cancellation before normal
 * input handling. Return 1 for a handled event, 0 otherwise.
 */
s32 mp_titled_list_input(struct MpTitledListScreen *screen, s32 event)
{
    f32 position[2];
    struct MpWidget *widget;
    s32 arrows;

    mp_profile_editor_set_preview_clip(1, 0, 0x190, 0, 0x82);
    if (event == 1) {
        level_sound_play_now(3, 0, 0);
        mp_titled_list_up(screen);
        return 1;
    }
    if (event == 2) {
        level_sound_play_now(3, 0, 0);
        mp_titled_list_down(screen);
        return 1;
    }
    if (event == 7 KOREA_ONLY(|| event == 6)) {
        level_sound_play_now(4, 0, 0);
        mp_menu_manager->goto_id = 0x2C;
        return 1;
    }
    if (event == 5) {
        screen->unk_6B4 = 1;
    }
    if (mp_menu_input(screen, event)) {
        return 1;
    }
    widget = (struct MpWidget *)((TitledListScreen4 *)screen)->items[screen->state];
    widget->vtable->get_position(widget, &position[0], &position[1]);
    arrows = 0;
    if (screen->unk_6B0 > 0) {
        arrows |= 1;
    }
    if (screen->unk_6B0 < screen->unk_6A8 - 1) {
        arrows |= 2;
    }
    mp_menu_highlight_move(screen, arrows, 3, 3, D_001DE230_sda, position[1] + D_001DE254_sda);
    return 0;
}
/* localdecomp:end func_L39_006CA8F8 */
