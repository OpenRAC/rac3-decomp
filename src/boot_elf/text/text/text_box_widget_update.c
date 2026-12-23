#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/text_box_widget_update.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void *model_widget_construct();
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
/* --- end of declarations from other files --- */

/* declarations of 3EAB38.c's earlier functions (tools/port_from_us.py) */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern s32 gui_text_type_id[];
extern u8 gui_handlers_removed_f32x2;
extern void *gui_handlers_find_f32x2(HT_8 *, u32);
extern s32 gui_text_type_id_g;
extern void gui_element_get_position_front();
extern u8 gui_handlers_removed_get_pair;
extern void *gui_handlers_find_get_pair(HT_8 *, u32);
extern s32 gui_text_type_id_g;
extern u8 gui_handlers_removed_set_text;
extern void *gui_handlers_find_set_text(HT_8 *, u32);
extern s32 gui_text_type_id[];
extern s32 gui_text_type_id_g;
extern u8 gui_handlers_removed_value;
extern void *gui_handlers_find_value(HT_8 *, u32);
extern s32 gui_text_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
extern u8 gui_handlers_removed_s32x2;
extern void *gui_handlers_find_s32x2(HT_8 *, u32);
extern s32 gui_text_type_id_g;
extern s32 gui_element_test_flags();
extern u8 gui_handlers_removed_get_flag;
extern void *gui_handlers_find_get_flag(HT_8 *, u32);
extern s32 gui_text_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
extern s32 gui_text_type_id_g;
extern void gui_element_get_alignment_front();
extern u8 gui_handlers_removed_get_alignment;
extern void *gui_handlers_find_get_alignment(HT_8 *, u32);
extern s32 gui_text_type_id[];
typedef struct { u8 b[16]; } V16_func_003E5D08;
extern s32 gui_text_type_id_func_003E5D08;
extern V16_func_003E5D08 gui_root_rect_func_003E5D08;
extern u8 gui_handlers_removed_get_bounds;
extern void *gui_handlers_find_get_bounds(HT_8 *, u32);
extern s32 gui_text_type_id_g;
typedef struct {
    u8 pad0[4];
    s32 count;
    struct {
        u32 key;
        void *value;
    } entries[3];
} Table_003E5F00;
extern u8 gui_handlers_removed_small_value;
extern void *gui_small_handlers_find_value(void *, u32);
extern s32 gui_text_box_type_id[];
extern void gui_element_set_position_front(void *, f32, f32);
extern s32 gui_text_box_type_id_g;
extern void gui_element_get_position_front();
extern s32 gui_text_box_type_id_g;
extern void text_box_widget_set_text();
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
extern s32 gui_text_box_type_id_003EBA28;
extern void text_box_widget_set_second_text(void *, s32, s16, s16, s32);
extern u8 gui_handlers_removed_s32_s16_s16_s32;
extern void *gui_handlers_find_s32_s16_s16_s32(HT_8 *, u32);
extern s32 gui_text_box_type_id[];
extern void gui_element_set_size_front(void *, f32, f32);
extern s32 gui_text_box_type_id_g;
extern void text_box_widget_set_color(void *, s32);
extern s32 gui_text_box_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_text_box_type_id_g;
extern s32 gui_element_test_flags();
extern s32 gui_text_box_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
extern s32 gui_text_box_type_id_g;
extern void gui_element_get_alignment_front();
extern s32 gui_text_box_type_id[];
typedef struct { u8 b[16]; } V16_003E6538;
extern s32 gui_text_box_type_id_003EBE58;
extern V16_003E6538 gui_root_rect;
extern s32 gui_text_box_type_id[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
typedef struct {
    u8 pad0[4];
    s32 count;
    struct { u32 key; void *value; } entries[3];
} Table_003E6680;
extern u8 gui_handlers_removed_small_f32x2;
extern void *gui_small_handlers_find_f32x2(void *, u32);
extern s32 gui_text_box_type_id[];
extern void text_box_widget_set_scale(void *, f32);
extern s32 gui_handlers_removed_small_f32;
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
extern s32 gui_small_handlers_find_f32();
extern s32 gui_text_box_type_id[];
extern void text_box_widget_set_line_spacing(void *, f32);
extern s32 gui_text_box_type_id[];
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
extern s32 gui_text_box_type_id_g;
extern s32 text_box_widget_get_line_spacing();
extern u8 gui_handlers_removed_get_value;
extern void *gui_handlers_find_get_value(HT_8 *, u32);
extern s32 gui_text_box_type_id_g;
extern s32 text_box_widget_get_end_position();
extern s32 gui_text_box_type_id_g;
extern void text_box_widget_set_font(void *, s32);
extern s32 gui_sprite_type_id[];
extern s32 gui_sprite_type_id_g;
extern void gui_element_get_position_front();
extern s32 gui_sprite_type_id[];
typedef struct V_3E6C80 { u8 pad[0x10]; s32 (*fn)(void *, s32); } V_3E6C80;
typedef struct { u8 pad[8]; V_3E6C80 *vt; } O_3E6C80;
extern s32 gui_sprite_type_id_003EC5A0;
extern void image_widget_set_colors();
typedef struct S_3E6CE8 S_3E6CE8;
typedef struct { u8 pad[0x10]; s32 (*fn)(S_3E6CE8 *, s32); } V_3E6CE8;
struct S_3E6CE8 { u8 pad[8]; V_3E6CE8 *vt; u8 p2[0x4A-0xC]; s16 h4A; };
extern s32 gui_sprite_type_id_003EC608;
extern void image_widget_set_image();
extern s32 gui_sprite_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_sprite_type_id_g;
extern s32 gui_element_test_flags();
extern s32 gui_sprite_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
extern s32 gui_sprite_type_id_g;
extern void gui_element_get_alignment_front();
extern s32 gui_sprite_type_id[];
typedef struct { u8 b[16]; } V16_003E6F50;
extern s32 gui_sprite_type_id_003EC870;
extern V16_003E6F50 gui_root_rect_003EC870;
extern void image_widget_set_colors(void *, s32, s32, s32, s32);
extern s32 gui_sprite_type_id_003EC948;
extern u8 gui_handlers_removed_corner_colors;
extern void *gui_handlers_find_corner_colors(HT_8 *, u32);
extern s32 gui_sprite_type_id[];
extern u8 gui_handlers_removed_f32;
extern void *gui_handlers_find_f32(HT_8 *, u32);
extern s32 gui_outline_type_id[];
extern s32 gui_outline_type_id_g;
extern void gui_element_get_position_front();
extern s32 gui_outline_type_id[];
extern s32 gui_outline_type_id_g;
extern s32 gui_outline_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_outline_type_id_g;
extern s32 gui_element_test_flags();
extern s32 gui_outline_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
extern s32 gui_outline_type_id_g;
extern void gui_element_get_alignment_front();
extern s32 gui_outline_type_id[];
typedef struct { u8 b[16]; } V16_003E7638;
extern s32 gui_outline_type_id_003ECF58;
extern V16_003E7638 gui_root_rect_003ECF58;
extern s32 gui_outline_type_id[];
extern s32 gui_model_type_id[];
extern s32 gui_model_type_id_g;
extern void gui_element_get_position_front();
extern s32 gui_model_type_id[];
extern s32 gui_model_type_id_g;
typedef struct { s32 pad[4]; s32 (*fn)(void *, s32); } V_3E7900;
typedef struct { s32 a, b; V_3E7900 *vt; u8 pad[0x34]; s32 c; s32 d; } S_3E7900;
extern s32 gui_model_type_id_003ED220;
extern u8 gui_handlers_removed_model;
extern void *gui_handlers_find_model(HT_8 *, u32);
extern s32 gui_model_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_model_type_id_g;
extern s32 gui_element_test_flags();
extern s32 gui_model_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
extern s32 gui_model_type_id_g;
extern void gui_element_get_alignment_front();
extern s32 gui_model_type_id[];
extern s32 gui_model_type_id[];
typedef struct { u8 b[16]; } V16_003E7C90;
extern s32 gui_model_type_id_003ED5B0;
extern V16_003E7C90 gui_root_rect_003ED5B0;
extern void container_widget_set_child_area(u8 *, f32, f32, f32, f32);
extern s32 gui_container_type_id[];
extern u8 gui_handlers_removed_f32x4;
extern void *gui_handlers_find_child_area(HT_8 *, u32);
typedef struct S_3E7EC8 S_3E7EC8;
typedef struct { u8 pad[0x10]; s32 (*f10)(S_3E7EC8 *, s32); } V_3E7EC8;
struct S_3E7EC8 { u8 pad[8]; V_3E7EC8 *vt; };
extern s32 gui_container_type_id_003ED7E8;
extern s32 gui_container_add_element_by_id_front(S_3E7EC8 *a, s32 b);
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } V_3E7F20;
typedef struct { s32 a, b; V_3E7F20 *vt; } S_3E7F20;
extern void *gui_container_type_id_003ED840[];
extern void gui_container_release_children();
extern u8 gui_handlers_removed_no_args;
extern void *gui_handlers_find_no_args(HT_8 *, u32);
extern s32 gui_container_type_id_g;
extern void gui_element_set_flags_front(void *, s32, s32);
extern s32 gui_container_type_id_g;
extern s32 gui_element_test_flags();
extern s32 gui_container_type_id_g;
extern void gui_element_set_alignment_front(void *, s32, s32);
extern s32 gui_container_type_id_g;
extern void gui_element_get_alignment_front();
extern s32 gui_container_type_id[];
extern s32 gui_container_type_id[];
extern void gui_element_set_position_front(void *, f32, f32);
extern s32 gui_container_type_id_g;
extern void gui_element_get_position_front();
extern s32 gui_container_type_id[];
extern void gui_element_set_size_front(void *, f32, f32);
typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } O_3E8420;
extern u8 gui_element_vtable[];
extern void **gui_object_construct();
extern void gui_element_set_flags_front(void *, s32, s32);
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_set_position_front(void *, f32, f32);
extern void gui_element_set_size_front(void *, f32, f32);
typedef struct GuiElementVtable { u8 pad[0x14]; s32 (*fn)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; } GuiElement;
extern s32 gui_element_test_flags();
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } V_3E86C8;
typedef struct { u8 pad[8]; V_3E86C8 *vt; } S_3E86C8;
extern s32 gui_element_test_flags();
extern void gui_draw_section_begin_front(void);
extern void gui_draw_section_end(void);
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern void packet_set_scissor(s32, s32, s32, s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E8838;
typedef struct { s32 *e[16]; s32 pad[2]; s32 n; } O_003E8838;
typedef struct { u8 p0[0x2C]; O_003E8838 *x2C; } T_003E8838;
extern S_003E8838 gui_manager_003EE158[];
extern s32 *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern s32 gui_object_release();
extern void gui_object_add_ref();
extern s32 gui_object_release();
typedef struct { s32 a[0x12]; s32 x48; } S_E8;
typedef struct { u8 p[0x2C]; S_E8 *x2C; } T_E8;
typedef struct { s32 *arr[16]; s32 x40, x44, x48, x4C, x50, x54; f32 x58, x5C; } O_3E89F0;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; O_3E89F0 *x2C; } T_3E89F0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3E89F0;
extern u8 gui_container_vtable[8];
void **gui_manager_pool(s32 *, s32);
typedef struct { s32 *arr[16]; s32 x40; s32 x44; } O_3E8AD0;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; O_3E8AD0 *x2C; } T_3E8AD0;
typedef struct { u8 p0[4]; s32 f4; } S_3E8AD0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); s32 (*fC)(); } VT_3E8AD0;
extern u8 gui_container_vtable[8];
extern u8 gui_object_vtable_003EE3F0[8];
extern S_3E8AD0 gui_manager_003EE3F0[];
extern s32 *gui_manager_init();
extern s32 **gui_manager_pool_003EE3F0();
extern s32 gui_object_release();
extern void gui_container_release_children();
typedef struct { u8 b[16]; } B16_3E8C40;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E8C40;
extern s32 func_0011A264(void *, s32, s32);
typedef struct O_3E8EC8 O_3E8EC8F;
typedef struct { u8 p0[0x20]; void (*f20)(O_3E8EC8F *, s32, f32 *, s32); } V_3E8EC8;
typedef struct { s32 *tbl[1]; } L_3E8EC8;
typedef struct { u8 p0[0x48]; s32 f48; } L2_3E8EC8;
typedef struct O_3E8EC8 { u8 p0[8]; V_3E8EC8 *f8; u8 pC[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *f2C; } O_3E8EC8;
extern void gui_element_apply_rect_stub();
extern s32 container_widget_test_flag();
extern void gui_set_scissor_front(f32, f32, f32, f32);
extern void gui_element_draw_if_visible();
typedef struct { u8 b[16]; } B16_3E8FB0;
typedef struct { u8 p0[8]; s32 (**vt)(); } C_3E8FB0;
typedef struct { s32 *e[1]; u8 p0[0x40]; C_3E8FB0 *f44; s32 n; s32 p1; f32 f50, f54, f58, f5C; } S_3E8FB0;
typedef struct { u8 p0[0x2C]; S_3E8FB0 *f2C; } O_3E8FB0;
extern s32 gui_element_update_if_visible();
typedef struct { u8 b[16]; } B16_3E90C8;
typedef struct { s32 *e[1]; u8 p0[0x44]; s32 n; s32 p1; f32 f50, f54, f58, f5C; } S_3E90C8;
typedef struct { u8 p0[0x2C]; S_3E90C8 *f2C; } O_3E90C8;
extern void gui_element_center_on_if_visible();
extern void gui_element_init(void);
extern unsigned char gui_frame_vtable[];
extern s32 gui_outline_type_id_g;
extern s32 gui_element_is_kind_front(s32, s32);
extern s32 gui_outline_type_id_g;
typedef struct { u8 b[16]; } B16_3E98B8;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3E98B8;
extern s32 func_0011A264(void *, s32, s32);
extern char gui_object_vtable[];
extern s32 operator_delete();
extern void image_widget_set_image();
extern void image_widget_set_colors(void *, s32, s32, s32, s32);
extern void gui_element_init(void);
extern u8 gui_sprite_vtable[];
typedef struct S_003E9C50_obj S_003E9C50_obj;
typedef struct {
    u8 pad0[8];
    void (*f8)(S_003E9C50_obj *, s32);
    void (*fC)(S_003E9C50_obj *);
} S_003E9C50_vt;
struct S_003E9C50_obj { s32 f0; S_003E9C50_vt *vt; };
typedef struct {
    u8 pad0[0xC]; s32 fC; u8 pad10[0x38]; u16 f48; u8 pad4A[4]; s8 f4E; u8 pad4F; S_003E9C50_obj *f50;
} S_003E9C50;
extern s32 gui_sprite_type_id_g;
extern s32 gui_element_is_kind_front(s32, s32);
extern s32 gui_sprite_type_id_g;
typedef struct { s32 f0; s32 *vt4; } OB_3EA078;
typedef struct { u8 p0[8]; s32 f8; s32 fC; } PP_3EA078;
typedef struct { u8 pad0[0x20]; f32 f20, f24; s32 f28; f32 f2C; u8 pad1[0x8]; s32 f38; u8 pad2[0x14]; OB_3EA078 *f50; } O_3EA078;
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern s32 gui_element_test_flags();
extern unsigned long texture_queue_upload(s32);
extern void fx_screen_rect_textured_rotated(s32, s32, s32, s32, s32, s32, s32, s32, f32, unsigned long, unsigned long);
typedef struct { u8 b[16]; } B16_3EA648;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3EA648;
extern s32 func_0011A264(void *, s32, s32);
extern char gui_object_vtable[];
extern s32 operator_delete();
extern void gui_element_init(void);
extern u8 gui_text_vtable[];
extern char gui_object_vtable[];
extern s32 operator_delete();
typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s16 f18, f1A;
    s32 f1C;
    u8 f20;
    s16 f22;
    f32 f24, f28;
    s32 f2C, f30;
    u32 f34, f38;
    s32 f3C, f40, f44;
    u8 p48[2];
    u8 f4A;
    u8 p4B[0x56 - 0x4B];
    s16 f56;
    u8 p58;
    u8 f59, f5A;
} O_3EB180;
typedef struct { u8 p0[8]; void *f8; u8 pC[0x2C - 0xC]; O_3EB180 *f2C; u8 f30; s32 f34; } T_3EB180;
typedef struct { s32 f0; s32 f4; } S_3EB180;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3EB180;
extern u8 gui_text_box_vtable;
extern S_3EB180 gui_manager_003F0AC0[];
extern s32 *gui_manager_init();
extern void *gui_element_init_003F0AC0();
extern void **gui_manager_pool();
extern void text_box_widget_set_color(void *, s32);
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
extern s32 text_box_widget_set_alignment(u8 *arg0, s32, s32);
extern void text_box_widget_set_line_spacing(void *, f32);
extern void text_box_widget_set_font(void *, s32);
extern void text_box_widget_set_flag(u8 *p, s32 m, s32 on);
s32 *gui_manager_init(s32 *);
void **gui_manager_pool(s32 *, s32);
void operator_delete_003F0C98(void *);
extern u8 gui_object_vtable_003F0C98;
extern u8 gui_text_box_vtable;
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003EB358;
extern S_001DA9B8_003EB358 gui_manager[];
typedef struct { u8 pad[0x10]; s32 w10; u8 p2[0x48-0x14]; u16 h48; } Q_3EB440;
typedef struct { u8 pad[0x2C]; Q_3EB440 *q; u8 b30; u8 p3[3]; s32 w34; } S_3EB440;
extern void text_box_widget_reset_scroll();
void text_box_widget_set_flag_003F0FA0(void *, s32, s32);
extern void gui_element_set_position_front(void *, f32, f32);
typedef struct {
    u8 p00[0x10];
    s32 f10;
    s32 f14;
    s16 h18;
    s16 h1A;
    u8 p1C[0xC];
    f32 f28;
    f32 f2C;
    f32 f30;
    u32 f34;
    u32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    u16 h48;
    u16 p4A;
    u16 h4C;
    u16 p4E;
    f32 f50;
    u16 h54;
    u16 h56;
    u8 b58;
    u8 b59;
    u8 b5A;
} GuiTextBoxBlock;
typedef struct {
    u8 p00[0x20];
    void (*f20)(void *, s32, f32 *, s32);
} VT_3EB728;
typedef struct {
    u8 p00[8];
    VT_3EB728 *vt;
    u8 p0C[0x14];
    f32 f20;
    f32 f24;
    u32 f28;
    GuiTextBoxBlock *p;
    u8 b30;
    u8 p31[3];
    f32 f34;
} GuiTextBoxElement;
typedef struct {
    s16 y0, y1, x0, x1, tx, ty, w, h, f30, flags, f34, f36, f38, f3A;
} TextPrintArea;
extern f32 gui_draw_offset_x;
extern f32 gui_draw_offset_y;
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern s32 font_current_glyphs;
extern s32 default_text_font[];
extern void font_select(s32);
extern void gui_element_apply_rect_stub(void *, f32 *);
extern void text_box_widget_get_alignment(void *, s32 *, s32 *);
extern s32 gui_element_test_flags(void *, s32);
extern void text_box_draw_list_forward();
extern void text_box_draw_scaled();
extern void font_color_codes_off(void);
extern void font_color_codes_on(void);
extern void gui_set_gs_test(void);
extern long fx_tex0(s32);
typedef struct { u8 b[16]; } B16_3EC3D0;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } O_3EC3D0;
extern s32 func_0011A264(void *, s32, s32);

