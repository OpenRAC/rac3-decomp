#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    s32 pad[3];
    s32 val;
} MusicVolumeSettings;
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
extern void *image_loader_get(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 text_get(s32);
extern void pause_list_menu_start();

/* localdecomp:start func_L01_004928C8 */
extern s32 pause_list_menu_previous_selection;
__asm__(".extern D_L01_001D8E6C, 4");
extern s32 pause_list_menu_popup_state;
extern f32 gui_screen_width_l01;
extern u8 pause_list_menu_elements[];
extern void pause_list_menu_images_load(void);
extern void font_select(s32);
extern s32 text_get(s32);
extern s32 font_string_width(s32, s32, f32);
extern f32 lerp(f32, f32, f32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern void gui_element_set_font(s32, s32);
extern void gui_container_add(s32, s32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void pause_menu_create_elements(void *);
extern void gui_slot_assign(s32, s32);
extern void gui_sprite_set_image_loader_by_id(s32, void *);
extern s32 gui_element_set_visible(s32, s32);
extern void gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern void pause_list_menu_list_create(void);

/* same shape as `menu_1c4_start` in L01_0049D5E8.c */
void pause_list_menu_start(void) {
    s32 scale = 0;
    f32 width;
    f32 ratio;
    f32 maxWidth = 0.49f;
    f32 low = 6.0f;
    f32 high = 11.0f;
    f32 zoom = 0.0f;
    f32 zero = 0.0f;
    pause_list_menu_previous_selection = -1;
    pause_list_menu_popup_state = 0;
    pause_list_menu_images_load();
    font_select(0);
    ratio = (f32)font_string_width(text_get(0x162), -1, 1.2f) / gui_screen_width_l01;
    if (ratio > maxWidth) {
        scale = 1;
        zoom = 0.58800006f / ratio;
        ratio = maxWidth;
    }
    width = lerp(low, high, (ratio - zero) / maxWidth);
    if (width > high) width = high;
    else if (width < low) width = low;
    gui_frame_build(0x10, 0xD000B, 0xD0000, 0xD0001, 0xD0002, 0xD0003, 0xD0004, 0xD0005,
        0xD0008, text_get(0x162), 0xD0006, 0x124, 0xD0007, 0xCD5, width);
    gui_text_create(0xD0009, text_get(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD0009, 1);
    gui_container_add(0xD000B, 0xD0009);
    if (scale) gui_element_set_size(0xD0005, zoom, zoom);
    pause_menu_create_elements(pause_list_menu_elements);
    gui_slot_assign(0x11, 0x1C0000);
    gui_sprite_set_image_loader_by_id(0x1C0003, image_loader_get(0));
    gui_element_set_visible(0x1C0003, 0);
    gui_sprite_set_fade_frames_by_id(0x1C0003, 1, 8);
    pause_list_menu_list_create();
}
/* localdecomp:end func_L01_004928C8 */
