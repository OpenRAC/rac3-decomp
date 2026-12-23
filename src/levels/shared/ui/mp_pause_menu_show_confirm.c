#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/mp_pause_menu_show_confirm.h"

/* declared by functions of L39_005E31D8.c, which this file was cut from */
extern s32 gui_context_index(void);
extern void mp_request_slot_hold(s32, s32);
extern void mp_screen_fade_set(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern void func_L01_00353C80(s32);
extern void func_L01_00353C80(s32 a0);

/* localdecomp:start func_L39_005E4000 */
typedef struct {
    s32 id;
    u8 pad[12];
} E_005E1A90;
extern u8 mp_pause_confirm_open[8];
extern E_005E1A90 mp_pause_menu_items[];
extern s32 gui_context_index(void);
extern void gui_element_set_flags(s32, s32, s32);
/* Switches the pause menu to its confirmation prompt: shows the items with ids 0xD0013 to
   0xD0015, hides the others and the highlight bar. */
void mp_pause_menu_show_confirm(void) {
    s32 i;
    mp_pause_confirm_open[gui_context_index()] = 1;
    for (i = 0; i < 6; i++) {
        if ((u32)(mp_pause_menu_items[i].id - 0xD0013) < 3) {
            gui_element_set_flags(mp_pause_menu_items[i].id, 1, 1);
        } else {
            gui_element_set_flags(mp_pause_menu_items[i].id, 1, 0);
        }
    }
    gui_element_set_flags(0xD0028, 1, 0);
}
/* localdecomp:end func_L39_005E4000 */

/* localdecomp:start func_L39_005E40A8 */
extern E_005E1A90 mp_pause_menu_items[];
extern s32 gui_context_index(void);
extern void gui_element_set_flags(s32, s32, s32);
extern u8 mp_pause_confirm_open[8];

typedef struct {
    s32 id;
    s32 pad[3];
} Ent5E1B38;


/* Switches the pause menu back to its main items: hides the confirmation items (ids 0xD0013 to
   0xD0015) and shows the rest and the highlight bar. */
void mp_pause_menu_show_main(void) {
    s32 i;

    mp_pause_confirm_open[gui_context_index()] = 0;
    for (i = 0; i < 6; i++) {
        if ((u32)(((Ent5E1B38 *)&mp_pause_menu_items)[i].id - 0xD0013) < 3) {
            gui_element_set_flags(((Ent5E1B38 *)&mp_pause_menu_items)[i].id, 1, 0);
        } else {
            gui_element_set_flags(((Ent5E1B38 *)&mp_pause_menu_items)[i].id, 1, 1);
        }
    }
    gui_element_set_flags(0xD0028, 1, 1);
}
/* localdecomp:end func_L39_005E40A8 */

/* localdecomp:start func_L39_005E4150 */
typedef struct {
    s32 id;
    s32 text;
    u8 f8;
    u8 f9;
    u8 padA[2];
    void (*fC)(void);
} MpPauseMenuItem;
typedef struct {
    u8 pad0[0x1C4];
    s32 buttons;
    s32 pad1C8;
    s32 f1CC;
} MpPausePad;
typedef struct {
    u8 pad0[0x2534];
    MpPausePad *pad;
} MpPauseHero;
extern s32 *local_player_count_ptr;
__asm__(".extern D_00241120, 16");
extern s32 D_001D8308_sda[] __attribute__((section(".sdata")));
extern s32 mp_loading_strings[] __attribute__((section(".sdata")));
extern u8 mp_pause_confirm_open_sda[4];
__asm__(".extern D_001D8308_sda, 4");
__asm__(".extern D_001D8318_sda, 4");
__asm__(".extern D_001D8328_sda, 4");
extern MpPauseMenuItem mp_pause_menu_items_005E4150[];
extern s32 gui_context_index(void);
extern void mp_request_slot_hold(s32, s32);
extern MpPauseHero *hero_local_get(s32);
extern void level_sound_play_mp(s32, s32, s32);
extern void mp_pause_menu_show_confirm(void);
extern void mp_pause_menu_show_main(void);
extern void mp_quit_to_menu(void);
extern void mp_pause_menu_place_highlight(void);
extern void mp_screen_fade_set(s32, s32);
extern void mp_player_menu_open_set(s32, s32);
extern void func_L01_00353C80(s32);
extern s32 gui_element_set_colour(s32, s32);
/* Update callback of the multiplayer pause menu: moves the selection, runs the chosen item,
   handles the quit confirmation and colors the items (selected, enabled or greyed out). */
void mp_pause_menu_update(s32 screen) {
    s32 context;
    s32 i;
    s32 found;
    s32 buttons;
    MpPauseHero *ratchet;
    context = gui_context_index();
    if (context >= *local_player_count_ptr) {
        return;
    }
    mp_request_slot_hold(context, 10);
    if (mp_loading_strings[context] > 0) {
        mp_loading_strings[context]--;
        return;
    }
    ratchet = hero_local_get(context);
    ratchet->pad->f1CC = 2;
    buttons = ratchet->pad->buttons;
    if (mp_pause_confirm_open_sda[context] == 0) {
        if (buttons & 0x4000) {
            found = 0;
            do {
                if (++D_001D8308_sda[context] >= 6) {
                    D_001D8308_sda[context] = 0;
                }
                if (mp_pause_menu_items_005E4150[D_001D8308_sda[context]].f8) {
                    found = 1;
                }
            } while (!found);
            level_sound_play_mp(3, 0, 0);
        } else if (buttons & 0x1000) {
            found = 0;
            do {
                if (--D_001D8308_sda[context] < 0) {
                    D_001D8308_sda[context] = 5;
                }
                if (mp_pause_menu_items_005E4150[D_001D8308_sda[context]].f8) {
                    found = 1;
                }
            } while (!found);
            level_sound_play_mp(3, 0, 0);
        } else if (buttons & 0x40) {
            if (mp_pause_menu_items_005E4150[D_001D8308_sda[context]].f8 && mp_pause_menu_items_005E4150[D_001D8308_sda[context]].fC) {
                mp_pause_menu_items_005E4150[D_001D8308_sda[context]].fC();
                func_L01_00353C80(screen);
                level_sound_play_mp(4, 0, 0);
            } else if (mp_pause_menu_items_005E4150[D_001D8308_sda[context]].f9) {
                mp_pause_menu_show_confirm();
            }
        } else if (buttons & 0x910) {
            mp_screen_fade_set(context, 0);
            mp_player_menu_open_set(context, 0);
            func_L01_00353C80(screen);
        }
    } else {
        if (buttons & 0x10) {
            mp_pause_menu_show_main();
        } else if (buttons & 0x20) {
            mp_quit_to_menu();
        }
    }
    mp_pause_menu_place_highlight();
    for (i = 0; i < 6; i++) {
        if ((u32)(mp_pause_menu_items_005E4150[i].id - 0xD0013) < 3) {
            continue;
        }
        if (mp_pause_menu_items_005E4150[i].f8) {
            gui_element_set_colour(mp_pause_menu_items_005E4150[i].id, 0x8066CCFF);
            if (i == D_001D8308_sda[context]) {
                gui_element_set_colour(mp_pause_menu_items_005E4150[i].id, 0x66D6EEFA);
            }
        } else {
            gui_element_set_colour(mp_pause_menu_items_005E4150[i].id, 0x80808080);
        }
    }
}
/* localdecomp:end func_L39_005E4150 */
