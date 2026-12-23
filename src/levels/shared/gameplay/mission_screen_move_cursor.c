#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/mission_screen_move_cursor.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} ItemsScreenEntry;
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
extern char *text_get(s32 id);
extern void gui_element_set_visible(s32 id, s32 v);
extern u8 *hero_pad[] __attribute__((section(".sdata")));
extern s32 level_sound_play(s32, s32, s32);
extern O_00489FA8 *image_loader_get(s32);
extern s32 mission_screen_mode;
extern s32 mission_screen_rows;
extern s32 mission_list_count;
extern s32 mission_list_first_row;
extern void mission_screen_gather(void);
extern s32 mission_screen_scroll_state[] __attribute__((section(".sdata")));
extern f32 D_L01_001D8C98;
extern f32 mission_screen_rows_y;
extern f32 mission_list_row_x;
extern s32 gui_element_set_position(s32, f32, f32);

/* localdecomp:start func_L01_0048E0C0 */
typedef struct {
    u8 p0[0x4954];
    s32 f4954;
    u8 p4958[0x5950 - 0x4958];
    u8 f5950[0x7080 - 0x5950];
    u8 f7080[8];
} MissionScreenDiscToc;

extern void func_L01_00437548(void);
extern void objectives_refresh_all(void);
extern void mission_list_init(void);
extern u8 func_L01_00437540(void);
extern void mission_screen_gather(void);
extern char *text_get(s32 id);
extern s32 gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, f32);
extern s32 pause_menu_screen(void);
extern s32 gui_text_create(s32, char *, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_container_add(s32, s32);
extern void gui_l01_container_create(s32);
extern void gui_container_set_flags(s32, s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_text_box_create(s32, void *, s32, f32, f32, f32, f32, f32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern void func_L01_00518670(s32, s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern void gui_element_set_visible(s32 id, s32 v);
extern s32 gui_element_set_rotation(s32, f32);
extern void *buffer_pool_take(s32);
extern O_00489FA8 *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern void func_L01_00516B90(s32, s32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_four(s32, s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);

__asm__(".extern D_L01_001D8C80, 4");
__asm__(".extern D_L01_001D8C30, 4");
__asm__(".extern D_L01_001D8C84, 4");
__asm__(".extern D_L01_001D8C88, 4");
__asm__(".extern D_L01_001D8C8C, 4");
__asm__(".extern D_L01_001D8C90, 4");
__asm__(".extern D_L01_001D8C94, 4");
__asm__(".extern D_L01_001D8CA4, 4");
__asm__(".extern D_L01_001D8CA8, 4");
__asm__(".extern D_L01_001D8CC0, 4");
__asm__(".extern D_L01_001D8CC4, 4");
__asm__(".extern D_L01_001D8CC8, 4");
__asm__(".extern D_L01_001D8CE4, 4");
__asm__(".extern D_L01_001D8CE8, 4");
__asm__(".extern D_L01_001D8CF0, 4");
__asm__(".extern D_L01_001D8CF8, 4");
__asm__(".extern D_L01_001D8CF4, 16");
__asm__(".extern D_L01_001D8CFC, 16");
extern s32 mission_screen_cursor;
extern s32 mission_screen_mode;
extern s32 mission_screen_rows;
extern s32 mission_screen_first_loader_work;
extern s32 mission_screen_first_loader_buffer;
extern s32 mission_screen_second_loader_buffer;
extern s32 D_L01_001D8C94;
extern f32 mission_screen_rows_y;
extern f32 mission_list_row_x;
extern f32 mission_screen_arrow_x;
extern f32 mission_screen_up_arrow_y;
extern f32 mission_screen_down_arrow_y;
extern f32 D_L01_001D8CE4;
extern f32 D_L01_001D8CE8;
extern f32 D_L01_001D8CF0;
extern f32 D_L01_001D8CF8;
extern f32 D_L01_001D8CF4;
extern f32 D_L01_001D8CFC;
extern u8 D_L01_001D8D00[];
extern u8 D_L01_002BCB00[];
extern MissionScreenDiscToc disc_toc;

/* Start callback of the mission screen: gathers the list and builds the frame, the four rows,
   the highlight, the detail pane, the scroll arrows and the outlines, and sets up two image
   loaders with their buffers. */
void mission_screen_start(void) {
    s32 i;
    s32 buffer;
    s32 raw_buffer;
    s32 second_buffer;

    func_L01_00437548();
    objectives_refresh_all();
    mission_screen_cursor = 0;
    mission_list_init();
    if (func_L01_00437540() != 0) {
        mission_screen_gather();
        func_L01_00437548();
    }
    gui_frame_build(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008, text_get(0x174), 0xD0006, 0, 0xD0007, 0xCD5, 8.5f);
    if (mission_screen_mode == 0) {
        if (pause_menu_screen() != 2) {
            gui_text_create(0xD000A, text_get(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
            gui_element_set_font(0xD000A, 1);
            gui_container_add(0xD000B, 0xD000A);
        }
    }
    gui_l01_container_create(0x160000);
    gui_l01_container_create(0x160002);
    gui_container_set_flags(0x160000, 1, 1);
    gui_sprite_create(0x160008, 0x332299DE, 0.5f, 0.5f, 0.8f, 0.05f, 0);
    gui_container_add(0x160000, 0x160008);
    for (i = 0; i < 4; i++) {
        gui_text_create(0x160011 + i, text_get(*(s32 *)(mission_screen_rows + i * 20)), 0x8066CCFF, mission_list_row_x, mission_screen_rows_y, 1.0f, 1.0f);
        gui_text_set_fit(0x160011 + i, 0.8f, 0.8f);
        gui_text_set_shrink_to_fit(0x160011 + i, 1);
        gui_container_add(0x160000, 0x160011 + i);
        gui_element_set_flags(0x160011 + i, 0x40, 1);
        gui_sprite_create(0x160016 + i, 0x332299DE, mission_list_row_x, mission_screen_rows_y, 0.77500004f, 0.006667f, 0);
        gui_container_add(0x160000, 0x160016 + i);
    }
    gui_text_box_create(0x160003, D_L01_002BCB00, 0x8066CCFF, D_L01_001D8CF0, D_L01_001D8CF4, D_L01_001D8CF8, D_L01_001D8CFC, 1.0f);
    gui_element_set_flags(0x160003, 0x40, 1);
    gui_textbox_set_options(0x160003, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0x160003, 0x64, 0, 0.0005f);
    gui_element_set_font(0x160003, 1);
    gui_text_box_create(0x160006, D_L01_001D8D00, 0x8066CCFF, D_L01_001D8CE4, D_L01_001D8CE8, D_L01_001D8CF8, 0.061332f, 0.9f);
    gui_element_set_flags(0x160006, 0x40, 1);
    func_L01_00518670(0x160006, 1, 1);
    gui_container_add_two(0x160002, 0x160003, 0x160006);
    gui_sprite_create(0x16000F, 0x332299DE, 0.322916f, 0.359167f, 0.432999f, 0.006667f, 0);
    gui_container_add(0x160002, 0x16000F);
    gui_sprite_create(0x160009, 0x706EC8FF, mission_screen_arrow_x, mission_screen_up_arrow_y, 0.035f, 0.043076925f, 0x7569);
    gui_element_set_visible(0x160009, 0);
    gui_element_set_rotation(0x160009, 4.712389f);
    gui_element_set_flags(0x160009, 0x40, 1);
    gui_sprite_create(0x16000A, 0x706EC8FF, mission_screen_arrow_x, mission_screen_down_arrow_y, 0.035f, 0.043076925f, 0x7569);
    gui_element_set_rotation(0x16000A, 1.5707964f);
    gui_element_set_flags(0x16000A, 0x40, 1);
    gui_element_set_visible(0x16000A, 0);
    gui_container_add_two(0x160000, 0x160009, 0x16000A);
    raw_buffer = (s32)buffer_pool_take(0);
    second_buffer = (s32)buffer_pool_take(0);
    mission_screen_first_loader_work = second_buffer;
    mission_screen_first_loader_buffer = (raw_buffer + 0xF) & 0xFFFFFFF0;
    image_loader_configure(image_loader_get(0), mission_screen_first_loader_buffer, mission_screen_first_loader_work, disc_toc.f4954, (s32)disc_toc.f5950);
    buffer = (s32)buffer_pool_take(0);
    mission_screen_second_loader_buffer = buffer;
    D_L01_001D8C94 = (buffer + 0x8C0F) & 0xFFFFFFF0;
    image_loader_configure(image_loader_get(1), mission_screen_second_loader_buffer, D_L01_001D8C94, disc_toc.f4954, (s32)disc_toc.f7080);
    gui_sprite_create(0x160004, 0x80808080, 0.742f, 0.437f, 0.3399f, 0.3415f, 0);
    gui_sprite_set_image_loader_by_id(0x160004, (s32)image_loader_get(0));
    gui_container_add(0x160002, 0x160004);
    gui_sprite_create(0x160010, 0x80808080, 0.5025f, 0.195f, 0.8175f, 0.10576f, 0);
    gui_sprite_set_image_loader_by_id(0x160010, (s32)image_loader_get(1));
    gui_element_set_flags(0x160010, 0x8000, 1);
    gui_container_add(0x160002, 0x160010);
    gui_text_create(0x160007, 0, 0xC066CCFF, 0.89f, 0.22f, 1.0f, 1.0f);
    gui_element_set_font(0x160007, 1);
    gui_element_set_shadow_enabled(0x160007, 1);
    func_L01_00516B90(0x160007, 2, 3);
    gui_container_add(0x160002, 0x160007);
    gui_outline_create(0x16000D, 0x332299DE, 0.5f, 0.195f, 0.825f, 0.1145f, 0.0035f, 0.006f);
    gui_outline_create(0x16000B, 0x332299DE, 0.3245f, 0.43433f, 0.475f, 0.352f, 0.0035f, 0.006f);
    gui_outline_create(0x16000C, 0x332299DE, 0.74f, 0.43433f, 0.34425f, 0.352f, 0.0035f, 0.006f);
    gui_outline_create(0x16000E, 0x332299DE, 0.5f, 0.739f, 0.825f, 0.246f, 0.0035f, 0.006f);
    gui_container_add_four(0x160002, 0x16000B, 0x16000C, 0x16000E, 0x16000D);
    gui_slot_assign(0x11, 0x160000);
    gui_slot_assign(0x12, 0x160002);
    gui_element_set_visible(0x160004, 0);
    gui_sprite_set_fade_frames_by_id(0x160004, 1, 8);
}
/* localdecomp:end func_L01_0048E0C0 */

/* localdecomp:start func_L01_0048EA10 */
extern s32 D_L01_001E092C;
__asm__(".extern D_L01_001E092C, 4");
extern f32 mission_screen_rows_y;
__asm__(".extern D_L01_001D8CA4, 4");
extern f32 D_L01_001D8C98;
__asm__(".extern D_L01_001D8C98, 4");
extern f32 mission_screen_highlight_top_y;
__asm__(".extern D_L01_001E0928, 4");
extern s32 D_L01_001E0934;
__asm__(".extern D_L01_001E0934, 4");
extern f32 mission_screen_highlight_row_step;
__asm__(".extern D_L01_001E0930, 4");
extern s32 mission_screen_cursor;
__asm__(".extern D_L01_001D8C80, 4");
extern s32 mission_list_first_row;
__asm__(".extern D_L01_001D8C7C, 4");
extern s32 mission_list_count;
__asm__(".extern D_L01_001D8C78, 4");
extern f32 mission_list_row_x;
__asm__(".extern D_L01_001D8CA8, 4");
extern u8 *hero_pad_l01;
extern s32 mission_picture_delay;
extern s32 mission_screen_scroll_state_0048EA10;
extern s32 level_sound_play(s32, s32, s32);
extern void gui_highlight_apply_pulse(s32);
extern s32 gui_element_set_position(s32, f32, f32);

/* Moves the mission cursor within the three rows of the window with up and down, starting a
   scroll when it would leave them, and places the pulsing highlight on the cursor row. */
void mission_screen_move_cursor(void) {
    s32 buttons;

    if (D_L01_001E092C == 0) {
        mission_screen_highlight_top_y = mission_screen_rows_y + D_L01_001D8C98 + 0.002f;
        D_L01_001E092C = 1;
    }
    if (D_L01_001E0934 == 0) {
        mission_screen_highlight_row_step = D_L01_001D8C98 + 0.03846154f;
        D_L01_001E0934 = 1;
    }
    buttons = *(s32 *)(hero_pad_l01 + 0x1C4);
    if (buttons & 0x1000) {
        level_sound_play(3, 0, 0);
        mission_picture_delay = 0x11;
        mission_screen_cursor--;
        if (mission_screen_cursor < 0) {
            mission_screen_cursor = 0;
            if (mission_list_first_row - 1 >= 0) {
                mission_screen_scroll_state_0048EA10 = 2;
            }
        }
    } else if (buttons & 0x4000) {
        if (mission_screen_cursor < mission_list_count - 1) {
            level_sound_play(3, 0, 0);
            mission_picture_delay = 0x11;
            mission_screen_cursor++;
            if (mission_screen_cursor >= 3) {
                mission_screen_cursor = 2;
                if (mission_list_first_row + 1 <= mission_list_count - 3) {
                    mission_screen_scroll_state_0048EA10 = 1;
                }
            }
        }
    }
    gui_element_set_position(0x160008, mission_list_row_x, mission_screen_highlight_top_y + (f32)mission_screen_cursor * mission_screen_highlight_row_step);
    gui_highlight_apply_pulse(0x160008);
}
/* localdecomp:end func_L01_0048EA10 */
