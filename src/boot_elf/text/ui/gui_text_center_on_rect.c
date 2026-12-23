#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_text_center_on_rect.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
typedef struct { u8 b[16]; } GuiTextBoundsCopy;
extern s32 gui_text_type_id_func_003E5D08;
extern GuiTextBoundsCopy gui_root_rect_func_003E5D08;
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
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } GuiIsKindVtable;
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
typedef struct { u8 b[16]; } GuiTextBoxBoundsCopy;
extern s32 gui_text_box_type_id_003EBE58;
extern GuiTextBoxBoundsCopy gui_root_rect;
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
typedef struct GuiSpriteVtable { u8 pad[0x10]; s32 (*fn)(void *, s32); } GuiSpriteVtable;
typedef struct { u8 pad[8]; GuiSpriteVtable *vt; } GuiSpriteElement;
extern s32 gui_sprite_type_id_003EC5A0;
extern void image_widget_set_colors();
typedef struct GuiSpriteImageElement GuiSpriteImageElement;
typedef struct { u8 pad[0x10]; s32 (*fn)(GuiSpriteImageElement *, s32); } GuiSpriteImageKindVtable;
struct GuiSpriteImageElement { u8 pad[8]; GuiSpriteImageKindVtable *vt; u8 p2[0x4A-0xC]; s16 h4A; };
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
typedef struct { u8 b[16]; } GuiSpriteBoundsCopy;
extern s32 gui_sprite_type_id_003EC870;
extern GuiSpriteBoundsCopy gui_root_rect_003EC870;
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
typedef struct { u8 b[16]; } GuiFrameBoundsCopy;
extern s32 gui_outline_type_id_003ECF58;
extern GuiFrameBoundsCopy gui_root_rect_003ECF58;
extern s32 gui_outline_type_id[];
extern s32 gui_model_type_id[];
extern s32 gui_model_type_id_g;
extern void gui_element_get_position_front();
extern s32 gui_model_type_id[];
extern s32 gui_model_type_id_g;
typedef struct { s32 pad[4]; s32 (*fn)(void *, s32); } GuiModelKindVtable;
typedef struct { s32 a, b; GuiModelKindVtable *vt; u8 pad[0x34]; s32 c; s32 d; } GuiModelElementView;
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
typedef struct { u8 b[16]; } GuiModelBoundsCopy;
extern s32 gui_model_type_id_003ED5B0;
extern GuiModelBoundsCopy gui_root_rect_003ED5B0;
extern void container_widget_set_child_area(u8 *, f32, f32, f32, f32);
extern s32 gui_container_type_id[];
extern u8 gui_handlers_removed_f32x4;
extern void *gui_handlers_find_child_area(HT_8 *, u32);
typedef struct GuiContainerElement GuiContainerElement;
typedef struct { u8 pad[0x10]; s32 (*f10)(GuiContainerElement *, s32); } GuiContainerVtable;
struct GuiContainerElement { u8 pad[8]; GuiContainerVtable *vt; };
extern s32 gui_container_type_id_003ED7E8;
extern s32 gui_container_add_element_by_id_front(GuiContainerElement *a, s32 b);
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } GuiContainerKindVtable;
typedef struct { s32 a, b; GuiContainerKindVtable *vt; } GuiContainerKindView;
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
typedef struct { u8 p0[8]; void *f8; u8 pC[4]; s32 f10, f14, f18, f1C; f32 f20, f24; s32 f28; } GuiElementData;
extern u8 gui_element_vtable[];
extern void **gui_object_construct();
extern void gui_element_set_flags_front(void *, s32, s32);
extern void gui_element_set_alignment_front(void *, s32, s32);
extern void gui_element_set_position_front(void *, f32, f32);
extern void gui_element_set_size_front(void *, f32, f32);
typedef struct GuiElementVtable { u8 pad[0x14]; s32 (*fn)(void *, s32); } GuiElementVtable;
typedef struct { u8 pad[8]; GuiElementVtable *vt; } GuiElement;
extern s32 gui_element_test_flags();
typedef struct { u8 pad[0x18]; void (*fn)(void *, s32); } GuiElementCenterVtable;
typedef struct { u8 pad[8]; GuiElementCenterVtable *vt; } S_3E86C8;
extern s32 gui_element_test_flags();
extern void gui_draw_section_begin_front(void);
extern void gui_draw_section_end(void);
extern s32 gui_element_test_flags(void *, s32);
extern char gui_object_vtable[];
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern void packet_set_scissor(s32, s32, s32, s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } GuiManagerRef;
typedef struct { s32 *e[16]; s32 pad[2]; s32 n; } GuiContainerChildList;
typedef struct { u8 p0[0x2C]; GuiContainerChildList *x2C; } GuiContainerChildView;
extern GuiManagerRef gui_manager_003EE158[];
extern s32 *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern s32 gui_object_release();
extern void gui_object_add_ref();
extern s32 gui_object_release();
typedef struct { s32 a[0x12]; s32 x48; } S_E8;
typedef struct { u8 p[0x2C]; S_E8 *x2C; } T_E8;
typedef struct { s32 *arr[16]; s32 x40, x44, x48, x4C, x50, x54; f32 x58, x5C; } GuiContainerBlock;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; GuiContainerBlock *x2C; } GuiContainerConstructView;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); } GuiHeapAllocVtable;
extern u8 gui_container_vtable[8];
void **gui_manager_pool(s32 *, s32);
typedef struct { s32 *arr[16]; s32 x40; s32 x44; } GuiContainerTeardownBlock;
typedef struct { u8 p0[8]; void *f8; u8 p1[0x2C - 0xC]; GuiContainerTeardownBlock *x2C; } GuiContainerDestroyView;
typedef struct { u8 p0[4]; s32 f4; } S_3E8AD0;
typedef struct { s32 (*f0)(); s32 (*f4)(); s32 (*f8)(); s32 (*fC)(); } GuiHeapFreeVtable;
extern u8 gui_container_vtable[8];
extern u8 gui_object_vtable_003EE3F0[8];
extern S_3E8AD0 gui_manager_003EE3F0[];
extern s32 *gui_manager_init();
extern s32 **gui_manager_pool_003EE3F0();
extern s32 gui_object_release();
extern void gui_container_release_children();
typedef struct { u8 b[16]; } GuiContainerBoundsCopy;
typedef struct { u8 pad[0x10]; f32 f10, f14, f18, f1C, f20, f24; } WidgetPlacement;
extern s32 func_0011A264(void *, s32, s32);
typedef struct ContainerDrawWidget O_3E8EC8F;
typedef struct { u8 p0[0x20]; void (*f20)(O_3E8EC8F *, s32, f32 *, s32); } WidgetBoundsVtable;
typedef struct { s32 *tbl[1]; } L_3E8EC8;
typedef struct { u8 p0[0x48]; s32 f48; } L2_3E8EC8;
typedef struct ContainerDrawWidget { u8 p0[8]; WidgetBoundsVtable *f8; u8 pC[0x20]; struct { s32 *e[1]; u8 pad[0x44]; s32 n; } *f2C; } ContainerDrawWidget;
extern void gui_element_apply_rect_stub();
extern s32 container_widget_test_flag();
extern void gui_set_scissor_front(f32, f32, f32, f32);
extern void gui_element_draw_if_visible();
typedef struct { u8 b[16]; } GuiContainerInnerRect;
typedef struct { u8 p0[8]; s32 (**vt)(); } ContainerLayout;
typedef struct { s32 *e[1]; u8 p0[0x40]; ContainerLayout *f44; s32 n; s32 p1; f32 f50, f54, f58, f5C; } ContainerData;
typedef struct { u8 p0[0x2C]; ContainerData *f2C; } ContainerWidget;
extern s32 gui_element_update_if_visible();
typedef struct { u8 b[16]; } GuiContainerCenterRect;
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
} ImageSetWidget;
extern s32 gui_sprite_type_id_g;
extern s32 gui_element_is_kind_front(s32, s32);
extern s32 gui_sprite_type_id_g;
typedef struct { s32 f0; s32 *vt4; } ImageLoaderView;
typedef struct { u8 p0[8]; s32 f8; s32 fC; } ImagePicture;
typedef struct { u8 pad0[0x20]; f32 f20, f24; s32 f28; f32 f2C; u8 pad1[0x8]; s32 f38; u8 pad2[0x14]; ImageLoaderView *f50; } ImageLoadedWidget;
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

