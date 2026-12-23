#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/mission_screen_get.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} E_488750;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct MissionImageLoader MissionImageLoader;
typedef struct {
    void *pad0[3];
    void (*fn)(MissionImageLoader *);
} MissionImageLoaderVtable;
struct MissionImageLoader {
    s32 pad0;
    MissionImageLoaderVtable *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} MissionDiscTableView;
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
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } PauseOptionsScreenTable;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern u8 *hero_pad[] __attribute__((section(".sdata")));
extern s32 level_sound_play(s32, s32, s32);
extern void *pause_menu_exit_screen(void);
extern void *pause_menu_main_screen(void);
extern void gui_screen_set_next(void *);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern void buffer_pool_release(s32);
extern O_00489FA8 *image_loader_get(s32);
extern void disc_read_update(s32);
extern void gui_slot_release(s32);
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 mission_screen_mode;
extern s32 mission_screen_rows;
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
extern s32 gui_element_set_position(s32, f32, f32);

/* localdecomp:start func_L01_0048EB88 */
/* Does nothing. */
void mission_screen_update_stub(void) {

}
/* localdecomp:end func_L01_0048EB88 */

/* localdecomp:start func_L01_0048EB90 */
typedef struct {
    s32 w0;
    s32 w4;
    s32 detail_text;
    s32 wC;
    u8 level;
    u8 pad11[3];
} MissionRowEntry;

__asm__(".extern D_L01_001D8C80, 4");
__asm__(".extern D_L01_001D8C84, 4");
__asm__(".extern D_L01_001D8CB0, 4");
__asm__(".extern D_L01_001D8CB8, 4");
__asm__(".extern D_L01_001D8C30, 4");
__asm__(".extern D_001D545C_0048EB90, 4");
__asm__(".extern D_001D52FC_0048EB90, 4");
extern void objectives_refresh_all(void);
extern void mission_list_scroll_advance(void);
extern void mission_list_scroll_finish(void);
extern void mission_screen_place_rows(void);
extern void mission_screen_refresh_rows(void);
extern void galaxy_map_clear_preselect(void);
extern void galaxy_map_preselect(s32);
extern s32 mission_screen_cursor;
extern s32 mission_screen_rows;
extern f32 mission_screen_frame_position;
extern f32 mission_screen_frame_size;
extern f32 mission_screen_frame_position_0048EB90[] __attribute__((section(".sdata")));
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern u8 *hero_pad[] __attribute__((section(".sdata")));
extern u8 *hero_pad_0048EB90;
extern s32 mission_screen_mode;
extern s32 level_current;
extern s32 level_sound_play(s32, s32, s32);
extern s32 pause_menu_screen(void);
extern s32 map_screen_get(void);
extern void *pause_menu_main_screen(void);
extern void *pause_menu_galaxy_map_screen(void);
extern void *weapon_menu_screen(void);
extern void *pause_menu_exit_screen(void);
extern void gui_screen_set_next(void *);
extern void gui_screen_set_stopped(void *);
extern void save_screen_request_level(s32);
extern void gui_highlight_step_pulse(void);
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
extern void mission_screen_move_cursor(void);
extern void mission_screen_update_stub_0048EB90(void);
extern s32 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern u8 D_L01_001D672C_0048EB90[] __attribute__((section(".sdata")));

/* Update callback of the mission screen: scrolls and redraws the list, shows the highlighted
   entry's planet image, and handles leaving (Triangle back; Start or Select out; R2 to another
   screen in mode 0). */
