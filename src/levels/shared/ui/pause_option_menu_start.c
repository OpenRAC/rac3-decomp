#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/pause_option_menu_start.h"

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
} QuickSelectWeaponRow;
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
extern s32 gui_screen_set_next(s32);
extern void *pause_menu_exit_screen(void);

/* localdecomp:start func_L01_00483928 */
typedef struct {
    s32 id;
    s32 text;
    s32 pad[2];
} PauseOptionRowText;

__asm__(".extern D_L01_001D84E4, 4");
__asm__(".extern D_L01_001D84E8, 4");
__asm__(".extern D_L01_001D84EC, 4");
__asm__(".extern D_L01_001D84F0, 4");
__asm__(".extern D_L01_001D84F4, 4");
__asm__(".extern D_L01_001D84F8, 4");
__asm__(".extern D_L01_001D84FC, 4");
__asm__(".extern D_L01_001D8500, 4");
__asm__(".extern D_L01_001D84B0_00483928, 8");
__asm__(".extern D_L01_001E06F0, 8");
extern f32 pause_option_menu_frame_scale;
extern f32 pause_option_menu_highlight_height;
extern f32 pause_option_menu_highlight_width;
extern f32 pause_option_menu_row_step;
extern f32 pause_option_menu_corner_offset_x;
extern f32 pause_option_menu_corner_offset_y;
extern f32 pause_option_menu_centre_width;
extern f32 pause_option_menu_centre_height;
extern PauseOptionRowText pause_option_menu_rows[] __attribute__((section(".sdata")));
extern PauseOptionRowText pause_option_menu_rows_00483928[] __attribute__((section(".sdata")));
extern char pause_option_menu_third_label[] __attribute__((section(".sdata")));
extern u8 display_is_50hz[];

extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_element_set_sprite(s32, s32);
extern s32 gui_container_create(s32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 text_get(s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern int libc_strlen();
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_container_add_three(s32, s32, s32, s32);
extern s32 gui_element_set_position(s32, f32, f32);
extern s32 gui_element_set_size(s32, f32, f32);

/* Start callback of a three-option menu: builds four corner pieces, a panel and a center piece,
   then the three option texts (the third with control byte 0x12 and colons removed) stacked
   vertically. */
void pause_option_menu_start(void) {
    u8 *label;
    u32 i;
    s32 length;
    s32 k;
    f32 spacing;

    gui_sprite_create(0x100000, 0x80808080, 0, pause_option_menu_corner_offset_x + 0.5f, pause_option_menu_corner_offset_y + 0.5f, pause_option_menu_frame_scale, pause_option_menu_frame_scale);
    func_L01_00516B90(0x100000, 2, 2);
    gui_element_set_sprite(0x100000, 0xED93);
    gui_sprite_create(0x100001, 0x80808080, 0, 0.5f - pause_option_menu_corner_offset_x, pause_option_menu_corner_offset_y + 0.5f, -pause_option_menu_frame_scale, pause_option_menu_frame_scale);
    func_L01_00516B90(0x100001, 2, 2);
    gui_element_set_sprite(0x100001, 0xED93);
    gui_sprite_create(0x100002, 0x80808080, 0, pause_option_menu_corner_offset_x + 0.5f, 0.5f - pause_option_menu_corner_offset_y, pause_option_menu_frame_scale, -pause_option_menu_frame_scale);
    func_L01_00516B90(0x100002, 2, 2);
    gui_element_set_sprite(0x100002, 0xED93);
    gui_sprite_create(0x100003, 0x80808080, 0, 0.5f - pause_option_menu_corner_offset_x, 0.5f - pause_option_menu_corner_offset_y, -pause_option_menu_frame_scale, -pause_option_menu_frame_scale);
    func_L01_00516B90(0x100003, 2, 2);
    gui_element_set_sprite(0x100003, 0xED93);
    gui_sprite_create(0xD0028, 0x36808080, 0, 0.5f, 0.5f, pause_option_menu_highlight_width, pause_option_menu_highlight_height);
    func_L01_00516B90(0xD0028, 3, 3);
    gui_sprite_create(0x100004, 0x80808080, 0, 0.5f, 0.5f, pause_option_menu_centre_width * pause_option_menu_frame_scale, pause_option_menu_centre_height * pause_option_menu_frame_scale);
    func_L01_00516B90(0x100004, 3, 3);
    gui_element_set_sprite(0x100004, 0xED89);
    gui_container_create(0xD000B);
    gui_container_add_six(0xD000B, 0x100004, 0x100000, 0x100001, 0x100002, 0x100003, 0xD0028);
    gui_slot_assign(0x10, 0xD000B);

    label = (u8 *)text_get(pause_option_menu_rows[2].text);
    gui_text_create(0xD000C, text_get(pause_option_menu_rows[0].text), 0x8066CCFF, 0.0f, 0.0f, 1.0f, 1.0f);
    gui_text_create(0xD000D, text_get(pause_option_menu_rows[1].text), 0x8066CCFF, 0.0f, 0.0f, 1.0f, 1.0f);
    length = 0;
    for (i = 0; i < libc_strlen(label); i++) {
        if (label[i] != 0x12 && label[i] != ':') {
            pause_option_menu_third_label[length++] = label[i];
        }
    }
    pause_option_menu_third_label[length] = 0;
    gui_text_create(0xD000E, (s32)pause_option_menu_third_label, 0x8066CCFF, 0.0f, 0.0f, 1.0f, 1.0f);
    gui_element_set_flags(0xD000C, 0x40, 1);
    gui_element_set_flags(0xD000D, 0x40, 1);
    gui_element_set_flags(0xD000E, 0x40, 1);
    gui_container_create(0xD0025);
    gui_container_add_three(0xD0025, 0xD000C, 0xD000D, 0xD000E);
    gui_slot_assign(0x11, 0xD0025);

    spacing = pause_option_menu_row_step * 2.0f;
    for (k = 0; k < 3; k++) {
        gui_element_set_position(pause_option_menu_rows_00483928[k].id, 0.5f, 0.5f - spacing * 0.5f + spacing * (f32)k * 0.5f);
        if (display_is_50hz[0xB7] >= 2) {
            gui_element_set_size(pause_option_menu_rows_00483928[k].id, 0.7f, 0.8f);
        }
    }
}
/* localdecomp:end func_L01_00483928 */
