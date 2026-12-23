#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/galaxy_map_menu_build.h"

typedef struct {
    int f0;
    char pad[64];
} S_002EA318;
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

/* declared by functions of L01_004838A0.c, which this file was cut from */
extern s32 gui_element_set_sprite(s32, s32);
extern void gui_element_set_position(s32 a0, f32 a1, f32 a2);
extern void gui_element_set_flags(s32, s32, s32);
extern Obj *image_loader_get(s32);
extern void gui_element_set_position(s32, f32, f32);
extern s32 text_get(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 level_sound_play(s32, s32, s32);
extern void gui_element_set_flags(int, int, int);
extern void galaxy_map_menu_build();

/* localdecomp:start func_L01_0048A0A0 */
typedef struct { s32 text; s32 unused; } GalaxyMapPlanetText;
typedef struct { u8 pad[0x10]; f32 value; u8 rest[0x10]; } V_0048A0A0;
extern GalaxyMapEntry galaxy_map_entries[];
extern GalaxyMapPlanetText level_name_text_table[];
extern V_0048A0A0 D_L01_002EAB80[];
extern s32 galaxy_map_text_buffers;
extern s32 D_L01_001E08B4_0048A0A0;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern char D_L01_001D8BA0[];
extern s32 text_get(s32);
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void func_L01_00437548(void);
extern void objectives_refresh_all(void);
extern s32 color_pulse_blend(u32, u32, s32, s32, s32, s32);
extern void pause_menu_text_buffers_clear(void);
extern void galaxy_map_list_build(void);
extern void galaxy_map_build_entry_texts(void);
extern void galaxy_map_images_init(void);
extern void gui_frame_build(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern void gui_element_set_flags(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern void gui_l01_container_create(s32);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);
extern void gui_container_set_flags(s32, s32, s32);
extern Obj *image_loader_get(s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 galaxy_map_select_preselected(void);
extern void galaxy_map_select_objective_level(void);
extern void galaxy_map_set_state(s32);
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern s32 list_widget_get(s32);
extern void list_widget_select_row(void *, s32);
extern u8 func_L01_0047E4A0(void);
extern void func_L01_0047E490(void);
extern s32 level_sound_play(s32, s32, s32);
extern f32 D_L01_001D8B50;
__asm__(".extern D_L01_001D8B50, 4");
extern f32 galaxy_map_list_text_scale;
__asm__(".extern D_L01_001D8A64, 4");
extern f32 D_L01_001D8A88;
__asm__(".extern D_L01_001D8A88, 4");
extern s32 D_L01_001D8A70;
__asm__(".extern D_L01_001D8A70, 4");
extern f32 D_L01_001D8A74;
__asm__(".extern D_L01_001D8A74, 4");
extern f32 D_L01_001D8A78;
__asm__(".extern D_L01_001D8A78, 4");
extern f32 D_L01_001D8A7C;
__asm__(".extern D_L01_001D8A7C, 4");
extern f32 D_L01_001D8A80;
__asm__(".extern D_L01_001D8A80, 4");
extern f32 D_L01_001D8A84;
__asm__(".extern D_L01_001D8A84, 4");
extern f32 D_L01_001D8A98;
__asm__(".extern D_L01_001D8A98, 4");
extern f32 D_L01_001D8A9C;
__asm__(".extern D_L01_001D8A9C, 4");
extern f32 D_L01_001D8AA0;
__asm__(".extern D_L01_001D8AA0, 4");
extern s32 D_L01_001D8A8C;
__asm__(".extern D_L01_001D8A8C, 4");
extern f32 D_L01_001D8A90;
__asm__(".extern D_L01_001D8A90, 4");
extern f32 D_L01_001D8A94;
__asm__(".extern D_L01_001D8A94, 4");
extern f32 D_L01_001D8AB8;
__asm__(".extern D_L01_001D8AB8, 4");
extern f32 D_L01_001D8ABC;
__asm__(".extern D_L01_001D8ABC, 4");
extern s32 D_L01_001D8AA4;
__asm__(".extern D_L01_001D8AA4, 4");
extern f32 D_L01_001D8AA8;
__asm__(".extern D_L01_001D8AA8, 4");
extern f32 D_L01_001D8AAC;
__asm__(".extern D_L01_001D8AAC, 4");
extern f32 D_L01_001D8AB0;
__asm__(".extern D_L01_001D8AB0, 4");
extern f32 D_L01_001D8AB4;
__asm__(".extern D_L01_001D8AB4, 4");
extern s32 D_L01_001D8AC4;
__asm__(".extern D_L01_001D8AC4, 4");
extern f32 D_L01_001D8AC8;
__asm__(".extern D_L01_001D8AC8, 4");
extern f32 D_L01_001D8ACC;
__asm__(".extern D_L01_001D8ACC, 4");
extern f32 D_L01_001D8AD0;
__asm__(".extern D_L01_001D8AD0, 4");
extern f32 D_L01_001D8AD4;
__asm__(".extern D_L01_001D8AD4, 4");
extern s32 D_L01_001D8AC0;
__asm__(".extern D_L01_001D8AC0, 4");
extern f32 D_L01_001D8ADC;
__asm__(".extern D_L01_001D8ADC, 4");
extern f32 D_L01_001D8AE0;
__asm__(".extern D_L01_001D8AE0, 4");
extern f32 D_L01_001D8AE4;
__asm__(".extern D_L01_001D8AE4, 4");
extern f32 D_L01_001D8AE8;
__asm__(".extern D_L01_001D8AE8, 4");
extern s32 D_L01_001D8AD8;
__asm__(".extern D_L01_001D8AD8, 4");
extern f32 D_L01_001D8B00;
__asm__(".extern D_L01_001D8B00, 4");
extern f32 D_L01_001D8B04;
__asm__(".extern D_L01_001D8B04, 4");
extern f32 D_L01_001D8AF8;
__asm__(".extern D_L01_001D8AF8, 4");
extern f32 D_L01_001D8AFC;
__asm__(".extern D_L01_001D8AFC, 4");
extern s32 D_L01_001D8AEC;
__asm__(".extern D_L01_001D8AEC, 4");
extern f32 D_L01_001D8AF0;
__asm__(".extern D_L01_001D8AF0, 4");
extern f32 D_L01_001D8AF4;
__asm__(".extern D_L01_001D8AF4, 4");
extern f32 D_L01_001D8B08;
__asm__(".extern D_L01_001D8B08, 4");
extern f32 D_L01_001D8B0C;
__asm__(".extern D_L01_001D8B0C, 4");
extern f32 D_L01_001D8B10;
__asm__(".extern D_L01_001D8B10, 4");
extern f32 D_L01_001D8B14;
__asm__(".extern D_L01_001D8B14, 4");
extern s32 D_L01_001D8B18;
__asm__(".extern D_L01_001D8B18, 4");
extern f32 galaxy_map_center_x;
__asm__(".extern D_L01_001D8B1C, 4");
extern f32 galaxy_map_center_y;
__asm__(".extern D_L01_001D8B20, 4");
extern f32 galaxy_map_base_width;
__asm__(".extern D_L01_001D8B24, 4");
extern f32 galaxy_map_base_height;
__asm__(".extern D_L01_001D8B28, 4");
extern f32 D_L01_001D8B90;
__asm__(".extern D_L01_001D8B90, 4");
extern f32 D_L01_001D8B94;
__asm__(".extern D_L01_001D8B94, 4");
extern f32 D_L01_001D8B98;
__asm__(".extern D_L01_001D8B98, 4");
extern f32 D_L01_001D8B9C;
__asm__(".extern D_L01_001D8B9C, 4");
extern s32 galaxy_map_overlay_color;
__asm__(".extern D_L01_001D8B8C, 4");
extern f32 galaxy_map_list_center_x;
__asm__(".extern D_L01_001D8B2C, 4");
extern f32 D_L01_001D8B30;
__asm__(".extern D_L01_001D8B30, 4");
extern f32 D_L01_001D8B34;
__asm__(".extern D_L01_001D8B34, 4");
extern f32 D_L01_001D8B38;
__asm__(".extern D_L01_001D8B38, 4");
extern f32 D_L01_001D8B3C;
__asm__(".extern D_L01_001D8B3C, 4");
extern f32 D_L01_001D8B40;
__asm__(".extern D_L01_001D8B40, 4");
extern s32 D_L01_001D8B44;
__asm__(".extern D_L01_001D8B44, 4");
extern f32 D_L01_001D8B48;
__asm__(".extern D_L01_001D8B48, 4");
extern f32 D_L01_001D8B4C;
__asm__(".extern D_L01_001D8B4C, 4");
extern f32 D_L01_001D8B54;
__asm__(".extern D_L01_001D8B54, 4");
extern s32 D_L01_001D8B58;
__asm__(".extern D_L01_001D8B58, 4");
extern f32 D_L01_001D8B5C;
__asm__(".extern D_L01_001D8B5C, 4");
extern f32 D_L01_001D8B60;
__asm__(".extern D_L01_001D8B60, 4");
extern f32 D_L01_001D8B70;
__asm__(".extern D_L01_001D8B70, 4");
extern f32 D_L01_001D8B74;
__asm__(".extern D_L01_001D8B74, 4");
extern s32 D_L01_001D8B64;
__asm__(".extern D_L01_001D8B64, 4");
extern f32 D_L01_001D8B68;
__asm__(".extern D_L01_001D8B68, 4");
extern f32 D_L01_001D8B6C;
__asm__(".extern D_L01_001D8B6C, 4");
extern f32 D_L01_001D8B88;
__asm__(".extern D_L01_001D8B88, 4");
extern f32 D_L01_001D8B84;
__asm__(".extern D_L01_001D8B84, 4");
extern f32 D_L01_001D8B7C;
__asm__(".extern D_L01_001D8B7C, 4");
extern f32 D_L01_001D8B80;
__asm__(".extern D_L01_001D8B80, 4");
extern s32 D_L01_001D8B78;
__asm__(".extern D_L01_001D8B78, 4");
extern s32 galaxy_map_entry_count;
__asm__(".extern D_L01_001D8A3C, 4");
extern s32 galaxy_map_shown_entry;
__asm__(".extern D_L01_001D8A2C, 4");
extern s32 galaxy_map_overlay_entry;
__asm__(".extern D_L01_001D8A30, 4");
extern s32 galaxy_map_cursor_entry;
__asm__(".extern D_L01_001D8A34, 4");
/* Builds the pause menu's planet map page: first finds the widest planet title to size the list
   text, then creates the list, the map image with its marker, the detail texts and the image
   loaders, and selects the first visitable planet or the one asked for beforehand. */
void galaxy_map_menu_build(void) {
    s32 i;
    s32 element;
    s32 title;
    f32 scale;
    for(i=0;i<60;i++) {
        if(galaxy_map_entries[i].id>0) title=level_name_text_table[galaxy_map_entries[i].id%60].text;
        else title=level_name_text_table[1].text;
        if(title) {
            scale=font_fit_scale(text_get(title),-1,(s32)(D_L01_001D8B50*512.0f),0.0f);
            if(scale<galaxy_map_list_text_scale) galaxy_map_list_text_scale=scale;
        }
    }
    func_L01_00437548();
    objectives_refresh_all();
    color_pulse_blend(0x20000000,0x402299DE,20,0,1,0);
    pause_menu_text_buffers_clear();
    galaxy_map_list_build();
    galaxy_map_build_entry_texts();
    galaxy_map_images_init();
    gui_frame_build(16,0xD000B,0xD0000,0xD0001,0xD0002,0xD0003,0xD0004,0xD0005,0xD0008,text_get(0x111),0xD0006,0x124,0xD0007,0xCD5,9.75f);
    gui_text_create(0x130028,text_get(0x15C6),0x8066CCFF,0.5f,0.932f,0.9f,0.9f);
    func_L01_00516B90(0x130028,3,3);
    gui_element_set_flags(0x130028,0x40,1);
    gui_container_add(0xD000B,0x130028);
    gui_l01_container_create(0x130004);
    gui_outline_create(0x130006,D_L01_001D8A70,D_L01_001D8A74,D_L01_001D8A78,D_L01_001D8A7C,D_L01_001D8A80,D_L01_001D8A84,D_L01_001D8A88);
    gui_text_box_create(0x130005,D_L01_001E08B4_0048A0A0,D_L01_001D8A8C,D_L01_001D8A90,D_L01_001D8A94,D_L01_001D8A98,D_L01_001D8A9C,D_L01_001D8AA0);
    gui_element_set_shadow_offset(0x130005,D_L01_001D8AA0*0.005f,D_L01_001D8AA0*0.005f);
    gui_element_set_flags(0x130005,0x40,1);
    gui_container_add_two(0x130004,0x130006,0x130005);
    gui_l01_container_create(0x130007);
    gui_outline_create(0x130008,D_L01_001D8AA4,D_L01_001D8AA8,D_L01_001D8AAC,D_L01_001D8AB0,D_L01_001D8AB4,D_L01_001D8AB8,D_L01_001D8ABC);
    gui_sprite_create(0x130009,D_L01_001D8AC4,D_L01_001D8AC8,D_L01_001D8ACC,D_L01_001D8AD0,D_L01_001D8AD4,D_L01_001D8AC0);
    gui_text_create_shadowed(0x13000A,galaxy_map_text_buffers,D_L01_001D8AD8,D_L01_001D8ADC,D_L01_001D8AE0,D_L01_001D8AE4,D_L01_001D8AE8,0.005f,0.005f);
    func_L01_00516B90(0x13000A,3,3);
    gui_container_add_three(0x130007,0x130008,0x130009,0x13000A);
    gui_l01_container_create(0x13000B);
    gui_outline_create(0x13000C,D_L01_001D8AEC,D_L01_001D8AF0,D_L01_001D8AF4,D_L01_001D8AF8,D_L01_001D8AFC,D_L01_001D8B00,D_L01_001D8B04);
    gui_l01_container_create(0x13000D);
    gui_element_set_position(0x13000D,D_L01_001D8B08,D_L01_001D8B0C);
    gui_element_set_size(0x13000D,D_L01_001D8B10,D_L01_001D8B14);
    gui_container_set_flags(0x13000D,1,1);
    gui_sprite_create(0x13000E,D_L01_001D8B18,galaxy_map_center_x,galaxy_map_center_y,galaxy_map_base_width,galaxy_map_base_height,0);
    gui_sprite_create(0x13000F,galaxy_map_overlay_color,D_L01_001D8B90,D_L01_001D8B94,D_L01_001D8B98,D_L01_001D8B9C,0);
    gui_container_add_two(0x13000D,0x13000E,0x13000F);
    gui_container_add_two(0x13000B,0x13000D,0x13000C);
    gui_sprite_set_image_loader_by_id(0x13000E,(s32)image_loader_get(0));
    gui_sprite_set_image_loader_by_id(0x13000F,(s32)image_loader_get(1));
    gui_element_set_sprite(0x13000E,1);
    gui_element_set_sprite(0x13000F,1);
    gui_l01_container_create(0x130010);
    gui_outline_create(0x130011,0x332299DE,galaxy_map_list_center_x,D_L01_001D8B30,D_L01_001D8B34,D_L01_001D8B38,D_L01_001D8B3C,D_L01_001D8B40);
    gui_l01_container_create(0x13001B);
    for(i=0;i<8;i++) gui_sprite_create(0x13001C+i,D_L01_001D8B44,D_L01_001D8B48,D_L01_001D8B4C,D_L01_001D8B50,D_L01_001D8B54,0);
    gui_l01_container_create(0x130012);
    for(i=0;i<7;i++) {
        element=0x130013+i;
        gui_text_create_shadowed(element,(s32)D_L01_001D8BA0,D_L01_001D8B58,D_L01_001D8B5C,D_L01_001D8B60,galaxy_map_list_text_scale,galaxy_map_list_text_scale,0.005f,0.005f);
        func_L01_00516B90(element,3,3);
    }
    gui_container_add_three(0x130010,0x130011,0x13001B,0x130012);
    gui_l01_container_create(0x130025);
    gui_outline_create(0x130026,D_L01_001D8B64,D_L01_001D8B68,D_L01_001D8B6C,D_L01_001D8B70,D_L01_001D8B74,D_L01_001D8A84,D_L01_001D8A88);
    gui_sprite_create(0x130027,D_L01_001D8B78,D_L01_001D8B7C,D_L01_001D8B80,D_L01_001D8B84-(D_L01_001D8A84+D_L01_001D8A84),D_L01_001D8B88-(D_L01_001D8A88+D_L01_001D8A88),0);
    gui_container_add_two(0x130025,0x130026,0x130027);
    gui_sprite_set_image_loader_by_id(0x130027,(s32)image_loader_get(2));
    gui_element_set_sprite(0x13000E,1);
    gui_l01_container_create(0x130003);
    gui_container_add_five(0x130003,0x130004,0x130007,0x13000B,0x130010,0x130025);
    gui_slot_assign(17,0x130003);
    for(i=0;i<23;i++) if(D_L01_002EAB80[i].value<0.0f) D_L01_002EAB80[i].value=8.0f;
    gui_element_set_font(0x130005,1);
    galaxy_map_shown_entry=-1;
    for(i=0;galaxy_map_shown_entry<0&&i<galaxy_map_entry_count;i++) {
        if(galaxy_map_entries[i].flag) galaxy_map_shown_entry=i;
    }
    if(galaxy_map_shown_entry<0) galaxy_map_shown_entry=0;
    if(!galaxy_map_select_preselected()) galaxy_map_select_objective_level();
    galaxy_map_cursor_entry=galaxy_map_shown_entry;
    galaxy_map_overlay_entry=galaxy_map_shown_entry;
    list_widget_select_row((void *)list_widget_get(0),galaxy_map_shown_entry);
    galaxy_map_set_state(0);
    gui_element_set_visible(0x130027,0);
    gui_sprite_set_fade_frames_by_id(0x130027,1,8);
    if(level_current!=12 && level_current!=18 && !func_L01_0047E4A0()) {
        func_L01_0047E490();
        level_sound_play(18,0,0);
    }
}
/* localdecomp:end func_L01_0048A0A0 */
