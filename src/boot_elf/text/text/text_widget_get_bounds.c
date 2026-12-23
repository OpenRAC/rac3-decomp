#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/text/text_widget_get_bounds.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 text_box_widget_set_alignment(u8 *arg0, s32, s32);
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
extern void *text_box_widget_construct();
extern void text_box_widget_set_color(void *, s32);
extern void text_box_widget_set_scroll_offset(u8 *, s32, f32, f32);
extern void text_box_widget_set_line_spacing(void *, f32);
extern void text_box_widget_set_font(void *, s32);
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
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
extern s32 gui_text_box_type_id_003EBA28;
extern u8 gui_handlers_removed_s32_s16_s16_s32;
extern void *gui_handlers_find_s32_s16_s16_s32(HT_8 *, u32);
extern s32 gui_text_box_type_id[];
extern void gui_element_set_size_front(void *, f32, f32);
extern s32 gui_text_box_type_id_g;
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
typedef struct {
    u8 pad0[4];
    s32 count;
    struct { u32 key; void *value; } entries[3];
} Table_003E6680;
extern u8 gui_handlers_removed_small_f32x2;
extern void *gui_small_handlers_find_f32x2(void *, u32);
extern s32 gui_text_box_type_id[];
extern s32 gui_handlers_removed_small_f32;
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
extern s32 gui_small_handlers_find_f32();
extern s32 gui_text_box_type_id[];
extern s32 gui_text_box_type_id[];
extern s32 gui_text_box_type_id_g;
extern u8 gui_handlers_removed_get_value;
extern void *gui_handlers_find_get_value(HT_8 *, u32);
extern s32 gui_text_box_type_id_g;
extern s32 gui_text_box_type_id_g;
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

