#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "structs/ui_types.h"

typedef struct Obj_4917A0 Obj_4917A0;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj_4917A0 *);
} Vt_4917A0;
struct Obj_4917A0 {
    s32 pad;
    Vt_4917A0 *vt;
};

/* declared by functions of L01_00494F98.c, which this file was cut from */
extern void gui_slot_release(s32);
extern void detail_screen_gui_release(void);
extern void detail_screen_list_create(s32 a, s32 b);
extern void gui_container_add(s32, s32);
extern void gui_layout_child(void *, s32, s32, s32, s32, s32, f32, f32);
KOREA_ONLY(__asm__(".extern D_L01_001D91A8, 4");)
extern f32 detail_screen_outline_thickness_x;
KOREA_ONLY(__asm__(".extern D_L01_001D91AC, 4");)
extern f32 detail_screen_outline_thickness_y;
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);

/* localdecomp:start func_L01_00497680 */
#ifdef VERSION_KR
__asm__(".extern D_L01_001D91B0, 4");
__asm__(".extern D_L01_001D91B4, 4");
__asm__(".extern D_L01_001D9220, 4");
__asm__(".extern D_L01_001D9224, 4");
__asm__(".extern D_L01_001D9228, 4");
__asm__(".extern D_L01_001D922C, 4");
#endif
extern f32 detail_screen_inset_x;
extern s32 detail_screen_footer_label_offset_x;
extern f32 detail_screen_footer_icon_shrink;
extern f32 detail_screen_footer_value_offset_x;
extern f32 detail_screen_footer_value_fit_width;
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_text_set_shrink_to_fit(s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern void gui_element_set_flags_level(s32, s32, s32);
extern s32 text_get(s32);
extern void gui_container_add_four(s32, s32, s32, s32, s32);

/* Creates a footer row: an outline with an icon at its right end, an empty right-aligned text
   before the icon and the string 0xCA7 left-aligned at the other end. */
void detail_screen_footer_create(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;
    f32 pos_x;

    gui_outline_create(0x47001D, 0x332299DE, area[0], area[1], area[2], area[3], detail_screen_outline_thickness_x * 0.001953125f, detail_screen_outline_thickness_y / 416.0f);
    pos_x = area[0];
    pos_x += (area[2] - area[3]) * 0.5f;
    gui_sprite_create(0x470020, 0x8066CCFF, 0xED26, pos_x, area[1], area[3] - detail_screen_footer_icon_shrink, area[3] - detail_screen_footer_icon_shrink);
    gui_element_set_flags(0x470020, 0x40, 1);
    pos_x -= area[3] * 0.5f;
    pos_x -= detail_screen_inset_x * 0.001953125f;
    gui_text_create(0x47001E, 0, 0x8066CCFF, pos_x + detail_screen_footer_value_offset_x, area[1], 1.0f, 1.0f);
    gui_text_set_shrink_to_fit(0x47001E, 1);
    gui_text_set_fit(0x47001E, detail_screen_footer_value_fit_width, 0.0f);
    gui_element_set_flags(0x47001E, 0x40, 1);
    gui_element_set_flags_level(0x47001E, 2, 3);
    gui_text_create(0x47001F, text_get(0xCA7), 0x8066CCFF, area[0] - area[2] * 0.5f + (f32)detail_screen_footer_label_offset_x * 0.001953125f, area[1], 1.0f, 1.0f);
    gui_element_set_flags(0x47001F, 0x40, 1);
    gui_element_set_flags_level(0x47001F, 1, 3);
    gui_container_add_four(parent_id, 0x47001D, 0x470020, 0x47001E, 0x47001F);
}
/* localdecomp:end func_L01_00497680 */

/* localdecomp:start func_L01_004978A8 */
#ifdef VERSION_KR
__asm__(".extern D_L01_001D91B0, 4");
__asm__(".extern D_L01_001D91B4, 4");
__asm__(".extern D_L01_001D9230, 4");
__asm__(".extern D_L01_001D9234, 4");
__asm__(".extern D_L01_001D9238, 4");
__asm__(".extern D_L01_001D923C, 4");
__asm__(".extern D_L01_001D9240, 4");
__asm__(".extern D_L01_001D9244, 4");
__asm__(".extern D_L01_001D9248, 4");
#endif
extern f32 detail_screen_separator_height;
extern f32 detail_screen_separator_inset_x;
extern f32 detail_screen_divider_x;
extern f32 detail_screen_divider_y;
extern f32 detail_screen_divider_width;
extern f32 detail_screen_divider_height;
extern f32 detail_screen_row_step_reduction;
extern s32 gui_container_add_two(s32, s32, s32);

/* Creates a divider sprite, an outline and five evenly spaced text rows with separator sprites
   between them. */
void detail_screen_list_create(s32 parent_id, s32 rect) {
    f32 *area = (f32 *)rect;
    f32 row_step;
    s32 i;

    gui_sprite_create(0x470023, 0x332299DE, 0, detail_screen_divider_x, detail_screen_divider_y, detail_screen_divider_width, detail_screen_divider_height);
    gui_container_add(parent_id, 0x470023);
    gui_outline_create(0x470022, 0x332299DE, area[0], area[1], area[2], area[3], detail_screen_outline_thickness_x * 0.001953125f, detail_screen_outline_thickness_y / 416.0f);
    gui_container_add(parent_id, 0x470022);
    row_step = area[3] / 5.0f - detail_screen_row_step_reduction;
    for (i = 0; i < 5; i++) {
        gui_text_create(i + 0x470024, 0, 0x8066CCFF, area[0], area[1] + row_step * ((f32)i - 2.0f), 1.0f, 1.0f);
        gui_element_set_flags(i + 0x470024, 0x40, 1);
#ifdef VERSION_ASIA
        gui_text_set_flag_by_id(i + 0x470024, 2, 0);
#endif
        if (i > 0) {
            gui_sprite_create(i + 0x47002A, 0x202299DE, 0, area[0], area[1] + row_step * ((f32)i - 2.5f), area[2] - detail_screen_separator_inset_x * 0.001953125f, detail_screen_separator_height);
            gui_container_add_two(parent_id, i + 0x470024, i + 0x47002A);
        } else {
            gui_container_add(parent_id, i + 0x470024);
        }
    }
}
/* localdecomp:end func_L01_004978A8 */

/* localdecomp:start func_L01_00497AC8 */
extern f32 detail_screen_inset_y;
extern f32 gui_layout_child_size(s32 a0, f32 a, f32 b);
extern f32 gui_layout_child_center(s32 a0, f32 a, f32 b, f32 c);

/* Fills out (center x, center y, width, height) with the child placed inside parent by the two
   anchors and size fractions. */
static __inline__ void place_00497AC8(f32 *out, f32 *parent, u8 x_anchor, u8 y_anchor, f32 width_scale, f32 height_scale) {
    out[2] = gui_layout_child_size(x_anchor, parent[2], width_scale);
    out[3] = gui_layout_child_size(y_anchor, parent[3], height_scale);
    out[0] = gui_layout_child_center(x_anchor, parent[0], parent[2], out[2]);
    out[1] = gui_layout_child_center(y_anchor, parent[1], parent[3], out[3]);
}

/* Computes a child rectangle inside rect from per-axis anchors (0 start, 1 center, 2 end) and
   size fractions, optionally inset by a margin, and passes it with the parent id to build. */
void gui_layout_child(void *build, s32 parent_id, s32 rect, s32 anchor_x, s32 anchor_y, s32 inset, f32 width_scale, f32 height_scale) {
    f32 child[4];
    u8 x_anchor = anchor_x;
    u8 y_anchor = anchor_y;
    u8 has_inset = inset;

    place_00497AC8(child, (f32 *)rect, x_anchor, y_anchor, width_scale, height_scale);
    if (has_inset) {
        child[2] -= detail_screen_inset_x * 0.001953125f;
        child[3] -= detail_screen_inset_y / 416.0f;
    }
    ((void (*)(s32, f32 *))build)(parent_id, child);
}
/* localdecomp:end func_L01_00497AC8 */

/* localdecomp:start func_L01_00497BE0 */
extern void gui_slot_release(int);

/* Releases GUI slots 13 and 14. */
void detail_screen_gui_release(void)
{
    gui_slot_release(13);
    gui_slot_release(14);
}
/* localdecomp:end func_L01_00497BE0 */

/* localdecomp:start func_L01_00497C08 */
/* Returns a child's length along one axis: size times fraction, or the remainder size times (1 -
   fraction) when anchored at the end. */
f32 gui_layout_child_size(s32 anchor, f32 size, f32 fraction) {
    if (anchor == 2) {
        return size * (1.0f - fraction);
    }
    return size * fraction;
}
/* localdecomp:end func_L01_00497C08 */

/* localdecomp:start func_L01_00497C38 */
/* Returns a child's center along one axis: flush with the parent's start (anchor 0) or end
   (anchor 2), otherwise the parent's center. Positions are centers. */
f32 gui_layout_child_center(s32 anchor, f32 parent_center, f32 parent_size, f32 child_size) {
    if (anchor == 0) {
        return parent_center - parent_size * 0.5f + child_size * 0.5f;
    }
    if (anchor == 2) {
        return parent_center + parent_size * 0.5f - child_size * 0.5f;
    }
    return parent_center;
}
/* localdecomp:end func_L01_00497C38 */
