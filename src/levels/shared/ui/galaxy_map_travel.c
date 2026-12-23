#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/galaxy_map_travel.h"

typedef struct {
    int f0;
    char pad[64];
} WeaponMenuCell;
typedef struct {
    s32 idx;
    u8 pad[0x40];
} S_482AE0;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    u8 pad0[56];
    u16 x38;
    u8 pad3A[182];
} WeaponIconRow;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } QuickSelectIconRow;
typedef struct {
    s32 x0;
    s32 x4;
    u8 pad8[0x82];
    u16 x8A;
    u8 pad8C[0x64];
} E_4858E8;
typedef struct {
    u8 pad[56];
    u16 unk38;
    u8 pad2[182];
} VendorPricedRow;
typedef struct {
    u8 pad0[56];
    u16 f56;
    u8 pad58[182];
} Entry_00485FF8;
typedef struct {
    s32 id;
    u8 flag;
    u8 pad[0xAB];
} GalaxyMapEntry;
typedef struct {
    s32 obj;
    u8 pad[81];
    char name[91];
} Slot_00487740;
typedef struct ImageLoaderObject ImageLoaderObject;
typedef struct {
    u8 pad[12];
    void (*fn)(ImageLoaderObject *self);
} ImageLoaderVtable;
struct ImageLoaderObject {
    s32 pad;
    ImageLoaderVtable *vtbl;
};

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern void disc_read_update(s32);
extern void disc_read_update(s32 a0);
extern u8 *hero_pad;
extern s32 level_sound_play(s32, s32, s32);
extern void galaxy_map_screen_stop();
extern void galaxy_map_screen_update();

/* localdecomp:start func_L01_0048A8F8 */
extern u8 *hero_pad;
__asm__(".extern D_001D52FC, 16");
extern s32 level_current;
extern u8 D_L01_001D672C_0048A8F8;
extern void func_L01_0047EC88_0048A8F8(void);
extern s32 list_widget_get(s32);
extern void list_widget_update(s32, s32);
extern void galaxy_map_list_input(void *);
extern void galaxy_map_update_texts(void);
extern void galaxy_map_animate(void);
extern void galaxy_map_draw(void);
extern s32 pause_menu_close_requested(void);
extern s32 level_sound_play(s32, s32, s32);
extern s32 menu_19e1_screen(void);
extern s32 gui_screen_set_next_0048A8F8(s32);
extern void gui_screen_set_stopped_0048A8F8(void *);
extern void save_screen_request_level(s32);
extern void *pause_menu_exit_screen_0048A8F8(void);
extern void pause_menu_clear_close_request(void);

/* Per-frame update of the planet map page: feeds the pad to the list, refreshes the selection,
   texts and map, and leaves the menu when a close has been requested (`pause_menu_close_requested`). */
void galaxy_map_screen_update(void *screen) {
    func_L01_0047EC88_0048A8F8();
    list_widget_update(list_widget_get(0), *(s32 *)(hero_pad + 0x1C4));
    galaxy_map_list_input(screen);
    galaxy_map_update_texts();
    galaxy_map_animate();
    galaxy_map_draw();
    if (pause_menu_close_requested() != 0) {
        if (D_L01_001D672C_0048A8F8 == 0) {
            if (level_current == 12 || level_current == 18) {
                level_sound_play(5, 0, 0);
                gui_screen_set_next_0048A8F8((s32)menu_19e1_screen());
                gui_screen_set_stopped_0048A8F8(screen);
            } else {
                save_screen_request_level(level_current);
                level_sound_play(20, 0, 0);
                gui_screen_set_next_0048A8F8(pause_menu_exit_screen_0048A8F8());
            }
        }
        pause_menu_clear_close_request();
        gui_screen_set_stopped_0048A8F8(screen);
    }
}
/* localdecomp:end func_L01_0048A8F8 */

/* localdecomp:start func_L01_0048A9F0 */
extern s32 gui_slot_release(s32);
extern void galaxy_map_release(void);
extern void disc_read_update(s32);

/* Exit handler of the planet map page: releases its GUI slots and image buffers. */
void galaxy_map_screen_stop(void) {
    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(20);
    galaxy_map_release();
    disc_read_update(1);
}
/* localdecomp:end func_L01_0048A9F0 */

/* localdecomp:start func_L01_0048AA30 */
extern void pause_menu_screen_draw_empty();

/* Planet map screen callback that forwards to the shared handler `pause_menu_screen_draw_empty`. */
void galaxy_map_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0048AA30 */

/* localdecomp:start func_L01_0048AA50 */
extern void pause_menu_screen_post_draw();

/* Planet map screen callback that forwards to the shared handler `pause_menu_screen_post_draw`. */
void galaxy_map_screen_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0048AA50 */

/* localdecomp:start func_L01_0048AA70 */
extern s32 gui_screen_set_next_0048AA70(s32);
extern void *pause_menu_exit_screen_0048AA70(void);
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern void save_screen_request_level(s32);
extern s32 level_sound_play(s32, s32, s32);
extern void gui_screen_set_stopped_0048AA70(s32);

/* Called when a planet is chosen: unless it is level 0 or 1, the current level, or level 3 while
   on level 6, requests travel to that level and leaves the menu. */
void galaxy_map_travel(s32 screen, s32 level) {
    if (level >= 2 && level != level_current && (level != 3 || level_current != 6)) {
        save_screen_request_level(level);
        level_sound_play(0x14, 0, 0);
        gui_screen_set_next_0048AA70(pause_menu_exit_screen_0048AA70());
        gui_screen_set_stopped_0048AA70(screen);
    }
}
/* localdecomp:end func_L01_0048AA70 */