typedef struct {
    void *vt0; void *vt4; s32 (**vt)(); u8 pad0[0x4]; f32 f10, f14, f18, f1C, f20, f24; u32 f28; u8 pad2[0xC]; s32 f38; s32 f3C; u32 f40; u32 f44; u8 pad3[0x4]; u32 f4C; u32 f50; u8 pad4[0x8]; f32 f5C; f32 f60;
} O_3EAAD0;
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern f32 gui_font_center_offset;
extern s32 gui_element_test_flags();
extern void gui_element_apply_rect_stub();
extern void font_draw_string(unsigned long, s32, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
/* localdecomp:start func_003F05C8 */
typedef struct {
    u8 pad[0x10];
    f32 x, y, w, h, shadow_x, shadow_y;
    u8 pad28[0x3C - 0x28];
    s32 string;
    u8 pad40[8];
    f32 max_width, min_scale;
    u8 pad50[8];
    s32 alignment;
    f32 scale_x, scale_y;
} GuiTextElement;
typedef struct { f32 x0, y0, x1, y1; } GuiRect;
extern f32 gui_screen_width;
extern f32 gui_font_line_height;
extern void font_select(s32);
extern s32 text_width_forward(s32, s32, f32);
extern s32 text_widget_test_flag(void *, s32);
extern f32 font_fit_scale(s32, s32, s32, f32);
extern void gui_screen_get_scale_front(f32 *, f32 *);
/* Computes a text element's screen rectangle, as fractions of the screen, inside its parent
   rectangle. The string is measured (and shrunk to a maximum width if the element asks for it);
   with apply_align set, the element's alignment bits choose which side of its position the text
   hangs from. Flag 0x40 widens the rectangle to cover the drop shadow. */
void text_widget_get_bounds(GuiTextElement *text, GuiRect *parent, GuiRect *bounds, s32 apply_align)
{
    GuiRect shadow_rect;
    s32 h_align, v_align;
    f32 global_scale_x, global_scale_y;
    f32 y_divisor, y_anchor, x_anchor, text_width, x_divisor;

    switch (text->alignment) {
    case 1:
        font_select(1);
        break;
    case 2:
        font_select(0);
        break;
    case 0:
    default:
        font_select(0);
        break;
    }
    if (text->string)
        text_width = (f32)text_width_forward(text->string, -1, 1.0f) / gui_screen_width;
    else
        text_width = 0.0f;
    y_divisor = 2.0f;
    y_anchor = 0.0f;
    x_divisor = 2.0f;
    x_anchor = 0.0f;
    if (apply_align) {
        h_align = 0;
        v_align = 0;
        gui_element_get_alignment_front(text, &h_align, &v_align);
        if (h_align != 3) {
            if (h_align == 1) {
                x_anchor = 1.0f;
            } else {
                x_divisor = -2.0f;
                x_anchor = 1.0f;
            }
        }
        if (v_align != 3) {
            if (v_align == 2) {
                y_divisor = -2.0f;
                y_anchor = 1.0f;
            } else {
                y_divisor = 2.0f;
                y_anchor = 1.0f;
            }
        }
    }
    text->scale_x = text->w;
    text->scale_y = text->h;
    if (text_widget_test_flag(text, 1)) {
        f32 shrink;
        if (text->string)
            shrink = font_fit_scale(text->string, -1, (s32)(text->max_width * gui_screen_width), text->min_scale);
        else
            shrink = 0.0f;
        text->scale_x *= shrink;
        text->scale_y *= shrink;
    }
    if (gui_element_test_flags(text, 0x2000)) {
        global_scale_x = 0.0f;
        global_scale_y = 0.0f;
        gui_screen_get_scale_front(&global_scale_x, &global_scale_y);
        text->scale_x *= global_scale_x;
        text->scale_y *= global_scale_y;
    }
    {
        f32 half_width = text->scale_x * text_width / x_divisor;
        f32 half_height = text->scale_y * gui_font_line_height / y_divisor;
        f32 offset_x = half_width * x_anchor, offset_y = half_height * y_anchor;
        bounds->x0 = text->x - half_width + offset_x;
        bounds->y0 = text->y - half_height + offset_y;
        bounds->x1 = text->x + half_width + offset_x;
        bounds->y1 = text->y + half_height + offset_y;
    }
    if (parent->x0 != 0.0f || parent->x1 != 1.0f || parent->y0 != 0.0f || parent->y1 != 1.0f) {
        f32 x0 = bounds->x0, y0 = bounds->y0, x1 = bounds->x1, y1 = bounds->y1;
        f32 nx = (parent->x1 - parent->x0) * x0 + parent->x0;
        f32 ny;
        bounds->x0 = nx;
        ny = (parent->y1 - parent->y0) * y0 + parent->y0;
        bounds->x1 = x1 + (nx - x0);
        bounds->y0 = ny;
        bounds->y1 = y1 + (ny - y0);
        if (gui_element_test_flags(text, 0x40)) {
            f32 shadow_x = text->shadow_x, shadow_y = text->shadow_y;
            func_0011A264(&shadow_rect, 0, 16);
            shadow_rect = *bounds;
            shadow_rect.x0 += shadow_x;
            shadow_rect.x1 += shadow_x;
            shadow_rect.y0 += shadow_y;
            shadow_rect.y1 += shadow_y;
            bounds->x0 = (shadow_rect.x0 < bounds->x0) ? shadow_rect.x0 : bounds->x0;
            bounds->x1 = (bounds->x1 < shadow_rect.x1) ? shadow_rect.x1 : bounds->x1;
            bounds->y1 = (bounds->y1 < shadow_rect.y1) ? shadow_rect.y1 : bounds->y1;
            bounds->y0 = (shadow_rect.y0 < bounds->y0) ? shadow_rect.y0 : bounds->y0;
        }
    }
}
/* localdecomp:end func_003F05C8 */

/* localdecomp:start func_003F0A10 */
/* Calls the function stored at +0x34 of the element, if there is one, with arg. Returns 0. */
s32 text_widget_update(void *element, s32 arg) {
    void (*callback_fn)(s32) = *(void (**)(s32))((u8 *)element + 0x34);
    if (callback_fn != 0) {
        callback_fn(arg);
    }
    return 0;
}
/* localdecomp:end func_003F0A10 */

/* localdecomp:start func_003F0A40 */
/* Class test for the text element: returns 1 for class 2 and otherwise asks the base class
   (`gui_element_is_kind_front`). */
s32 text_widget_is_a(s32 element, s32 class_id) {
    if (class_id != 2) {
        return gui_element_is_kind_front(element, class_id);
    }
    return 1;
}
/* localdecomp:end func_003F0A40 */

/* localdecomp:start func_003F0A70 */
extern char gui_object_vtable[];
extern s32 operator_delete();
/* Destructor of the text element: restores the base element's virtual table and frees the object
   when bit 0 of flags is set. */
void gui_text_destroy_front(u8 *element, s32 flags) { *(u8 **)(element + 8) = gui_object_vtable; if (flags & 1) operator_delete(element); }
/* localdecomp:end func_003F0A70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003F0AA0);

/* localdecomp:start func_003F0AB8 */
/* Returns 3, the class number that the text box's class test (`text_box_widget_is_a`) accepts. */
s32 text_box_widget_get_type(void) {
    return 3;
}
/* localdecomp:end func_003F0AB8 */

typedef struct {
    s32 f0, f4, f8, fC, f10, f14;
    s16 f18, f1A;
    s32 f1C;
    u8 f20;
    s16 f22;
    f32 f24, scale;
    s32 f2C, f30;
    u32 color, cursor_color;
    s32 f3C, f40, f44;
    u8 p48[2];
    u8 f4A;
    u8 p4B[0x56 - 0x4B];
    s16 scroll_timer;
    u8 p58;
    u8 scroll_state, scrolled_once;
} O_3EB180;
typedef struct { u8 p0[8]; void *f8; u8 pC[0x2C - 0xC]; O_3EB180 *box; u8 height_valid; s32 text_height; } T_3EB180;
typedef struct { s32 f0; s32 f4; } S_3EB180;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } VT_3EB180;
extern u8 gui_text_box_vtable;
extern S_3EB180 gui_manager_003F0AC0[];
extern s32 *gui_manager_init();
extern void *gui_element_init_003F0AC0();
extern void **gui_manager_pool();
/* localdecomp:start func_003F0AC0 */
extern u8 gui_text_box_vtable_003F0AC0[];
extern void text_box_widget_set_scroll_speed(u8 *, f32);
extern void text_box_widget_set_start_delay(void *, s32);
extern void text_box_widget_set_end_delay(void *, s32);
extern void text_box_widget_set_flag(u8 *, s32, s32);
/* Constructs a text box element: allocates its 0x5C-byte text block and sets the defaults (grey
   color, scale 1, line height 0.03846 of the screen, scroll speed, alignment and flags). The
   block stays 0 if the allocator is missing. */