/* localdecomp:start func_003F03B0 */
/* Moves the element to the center of a rectangle. */
void text_widget_center_on(u8 *element, f32 *rect) {
    *(f32 *)(element + 0x10) = rect[0] + (rect[2] - rect[0]) * 0.5f;
    *(f32 *)(element + 0x14) = rect[1] + (rect[3] - rect[1]) * 0.5f;
}
/* localdecomp:end func_003F03B0 */

/* localdecomp:start func_003F03F0 */
typedef struct GuiTextElement GuiTextElement;
typedef struct GuiTextElementVtable { u8 pad[0x20]; void (*bounds)(GuiTextElement *, s32, f32 *, s32); } GuiTextElementVtable;
struct GuiTextElement { u8 pad0[8]; GuiTextElementVtable *vt; u8 padC[0x14]; f32 shadow_dx, shadow_dy; u32 shadow_color; u8 pad2C[0x10]; s32 string; u8 pad40[0x10]; u32 text_color; u8 pad54[8]; f32 f5C, f60; };
extern f32 gui_font_center_offset;
extern void font_draw_string(f32, f32, f32, f32, unsigned long, s32, s32, s32, s32, unsigned long, f32, f32);

/* Draws a text element's string centered in its rectangle within the parent rectangle, with its
   drop shadow when flag 0x40 is set. Does nothing without a string. */
void gui_text_draw_front(GuiTextElement *element, s32 parent_rect)
{
    f32 bounds[4];
    f32 x, y, shadow_x, zero, shadow_y, scale, adjust;
    s32 has_shadow;
    unsigned long texture, color;
    s32 image;
    f32 z;

    if (element->string) {
        zero = 0.0f;
        shadow_x = zero;
        shadow_y = zero;
        has_shadow = 0;
        element->vt->bounds(element, parent_rect, bounds, 1);
        gui_element_apply_rect_stub(element, bounds);
        x = bounds[0] + (bounds[2] - bounds[0]) * 0.5f;
        y = bounds[1] + (bounds[3] - bounds[1]) * 0.5f;
        if (gui_element_test_flags(element, 0x40)) {
            shadow_x = element->shadow_dx;
            shadow_y = element->shadow_dy;
            has_shadow = 1;
        }
        scale = element->f60;
        adjust = gui_font_center_offset * scale;
        color = element->shadow_color;
        image = element->string;
        z = element->f5C;
        texture = element->text_color;
        if (has_shadow) {
            font_draw_string((f32)(s32)(x * gui_screen_width), (f32)(s32)((y - adjust) * gui_screen_height), z, scale * 1.076923131942749f,
                                   texture, image, -1, 1, has_shadow, color, shadow_x * gui_screen_width, shadow_y * gui_screen_height);
        } else {
            font_draw_string((f32)(s32)(x * gui_screen_width), (f32)(s32)((y - adjust) * gui_screen_height), z, scale * 1.076923131942749f,
                                   texture, image, -1, 1, 0, color, zero, zero);
        }
    }
}
/* localdecomp:end func_003F03F0 */