void mission_screen_update(void *screen) {
    MissionRowEntry *entry;
    u32 buttons;

    objectives_refresh_all();
    mission_list_scroll_advance();
    mission_list_scroll_finish();
    mission_screen_place_rows();
    mission_screen_refresh_rows();
    entry = (MissionRowEntry *)(mission_screen_cursor * 20 + mission_screen_rows);
    if (entry->detail_text == 0x8D4) {
        galaxy_map_clear_preselect();
    } else {
        galaxy_map_preselect(entry->level);
    }
    gui_element_set_position(0x160000, mission_screen_frame_position, mission_screen_frame_position_0048EB90[1]);
    gui_element_set_size(0x160000, mission_screen_frame_size, mission_screen_frame_position_0048EB90[3]);
    buttons = *(u32 *)(hero_pad[0] + 0x1C4);
    if (buttons & 0x10) {
        level_sound_play(4, 0, 0);
        if (mission_screen_mode == 0) {
            if (pause_menu_screen() == 2) {
                gui_screen_set_next((void *)map_screen_get());
            } else {
                gui_screen_set_next(pause_menu_main_screen());
            }
        } else {
            gui_screen_set_next(pause_menu_galaxy_map_screen());
        }
        gui_screen_set_stopped(screen);
    } else if (buttons & 0xD00) {
        if (mission_screen_mode != 0) {
            save_screen_request_level(level_current);
        }
        gui_screen_set_next(pause_menu_exit_screen());
        gui_screen_set_stopped(screen);
    } else if (mission_screen_mode == 0 && pause_menu_screen() != 2) {
        if (*(u32 *)(hero_pad_0048EB90 + 0x1C4) & 2) {
            level_sound_play(4, 0, 0);
            gui_screen_set_next(weapon_menu_screen());
            gui_screen_set_stopped(screen);
        }
    }
    gui_highlight_step_pulse();
    if (mission_screen_scroll_state[0] == 0) {
        mission_screen_move_cursor();
    }
    mission_screen_update_stub_0048EB90();
    if (pause_menu_close_requested() != 0) {
        pause_menu_clear_close_request();
        gui_screen_set_stopped(screen);
        if (D_L01_001D672C_0048EB90[0] == 0) {
            gui_screen_set_next(pause_menu_exit_screen());
        }
    }
}
/* localdecomp:end func_L01_0048EB90 */

/* localdecomp:start func_L01_0048EDA8 */
extern O_00489FA8 *image_loader_get(s32);

extern s32 mission_screen_first_loader_work;
extern s32 mission_screen_first_loader_buffer;
extern s32 mission_screen_second_loader_buffer;
extern void gui_slot_release(s32);
extern void disc_read_update(s32);
extern void buffer_pool_release(s32);

/* Stop callback of the mission screen: releases GUI slots 16 to 18, shuts down both image
   loaders, waits for disc work and returns the three buffers. */
void mission_screen_exit(void)
{
    MissionImageLoader *loader;

    gui_slot_release(16);
    gui_slot_release(17);
    gui_slot_release(18);
    loader = ((MissionImageLoader * (*)(s32))image_loader_get)(0);
    loader->vtbl->fn(loader);
    loader = ((MissionImageLoader * (*)(s32))image_loader_get)(1);
    loader->vtbl->fn(loader);
    disc_read_update(1);
    buffer_pool_release(mission_screen_first_loader_work);
    buffer_pool_release(mission_screen_first_loader_buffer);
    buffer_pool_release(mission_screen_second_loader_buffer);
}
/* localdecomp:end func_L01_0048EDA8 */

/* localdecomp:start func_L01_0048EE30 */
extern void pause_menu_screen_draw_empty();

/* Pre-draw callback of the mission screen; only calls the shared pause-menu one, which is empty. */
void mission_screen_pre_draw(void) {
    pause_menu_screen_draw_empty();
}
/* localdecomp:end func_L01_0048EE30 */

/* localdecomp:start func_L01_0048EE50 */
extern void pause_menu_screen_post_draw();

/* Post-draw callback of the mission screen; only calls the shared pause-menu one. */
void mission_screen_post_draw(void) {
    pause_menu_screen_post_draw();
}
/* localdecomp:end func_L01_0048EE50 */

/* localdecomp:start func_L01_0048EE70 */
extern s32 mission_screen_get(void);

extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 mission_screen_record_ready;
extern s32 mission_screen_record[2];
extern void mission_screen_start();
extern void mission_screen_exit();
extern void mission_screen_update();
extern void mission_screen_pre_draw_0048EE70(void);
extern void mission_screen_post_draw_0048EE70();
/* Returns the mission screen's record, constructing it with its callbacks on first use. */
s32 mission_screen_get(void) {
    if (mission_screen_record_ready == 0) {
        gui_screen_init(mission_screen_record, (s32)mission_screen_start, (s32)mission_screen_exit, (s32)mission_screen_update, (s32)mission_screen_pre_draw_0048EE70, (s32)mission_screen_post_draw_0048EE70);
        mission_screen_record_ready = 1;
    }
    return (s32)mission_screen_record;
}
/* localdecomp:end func_L01_0048EE70 */
