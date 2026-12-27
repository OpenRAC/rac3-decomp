#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_gui_construct_mp.h"

/* localdecomp:start func_L39_00606D28 */
extern u8 *level_bar_widget_construct(u8 *);
extern u8 *weapon_panel_construct(u8 *);
extern void message_box_construct(u8 *);

/* from the boot code's `hud_gui_construct` (same shape, other callees) */
/* Constructor of the multiplayer in-game GUI: four sets of 26 bar widgets, one more bar, four
   weapon panels and five message boxes. Returns the object. */
u8 *hud_gui_construct_mp(u8 *hud) {
    u8 *item; u8 *bar_set; s32 i, j, k;
    bar_set = hud;
    for (j = 3; j != -1; j--) {
        item = bar_set;
        for (k = 25; k != -1; k--) { level_bar_widget_construct(item); item += 0x3C; }
        bar_set += 0x618;
    }
    level_bar_widget_construct(hud + 0x1860);
    item = hud + 0x18A0;
    for (i = 3; i != -1; i--) { weapon_panel_construct(item); item += 0xB50; }
    item = hud + 0x45E0;
    for (i = 3; i != -1; i--) { message_box_construct(item); item += 0x230; }
    message_box_construct(hud + 0x4EA0);
    return hud;
}
/* localdecomp:end func_L39_00606D28 */

/* localdecomp:start func_L39_00606E40 */
extern s32 widget3d_archive_find(u8 *, s32);
extern void bar_widget_init(void *, s32, s32, s32, s32);
extern void widget_set_height(void *, s32);
extern void bar_widget_set_max(void *, s32);
extern void front_bar_widget_set_value(void *, s32);
extern void widget_set_color_pair(void *, s32, s32);
extern void widget_set_color_pair2(void *, s32, s32);
extern void hud_widget_set_tint(void *, s32);
extern void func_L01_004CD620(void *, s32);
extern void quick_select_init_mp(void *, s32, s32);
extern void message_box_init_mp(void *, s32);
extern u8 *mp_hud_gui;
__asm__(".extern D_L39_00242A50, 16");
extern s32 current_level_mp;
__asm__(".extern D_L39_002412DC, 16");
extern s32 D_L39_002456C8[];

typedef struct {
    /* 0x0000 */ u8 pad_00[0x189C];
    /* 0x189C */ s32 unk_189C;
} HudGuiConstructMpHud;


typedef struct {
    /* 0x0000 */ u8 pad[0x50D0];
    /* 0x50D0 */ s32 a[4];
    /* 0x50E0 */ s32 b[4];
} MpHudBoxModels;
/*
 * Initializes the multiplayer GUI: looks up the two box frame models for each of four players and,
 * except on level 39, sets up their bar widgets, quick select menus and message boxes. Stores the
 * pool.
 */
void hud_gui_init_mp(u8 *hud, s32 gui, s32 pool) {
    MpHudBoxModels *models = (MpHudBoxModels *)hud;
    s32 player, j;
    u32 k;
    u8 *bar;

    for (player = 0; player < 4; player++) {
        models->a[player] = widget3d_archive_find(mp_hud_gui + 0x7090, 0xC);
        models->b[player] = widget3d_archive_find(mp_hud_gui + 0x7090, 0xD);
    }
    if (current_level_mp != 39) {
        for (j = 0; j < 4; j++) {
            bar = hud + j * 0x618;
            for (k = 0; k < 26; k++) {
                bar_widget_init(bar, 0x16, 1, (s32)D_L39_002456C8, pool);
                widget_set_height(bar, 5);
                bar_widget_set_max(bar, 100);
                front_bar_widget_set_value(bar, 0);
                widget_set_color_pair(bar, 0x706EC8FF, 0x706EC8FF);
                widget_set_color_pair2(bar, 0x80808080, 0x80808080);
                ((void (*)(void *, u32))hud_widget_set_tint)(bar, 0x80000000);
                func_L01_004CD620(bar, 1);
                bar += 0x3C;
            }
            quick_select_init_mp(hud + (j * 0xB50 + 0x18A0), gui, pool);
            message_box_init_mp(hud + (j * 0x230 + 0x45E0), pool);
        }
    }
    ((HudGuiConstructMpHud *)hud)->unk_189C = pool;
}
/* localdecomp:end func_L39_00606E40 */
