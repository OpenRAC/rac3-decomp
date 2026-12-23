#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/skill_points_screen_start.h"

typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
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
typedef struct O_490778 O_490778;
typedef struct {
    u8 pad0[12];
    void (*fn)(O_490778 *);
} V_490778;
struct O_490778 {
    u8 pad0[4];
    V_490778 *vt;
};

/* declared by functions of L01_00492C80.c, which this file was cut from */
extern s32 list_widget_get(s32);
extern s32 gui_element_set_visible(s32, s32);

/* localdecomp:start func_L01_00493680 */
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; f32 f18; f32 f1C; f32 f20; f32 a24[4]; f32 a34[4]; f32 a44[4]; } SkillPointsListDesc;
typedef struct { u8 pad0[0x694]; s32 f694; u8 pad698[0x1180 - 0x698]; u8 f1180[1]; } SkillPointsDiscToc;
extern f32 skill_points_list_rect[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8E98, 4");
extern f32 D_L01_001D8EA8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8EA8, 4");
extern f32 skill_points_picture_rect[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8EB8, 4");
extern f32 skill_points_place_rect[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8EC8, 4");
extern f32 skill_points_description_rect[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8ED8, 4");
extern f32 skill_points_count_rect[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001D8EE8, 4");
extern f32 D_L01_001D8EF8;
__asm__(".extern D_L01_001D8EF8, 4");
extern s32 skill_points_image_buffer;
__asm__(".extern D_L01_001D8E90, 4");
extern char skill_points_count_text[] __attribute__((section(".sdata")));
extern SkillPointsListDesc skill_points_list_desc;
extern SkillPointsDiscToc disc_toc;
extern char *text_get(s32);
extern void gui_frame_build(s32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_l01_container_create(s32);
extern void gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_container_add(s32, s32);
extern void gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 buffer_pool_take(s32);
extern void *image_loader_get(s32);
extern void image_loader_configure(void *, s32, s32, s32, s32);
extern void gui_sprite_set_image_loader_by_id(s32, void *);
extern void gui_container_add_two(s32, s32, s32);
extern void gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern void gui_text_set_fit(s32, f32, f32);
extern void gui_element_set_font(s32, s32);
extern void gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern s32 gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern s32 func_L01_00518670(s32, s32, s32);
extern void gui_slot_assign(s32, s32);
extern void pause_menu_text_buffers_clear(void);
extern s32 pause_menu_list_buffer_size(void);
extern s32 save_screen_text_buffer(s32);
extern void list_widget_setup(s32, SkillPointsListDesc *);
extern void list_widget_set_highlight(s32, f32, f32, f32, f32, f32, s32);
extern void list_widget_set_rect(s32, f32, f32, f32, f32);

/* Start callback of the screen from `skill_points_screen`: builds a titled frame with outlined
   panels for an image, two text areas, a text line and a list, and sets up image loader 0 and
   the list widget. */
void skill_points_screen_start() {
    f32 border;

    gui_frame_build(0x10, 9.5f, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005,
                  0xD0008, (s32)text_get(0x1BF), 0xD0006, 0, 0xD0007, 0x177);
    border = 0.0035f;
    gui_element_set_visible(0xD0006, 0);
    gui_l01_container_create(0x530000);
    gui_outline_create(0x530001, 0x332299DE, skill_points_list_rect[0], skill_points_list_rect[1], skill_points_list_rect[2], skill_points_list_rect[3], border, 0.006f);
    gui_container_add(0x530000, 0x530001);
    gui_sprite_create(0x530003, 0x80808080, 0, skill_points_picture_rect[0], skill_points_picture_rect[1], skill_points_picture_rect[2] - border, skill_points_picture_rect[3] - 0.006f);
    skill_points_image_buffer = buffer_pool_take(0);
    image_loader_configure(image_loader_get(0), skill_points_image_buffer, 0, disc_toc.f694, (s32)disc_toc.f1180);
    gui_sprite_set_image_loader_by_id(0x530003, image_loader_get(0));
    gui_outline_create(0x530002, 0x332299DE, skill_points_picture_rect[0], skill_points_picture_rect[1], skill_points_picture_rect[2], skill_points_picture_rect[3], border, 0.006f);
    gui_container_add_two(0x530000, 0x530003, 0x530002);
    gui_text_create(0x530005, 0, 0x8066CCFF, skill_points_place_rect[0], skill_points_place_rect[1], 1.0f, 1.0f);
    gui_element_set_flags(0x530005, 0x40, 1);
    gui_text_set_shrink_to_fit(0x530005, 1);
    gui_text_set_fit(0x530005, skill_points_place_rect[2], skill_points_place_rect[3]);
    gui_element_set_font(0x530005, 1);
    gui_outline_create(0x530004, 0x332299DE, skill_points_place_rect[0], skill_points_place_rect[1], skill_points_place_rect[2], skill_points_place_rect[3], border, 0.006f);
    gui_container_add_two(0x530000, 0x530005, 0x530004);
    gui_text_box_create(0x530007, 0, 0x8066CCFF, skill_points_description_rect[0], skill_points_description_rect[1], skill_points_description_rect[2] - D_L01_001D8EF8, skill_points_description_rect[3] - D_L01_001D8EF8, 1.0f);
    gui_textbox_set_options(0x530007, 1, 1, 0, 0, 1);
    gui_textbox_set_scroll_timing(0x530007, 0x1E, 0, 0.0005f);
    func_L01_00518670(0x530007, 1, 1);
    gui_element_set_flags(0x530007, 0x40, 1);
    gui_element_set_font(0x530007, 1);
    gui_outline_create(0x530006, 0x332299DE, skill_points_description_rect[0], skill_points_description_rect[1], skill_points_description_rect[2], skill_points_description_rect[3], border, 0.006f);
    gui_container_add_two(0x530000, 0x530007, 0x530006);
    gui_text_create(0x530009, (s32)skill_points_count_text, 0x8066CCFF, skill_points_count_rect[0], skill_points_count_rect[1], 1.0f, 1.0f);
    gui_element_set_flags(0x530009, 0x40, 1);
    gui_element_set_font(0x530007, 1);
    gui_outline_create(0x530008, 0x332299DE, skill_points_count_rect[0], skill_points_count_rect[1], skill_points_count_rect[2], skill_points_count_rect[3], border, 0.006f);
    gui_container_add_two(0x530000, 0x530009, 0x530008);
    gui_slot_assign(0x11, 0x530000);
    pause_menu_text_buffers_clear();
    skill_points_list_desc.f0 = pause_menu_list_buffer_size();
    skill_points_list_desc.f4 = save_screen_text_buffer(0);
    list_widget_setup(list_widget_get(0), &skill_points_list_desc);
    list_widget_set_highlight(list_widget_get(0), D_L01_001D8EA8[0], D_L01_001D8EA8[2] - border, D_L01_001D8EA8[3], 0.0425f, 0.35f, 0);
    list_widget_set_rect(list_widget_get(0), skill_points_list_rect[0], skill_points_list_rect[1], skill_points_list_rect[2] - border, skill_points_list_rect[3] - 0.006f);
}
/* localdecomp:end func_L01_00493680 */
