#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_menu_start.h"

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
} Entry_00483CD8;
typedef struct Obj_484598 Obj_484598;
typedef struct {
    u8 pad[12];
    void (*fn)(Obj_484598 *);
} Vt_484598;
struct Obj_484598 {
    u8 pad[4];
    Vt_484598 *vt;
};
typedef struct { u8 pad[0x38]; u16 h38; u8 pad3A[0xF0 - 0x3A]; } E_4848A8;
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

/* localdecomp:start func_L01_00484AF8 */
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad4958[0x64C8 - 0x4958];
    u8 f64C8[16];
} S_160C40_00484AF8;
extern S_160C40_00484AF8 disc_toc;
extern s32 weapon_menu_image_work;
__asm__(".extern D_L01_001D8550, 4");
extern s32 weapon_menu_buffer;
__asm__(".extern D_L01_001D8554, 4");
extern u8 weapon_menu_dirty;
__asm__(".extern D_L01_001D8558, 1");
extern s32 weapon_menu_shown_column;
__asm__(".extern D_L01_001D8564, 4");
extern s32 weapon_menu_shown_row;
__asm__(".extern D_L01_001D8568, 4");
extern f32 weapon_menu_xp_bar_x;
__asm__(".extern D_L01_001D856C, 4");
extern f32 weapon_menu_xp_bar_y;
__asm__(".extern D_L01_001D8570, 4");
extern f32 weapon_menu_xp_frame_width;
__asm__(".extern D_L01_001D8574, 4");
extern f32 weapon_menu_xp_frame_height;
__asm__(".extern D_L01_001D8578, 4");
extern f32 weapon_menu_xp_bar_width;
__asm__(".extern D_L01_001D857C, 4");
extern f32 weapon_menu_xp_bar_height;
__asm__(".extern D_L01_001D8580, 4");
extern f32 weapon_menu_grid_x;
__asm__(".extern D_L01_001D8584, 4");
extern f32 weapon_menu_column_step;
__asm__(".extern D_L01_001D8588, 4");
extern f32 weapon_menu_top_row_y;
__asm__(".extern D_L01_001D858C, 4");
extern f32 weapon_menu_bottom_row_y;
__asm__(".extern D_L01_001D8590, 4");
extern f32 weapon_menu_icon_bar_x;
__asm__(".extern D_L01_001D8594, 4");
extern f32 weapon_menu_icon_bar_step;
__asm__(".extern D_L01_001D8598, 4");
extern f32 weapon_menu_top_icon_bar_y;
__asm__(".extern D_L01_001D859C, 4");
extern f32 weapon_menu_bottom_icon_bar_y;
__asm__(".extern D_L01_001D85A0, 4");
extern f32 weapon_menu_icon_bar_width;
__asm__(".extern D_L01_001D85A4, 4");
extern f32 weapon_menu_icon_bar_height;
__asm__(".extern D_L01_001D85A8, 4");
extern f32 weapon_menu_icon_x;
__asm__(".extern D_L01_001D85AC, 4");
extern f32 weapon_menu_icon_step;
__asm__(".extern D_L01_001D85B0, 4");
extern f32 weapon_menu_top_icon_y;
__asm__(".extern D_L01_001D85B4, 4");
extern f32 weapon_menu_bottom_icon_y;
__asm__(".extern D_L01_001D85B8, 4");
extern f32 weapon_menu_damage_x;
__asm__(".extern D_L01_001D85BC, 4");
extern f32 D_L01_001D85C0;
__asm__(".extern D_L01_001D85C0, 4");
extern f32 D_L01_001D85C4;
__asm__(".extern D_L01_001D85C4, 4");
extern f32 D_L01_001D85C8;
__asm__(".extern D_L01_001D85C8, 4");
extern f32 weapon_menu_xp_box_x;
__asm__(".extern D_L01_001D85CC, 4");
extern f32 weapon_menu_xp_box_y;
__asm__(".extern D_L01_001D85D0, 4");
extern f32 weapon_menu_xp_box_width;
__asm__(".extern D_L01_001D85D4, 4");
extern f32 weapon_menu_xp_box_height;
__asm__(".extern D_L01_001D85D8, 4");
extern f32 D_L01_001D85DC;
__asm__(".extern D_L01_001D85DC, 4");
extern f32 D_L01_001D85E0;
__asm__(".extern D_L01_001D85E0, 4");
extern f32 D_L01_001D85E4;
__asm__(".extern D_L01_001D85E4, 4");
extern f32 D_L01_001D85E8;
__asm__(".extern D_L01_001D85E8, 4");
extern f32 weapon_menu_picture_x;
__asm__(".extern D_L01_001D85EC, 4");
extern f32 weapon_menu_picture_y;
__asm__(".extern D_L01_001D85F0, 4");
extern f32 weapon_menu_picture_width;
__asm__(".extern D_L01_001D85F4, 4");
extern f32 weapon_menu_picture_height;
__asm__(".extern D_L01_001D85F8, 4");
extern f32 weapon_menu_rule_x;
__asm__(".extern D_L01_001D85FC, 4");
extern f32 weapon_menu_description_lower_rule_y;
__asm__(".extern D_L01_001D8600, 4");
extern f32 weapon_menu_description_upper_rule_y;
__asm__(".extern D_L01_001D8604, 4");
extern f32 weapon_menu_third_rule_y;
__asm__(".extern D_L01_001D8608, 4");
extern f32 weapon_menu_rule_width;
__asm__(".extern D_L01_001D860C, 4");
extern f32 weapon_menu_rule_height;
__asm__(".extern D_L01_001D8610, 4");
extern f32 D_L01_001D8614;
__asm__(".extern D_L01_001D8614, 4");
extern f32 D_L01_001D8618;
__asm__(".extern D_L01_001D8618, 4");
extern f32 D_L01_001D861C;
__asm__(".extern D_L01_001D861C, 4");
extern f32 D_L01_001D8620;
__asm__(".extern D_L01_001D8620, 4");
extern f32 weapon_menu_ammo_x;
__asm__(".extern D_L01_001D8624, 4");
extern f32 weapon_menu_ammo_y;
__asm__(".extern D_L01_001D8628, 4");
extern f32 weapon_menu_level_x;
__asm__(".extern D_L01_001D862C, 4");
extern f32 weapon_menu_level_y;
__asm__(".extern D_L01_001D8630, 4");
extern f32 D_L01_001D8634;
__asm__(".extern D_L01_001D8634, 4");
extern f32 D_L01_001D8638;
__asm__(".extern D_L01_001D8638, 4");
extern f32 weapon_menu_name_x;
__asm__(".extern D_L01_001D863C, 4");
extern f32 weapon_menu_name_y;
__asm__(".extern D_L01_001D8640, 4");
extern f32 weapon_menu_damage_text_x;
__asm__(".extern D_L01_001E0770, 4");
extern s32 weapon_menu_damage_text_x_is_set;
__asm__(".extern D_L01_001E0774, 4");
extern f32 weapon_menu_damage_text_y;
__asm__(".extern D_L01_001E0778, 4");
extern s32 weapon_menu_damage_text_y_is_set;
__asm__(".extern D_L01_001E077C, 4");
extern f32 weapon_menu_xp_text_x;
__asm__(".extern D_L01_001E0780, 4");
extern s32 weapon_menu_xp_text_x_is_set;
__asm__(".extern D_L01_001E0784, 4");
extern f32 weapon_menu_xp_text_y;
__asm__(".extern D_L01_001E0788, 4");
extern s32 weapon_menu_xp_text_y_is_set;
__asm__(".extern D_L01_001E078C, 4");
extern f32 weapon_menu_description_x;
__asm__(".extern D_L01_001E0790, 4");
extern s32 weapon_menu_description_x_is_set;
__asm__(".extern D_L01_001E0794, 4");
extern f32 weapon_menu_description_y;
__asm__(".extern D_L01_001E0798, 4");
extern s32 weapon_menu_description_y_is_set;
__asm__(".extern D_L01_001E079C, 4");
extern f32 weapon_menu_description_width;
__asm__(".extern D_L01_001E07A0, 4");
extern s32 weapon_menu_description_width_is_set;
__asm__(".extern D_L01_001E07A4, 4");
extern f32 weapon_menu_description_height;
__asm__(".extern D_L01_001E07A8, 4");
extern s32 weapon_menu_description_height_is_set;
__asm__(".extern D_L01_001E07AC, 4");
extern char weapon_menu_ammo_text[] __attribute__((section(".sdata")));
extern char weapon_menu_level_text[] __attribute__((section(".sdata")));
extern char weapon_menu_damage_text[] __attribute__((section(".sdata")));
extern char weapon_menu_xp_text[] __attribute__((section(".sdata")));
extern char weapon_menu_name_text[];
extern char weapon_menu_description_text[];
extern void *buffer_pool_take(s32);
extern s32 text_get(s32);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_container_create(s32);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 gui_container_add_eight(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern s32 gui_slot_assign(s32, s32);
extern void gui_textbox_set_options(s32, s32, s32, s32, s32, s32);
extern void gui_textbox_set_scroll_timing(s32, s32, s32, f32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern void weapon_menu_set_icons(void);
extern s32 gui_container_add_seven(s32, s32, s32, s32, s32, s32, s32, s32);
extern Obj *image_loader_get(s32);
extern s32 image_loader_configure(void *, s32, s32, s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);

/* Start callback of the weapon menu: builds the frame, the info panel, the weapon preview, the
   10 by 2 grid of item icons with their experience bars, and the image loader for the
   description pictures. */
void weapon_menu_start(void) {
    s32 i;
    s32 element_id;

    weapon_menu_shown_column = -1;
    weapon_menu_shown_row = -1;
    weapon_menu_dirty = 1;
    weapon_menu_buffer = (s32)buffer_pool_take(0);
    weapon_menu_image_work = weapon_menu_buffer + 0x9600;
    gui_frame_build(0x10, 0xD000B, 0xD0002, 0xD0003, 0xD0004, 0xD0000, 0xD0001, 0xD0005, 0xD0008, text_get(0x102), 0xD0006, 0x124, 0xD0007, 0xCD5, 8.7f);
    gui_text_create(0xD0009, text_get(0x1B80), 0x8066CCFF, 0.035f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD0009, 1);
    gui_text_create(0xD000A, text_get(0x1B81), 0x8066CCFF, 0.97f, 0.5f, 1.0f, 1.0f);
    gui_element_set_font(0xD000A, 1);
    gui_container_add_two(0xD000B, 0xD0009, 0xD000A);

    if (weapon_menu_damage_text_x_is_set == 0) {
        weapon_menu_damage_text_x_is_set = 1;
        weapon_menu_damage_text_x = weapon_menu_damage_x;
    }
    if (weapon_menu_damage_text_y_is_set == 0) {
        weapon_menu_damage_text_y_is_set = 1;
        weapon_menu_damage_text_y = weapon_menu_xp_box_y;
    }
    if (weapon_menu_xp_text_x_is_set == 0) {
        weapon_menu_xp_text_x_is_set = 1;
        weapon_menu_xp_text_x = weapon_menu_xp_box_x;
    }
    if (weapon_menu_xp_text_y_is_set == 0) {
        weapon_menu_xp_text_y_is_set = 1;
        weapon_menu_xp_text_y = weapon_menu_xp_box_y;
    }
    if (weapon_menu_description_x_is_set == 0) {
        weapon_menu_description_x_is_set = 1;
        weapon_menu_description_x = weapon_menu_rule_x;
    }
    if (weapon_menu_description_y_is_set == 0) {
        weapon_menu_description_y_is_set = 1;
        weapon_menu_description_y = (weapon_menu_description_lower_rule_y + weapon_menu_description_upper_rule_y) * 0.5f - 0.007212f;
    }
    if (weapon_menu_description_width_is_set == 0) {
        weapon_menu_description_width_is_set = 1;
        weapon_menu_description_width = weapon_menu_rule_width - 0.017577f;
    }
    if (weapon_menu_description_height_is_set == 0) {
        weapon_menu_description_height_is_set = 1;
        weapon_menu_description_height = (weapon_menu_description_lower_rule_y - weapon_menu_description_upper_rule_y) - 0.036059998f;
    }

    gui_container_create(0xE0001);
    gui_container_create(0xE0002);
    gui_text_create(0xE0003, (s32)weapon_menu_ammo_text, 0x8066CCFF, weapon_menu_ammo_x, weapon_menu_ammo_y, 1.0f, 1.0f);
    gui_text_create(0xE0004, (s32)weapon_menu_level_text, 0x8066CCFF, weapon_menu_level_x, weapon_menu_level_y, 1.0f, 1.0f);
    gui_text_create(0xE0005, text_get(0xBF4), 0x8066CCFF, D_L01_001D8634, D_L01_001D8638, 1.0f, 1.0f);
    gui_text_create(0xE0000, (s32)weapon_menu_name_text, 0x8066CCFF, weapon_menu_name_x, weapon_menu_name_y, 1.0f, 1.0f);
    gui_element_set_font(0xE0000, 1);
    gui_text_create(0xE0006, (s32)weapon_menu_damage_text, 0x8066CCFF, weapon_menu_damage_text_x, weapon_menu_damage_text_y, 1.0f, 1.0f);
    gui_text_create(0xE0007, (s32)weapon_menu_xp_text, 0x8066CCFF, weapon_menu_xp_text_x, weapon_menu_xp_text_y, 1.0f, 1.0f);
    gui_text_box_create(0xE0008, (s32)weapon_menu_description_text, 0x8066CCFF, weapon_menu_description_x, weapon_menu_description_y, weapon_menu_description_width, weapon_menu_description_height, 1.0f);
    gui_sprite_create(0xE0009, 0x332299DE, weapon_menu_xp_bar_x, weapon_menu_xp_bar_y, weapon_menu_xp_bar_width, weapon_menu_xp_bar_height, 0);
    gui_sprite_create(0xE0013, 0x192299DE, 0.0f, 0.0f, 0.07f, 0.08615385f, 0);
    gui_outline_create(0xE000A, 0x332299DE, weapon_menu_xp_box_x, weapon_menu_xp_bar_y, weapon_menu_xp_frame_width, weapon_menu_xp_frame_height, 0.005f, 0.004f);
    gui_outline_create(0xE0010, 0x332299DE, weapon_menu_damage_x, D_L01_001D85C0, D_L01_001D85C4, D_L01_001D85C8, 0.005f, 0.004f);
    gui_outline_create(0xE0014, 0x332299DE, D_L01_001D85DC, D_L01_001D85E0, D_L01_001D85E4, D_L01_001D85E8, 0.005f, 0.004f);
    gui_outline_create(0xE0011, 0x332299DE, weapon_menu_xp_box_x, weapon_menu_xp_box_y, weapon_menu_xp_box_width, weapon_menu_xp_box_height, 0.005f, 0.004f);
    gui_outline_create(0xE000C, 0x332299DE, weapon_menu_rule_x, weapon_menu_description_lower_rule_y, weapon_menu_rule_width, weapon_menu_rule_height, 0.005f, 0.004f);
    gui_outline_create(0xE000D, 0x332299DE, weapon_menu_rule_x, weapon_menu_description_upper_rule_y, weapon_menu_rule_width, weapon_menu_rule_height, 0.005f, 0.004f);
    gui_outline_create(0xE000E, 0x332299DE, weapon_menu_rule_x, weapon_menu_third_rule_y, weapon_menu_rule_width, weapon_menu_rule_height, 0.005f, 0.004f);
    gui_sprite_create(0xE000F, 0x332299DE, D_L01_001D8614, D_L01_001D8618, D_L01_001D861C, D_L01_001D8620, 0);
    gui_sprite_create(0xE0012, 0x80808080, weapon_menu_picture_x, weapon_menu_picture_y, weapon_menu_picture_width, weapon_menu_picture_height, 0);
    gui_element_set_corner_colours(0xE0009, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
    func_L01_00516B90(0xE0009, 1, 3);
    gui_element_set_font(0xE0006, 1);
    gui_model_create(0xE000B, 0x37, 0x332299DE, weapon_menu_grid_x + 0.0f * weapon_menu_column_step, weapon_menu_top_row_y, 1.0f, 1.0f, 0.0f);
    gui_element_set_flags(0xE0003, 0x40, 1);
    gui_element_set_flags(0xE0004, 0x40, 1);
    gui_element_set_flags(0xE0005, 0x40, 1);
    gui_element_set_flags(0xE0000, 0x40, 1);
    gui_element_set_flags(0xE0008, 0x40, 1);
    gui_element_set_flags(0xE0007, 0x40, 1);
    gui_element_set_flags(0xE0006, 0x40, 1);
    gui_element_set_font(0xE0003, 1);
    gui_element_set_font(0xE0008, 1);
    gui_element_set_font(0xE0004, 1);
    gui_element_set_font(0xE0007, 1);
    gui_element_set_font(0xE0008, 1);
    gui_container_add_eight(0xE0001, 0xE0003, 0xE0004, 0xE0000, 0xE000B, 0xE0009, 0xE000C, 0xE000D, 0xE000E);
    gui_container_add_eight(0xE0001, 0xE0010, 0xE0011, 0xE0006, 0xE0007, 0xE0008, 0xE000F, 0xE0012, 0xE0002);
    gui_container_add_two(0xE0002, 0xE0014, 0xE000A);
    gui_element_set_position(0xE000B, 0.1f, 0.1f);
    gui_slot_assign(0x13, 0xE0001);
    gui_textbox_set_options(0xE0008, 1, 1, 1, 0, 0);
    gui_textbox_set_scroll_timing(0xE0008, 0x64, 0, 0.0005f);
    gui_sprite_create(0xE0058, 0x706EC8FF, 0.630249f, 0.195417f, 0.07f, 0.08615385f, 0);
    gui_sprite_create(0xE0059, 0x706EC8FF, 0.630249f, 0.195417f, 0.07f, 0.08615385f, 0);
    gui_sprite_create(0xE005A, 0x706EC8FF, 0.630249f, 0.195417f, 0.07f, 0.08615385f, 0);
    gui_element_set_sprite(0xE0058, 0xED54);
    gui_element_set_sprite(0xE0059, 0xED52);
    gui_element_set_sprite(0xE005A, 0xED53);
    gui_element_set_visible(0xE0058, 0);
    gui_element_set_visible(0xE0059, 0);
    gui_element_set_visible(0xE005A, 0);
    gui_container_add_three(0xE0002, 0xE0058, 0xE0059, 0xE005A);

    gui_container_create(0xE0016);
    for (i = 0; i < 10; i++) {
        element_id = i + 0xE0017;
        gui_model_create(element_id, 0x37, 0x332299DE, weapon_menu_grid_x + (f32)i * weapon_menu_column_step, weapon_menu_top_row_y, 1.0f, 1.0f, 0.0f);
        gui_container_add(0xE0016, element_id);
    }
    gui_container_create(0xE0021);
    for (i = 0; i < 10; i++) {
        element_id = i + 0xE0022;
        gui_model_create(element_id, 0x37, 0x332299DE, weapon_menu_grid_x + (f32)i * weapon_menu_column_step, weapon_menu_bottom_row_y, 1.0f, 1.0f, 0.0f);
        gui_container_add(0xE0021, element_id);
    }
    gui_container_create(0xE002C);
    for (i = 0; i < 10; i++) {
        element_id = i + 0xE002D;
        gui_sprite_create(element_id, 0x706EC8FF, weapon_menu_icon_x + (f32)i * weapon_menu_icon_step + 0.001953f, weapon_menu_top_icon_y + -0.004808f, 0.07f, 0.08615385f, 0);
        gui_container_add(0xE002C, element_id);
    }
    gui_container_create(0xE0037);
    for (i = 0; i < 10; i++) {
        element_id = i + 0xE0038;
        gui_sprite_create(element_id, 0x706EC8FF, weapon_menu_icon_x + (f32)i * weapon_menu_column_step + 0.001953f, weapon_menu_bottom_icon_y + -0.004808f, 0.07f, 0.08615385f, 0);
        gui_container_add(0xE0037, element_id);
    }
    gui_container_create(0xE0042);
    for (i = 0; i < 10; i++) {
        f32 x;
        f32 y;
        element_id = i + 0xE0043;
        x = weapon_menu_icon_bar_x + (f32)i * weapon_menu_icon_bar_step;
        y = x + ((i == 6 || i == 8) ? 0.001953f : 0.0f);
        gui_sprite_create(element_id, 0x706EC8FF, y, weapon_menu_top_icon_bar_y - 0.004808f, weapon_menu_icon_bar_width, weapon_menu_icon_bar_height, 0);
        gui_element_set_corner_colours(element_id, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
        func_L01_00516B90(element_id, 1, 3);
        gui_container_add(0xE0042, element_id);
    }
    gui_container_create(0xE004D);
    for (i = 0; i < 10; i++) {
        f32 x;
        f32 y;
        element_id = i + 0xE004E;
        x = weapon_menu_icon_bar_x + (f32)i * weapon_menu_icon_bar_step;
        y = x + ((i == 6 || i == 8) ? 0.001953f : 0.0f);
        gui_sprite_create(element_id, 0x706EC8FF, y, weapon_menu_bottom_icon_bar_y - 0.004808f, weapon_menu_icon_bar_width, weapon_menu_icon_bar_height, 0);
        gui_element_set_corner_colours(element_id, 0x60336600, 0x6095C862, 0x60336600, 0x6095C862);
        func_L01_00516B90(element_id, 1, 3);
        gui_container_add(0xE004D, element_id);
    }
    weapon_menu_set_icons();
    gui_container_create(0xE0015);
    gui_container_add_seven(0xE0015, 0xE0013, 0xE0016, 0xE0021, 0xE002C, 0xE0037, 0xE0042, 0xE004D);
    gui_slot_assign(0x11, 0xE0015);
    image_loader_configure(image_loader_get(0), weapon_menu_buffer, weapon_menu_image_work, disc_toc.f4954, (s32)disc_toc.f64C8);
    gui_sprite_set_image_loader_by_id(0xE0012, (s32)image_loader_get(0));
    gui_element_set_sprite(0xE0012, 0);
    gui_element_set_visible(0xE0012, 0);
    gui_sprite_set_fade_frames_by_id(0xE0012, 1, 8);
}
/* localdecomp:end func_L01_00484AF8 */