void *text_box_widget_construct(T_3EB180 *element) {
    extern void *__nw(s32, void *) __asm__("func_003F2740");
    void **allocator;
    O_3EB180 *box;
    S_3EB180 *manager;
    s32 word;
    gui_element_init_003F0AC0(element);
    {
        S_3EB180 *global_manager;
        element->box = 0;
        element->f8 = gui_text_box_vtable_003F0AC0;
        global_manager = gui_manager_003F0AC0;
        word = global_manager->f4;
        manager = global_manager;
        if (word == 0) manager = (S_3EB180 *)gui_manager_init((s32 *)manager);
    }
    allocator = gui_manager_pool((s32 *)manager, 1);
    element->height_valid = 0;
    element->text_height = 0;
    if (allocator != 0) {
        word = (s32)*allocator;
        box = (O_3EB180 *)__nw(0x5C, (void *)((VT_3EB180 *)word)->f8(allocator, 0x5C));
        box->color = 0x80808080;
        box->f0 = 0;
        box->f4 = 0;
        box->f3C = 0;
        box->f40 = 0;
        box->f44 = 0;
        element->box = box;
        box->f24 = 1.0f;
        box->fC = 0;
        box->f10 = 0;
        box->f14 = 0;
        box->f18 = 0;
        box->f1C = 0;
        box->f20 = 0;
        box->f22 = 0;
        box->f2C = 0;
        box->f30 = 0;
        box->f8 = 0;
        box->cursor_color = 0x80808080;
        box->f1A = -1;
        box->f4A = 0x10;
        box->scale = 1.0f;
        text_box_widget_set_color(element, 0x80808080);
        text_box_widget_set_scroll_offset((u8 *)element, 1, 0.0f, 0.0f);
        text_box_widget_set_alignment((u8 *)element, 0, 0);
        text_box_widget_set_line_spacing(element, 0.03846f);
        text_box_widget_set_font(element, 2);
        text_box_widget_set_scroll_speed((u8 *)element, 0.0005f);
        text_box_widget_set_start_delay(element, 0);
        text_box_widget_set_end_delay((u8 *)element, 0);
        element->box->scroll_timer = 0;
        element->box->scroll_state = 0;
        text_box_widget_set_flag((u8 *)element, 4, 0);
        text_box_widget_set_flag((u8 *)element, 8, 0);
        text_box_widget_set_flag((u8 *)element, 0x10, 0);
        text_box_widget_set_flag((u8 *)element, 0x40, 1);
        element->box->scrolled_once = 0;
    }
    return element;
}
/* localdecomp:end func_003F0AC0 */