/* localdecomp:start func_003F1FB0 */
/* Calls the function stored at +8 of the element's text block, if there is one, with arg.
   Returns 0. */
s32 text_box_widget_update(void *element, s32 arg) {
    void (*callback_fn)(s32) = *(void (**)(s32))(*(u8 **)((u8 *)element + 0x2C) + 0x8);
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003F1FB0 */

/* localdecomp:start func_003F1FE0 */
/* Class test for the text box: returns 1 for class 3 and otherwise asks the base class
   (`gui_element_is_kind_front`). */
s32 text_box_widget_is_a(s32 element, s32 class_id) {
    if (class_id != 3) {
        return gui_element_is_kind_front(element, class_id);
    }
    return 1;
}
/* localdecomp:end func_003F1FE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F2010);

/* localdecomp:start func_003F2060 */
extern void gui_element_set_flags_front(void *, s32, s32);
extern void gui_element_init(void);
extern u8 gui_model_vtable[];
/* Constructs a 2D model element: centered at (0.5, 0.5) with scale 1, the default color, no
   model yet and flag 0x100 set. Returns it. */
void *model_widget_construct(void *element)
{
  gui_element_init();
  *((s32 *) (((u8 *) element) + 0x2C)) = 0;
  *((s32 *) (((u8 *) element) + 0x30)) = 0;
  *((s32 *) (((u8 *) element) + 0x44)) = 0;
  *((s32 *) (((u8 *) element) + 0x40)) = 0;
  *((s32 *) (((u8 *) element) + 0x34)) = 0;
  *((s32 **) (((u8 *) element) + 8)) = gui_model_vtable;
  *((f32 *) (((u8 *) element) + 0x14)) = (*((f32 *) (((u8 *) element) + 0x10)) = 0.5f);
  *((s32 *) (((u8 *) element) + 0x38)) = 0x60F00000;
  *((f32 *) (((u8 *) element) + 0x18)) = 1.0f;
  *((f32 *) (((u8 *) element) + 0x1C)) = 1.0f;
  gui_element_set_flags_front(element, 0x100, 1);
  return element;
}
/* localdecomp:end func_003F2060 */

/* localdecomp:start func_003F20E0 */
extern s32 gui_model_type_id_g;
extern s32 gui_element_is_kind_front(s32, s32);
/* Class test for the model element: returns 1 for its own class number and otherwise asks the
   base class (`gui_element_is_kind_front`). */
s32 model_widget_is_a(s32 element, s32 class_id) {
    if (class_id != gui_model_type_id_g) return gui_element_is_kind_front(element, class_id);
    return 1;
}
/* localdecomp:end func_003F20E0 */

/* localdecomp:start func_003F2110 */
extern s32 gui_model_type_id_g;
/* Returns the model element's class number. */
s32 model_widget_get_type(void) {
    return gui_model_type_id_g;
}
/* localdecomp:end func_003F2110 */
