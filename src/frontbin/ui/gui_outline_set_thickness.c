#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/gui_outline_set_thickness.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_screen_get(s32, s32 *);
extern s32 gui_screen_close(s32);
extern s32 gui_screen_open(s32 arg0);
extern s32 gui_screen_get(s32 arg0, s32 *arg1);
extern s32 gui_screen_close(s32 a);
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_handlers_register();
extern void gui_context_select();
extern s32 gui_screen_queue_next();
extern s32 gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_sprite_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_container_add_five(s32, s32, s32, s32, s32, s32);
extern s32 gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_set_alignment(s32, s32, s32);
extern s32 gui_text_set_fit(s32, f32, f32);
extern s32 gui_text_set_shrink_to_fit_by_id(s32, s32);
extern s32 gui_container_add_two(s32, s32, s32);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_slot_release_current_page();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
extern s32 gui_element_set_alignment(s32, s32, s32);
extern s32 gui_element_set_visible_by_id(s32, s32);
extern s32 gui_sprite_set_image_loader_by_id(s32, s32);
extern s32 gui_sprite_set_sprite_by_id(s32, s32);
extern s32 gui_sprite_set_fade_frames_by_id(s32, s32, s32);
extern void gui_container_create_by_id();
extern s32 gui_container_set_flags_by_id(s32 arg0, s32 arg1, s32 arg2);
extern s32 gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 gui_text_box_set_scale_by_id(s32, f32);
extern s32 gui_element_set_shadow_offset_by_id(s32, f32, f32);
extern s32 gui_element_set_visible_by_id(s32 arg0, s32 arg1);
extern s32 gui_element_set_text_by_id(s32, s32);
extern s32 gui_element_set_font(s32, s32);
extern s32 gui_element_set_shadow_enabled(s32, s32);
extern s32 gui_container_add_seven(s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_container_add_four(s32, s32, s32, s32, s32);
extern s32 func_003E82D8(s32, s32);
extern s32 func_003E8E10(s32, s32, s32, s32, s32);
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_model_set_frame_by_id(s32, f32);
extern s32 gui_element_set_colour_by_id();
extern s32 gui_element_set_flags_by_id();
extern s32 gui_element_set_text_by_id();
extern s32 gui_sprite_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_heap_alloc_size_get(void);
/* --- end of declarations from other files --- */

extern f32 gui_width_scale;
extern f32 gui_height_scale;
extern s32 gui_offset_x;
extern s32 gui_offset_y;
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern f32 gui_reference_width;
extern f32 gui_reference_height;
extern f32 gui_font_line_height;
extern f32 gui_font_center_offset;
extern void gui_screen_update_scale_front();
extern void font_get_line_metrics_forward(f32 *, f32 *, s32);
/* localdecomp:start func_003E73A0 */
extern s32 gui_pending_alloc_size;
/* Sets the size in bytes of the element about to be allocated. */
void gui_heap_alloc_size_set(s32 size) {
    gui_pending_alloc_size = size;
}
/* localdecomp:end func_003E73A0 */

/* localdecomp:start func_003E73A8 */
extern s32 gui_pending_alloc_size;
/* Returns the size set for the element about to be allocated. */
s32 gui_heap_alloc_size_get(void) {
    return gui_pending_alloc_size;
}
/* localdecomp:end func_003E73A8 */

/* localdecomp:start func_003E73B0 */
/* Empty: does nothing and returns no defined value. */
s32 func_003E73B0(void) {
}
/* localdecomp:end func_003E73B0 */

/* localdecomp:start func_003E73B8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_f32x2_003E73B8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
extern GuiManager gui_manager;
extern u8 gui_position_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets its position in screen fractions. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 gui_element_set_position_by_id(s32 element_id, f32 x, f32 y) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    GuiManager *manager;

    result = 0;
    manager = &gui_manager;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_f32x2_003E73B8)(gui_position_handlers, type_id);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_003E73B8 */

LINKER_REMNANT("asm/remnants", func_003E74A0);

extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_small_handlers_find_f32x2_003E74A8[];
extern s32 D_001D9668;
extern s32 gui_thickness_handlers[2];
/* localdecomp:start func_003E74A8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_small_handlers_find_f32x2_003E74A8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1F40;
extern S_003E1F40 gui_manager_003E74A8;
extern s32 gui_thickness_handlers[2]; __asm__(".extern D_001DA9C8, 32");
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the two bar thicknesses of an outline element. Returns the handler's result, or 0 when
   there is no element or handler. */
s32 gui_outline_set_thickness(s32 element_id, f32 bar_width, f32 bar_height) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E1F40 *manager;

    result = 0;
    manager = &gui_manager_003E74A8;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_small_handlers_find_f32x2_003E74A8)(gui_thickness_handlers, type_id);
        if (handler != 0) {
            result = handler(element, bar_width, bar_height);
        }
    }
    return result;
}
/* localdecomp:end func_003E74A8 */

/* localdecomp:start func_003E7590 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_f32x2_003E7590[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2028;
extern S_003E2028 gui_manager_003E7590;
extern u8 gui_shadow_offset_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the offset of its drop shadow. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 gui_element_set_shadow_offset_by_id(s32 element_id, f32 x_offset, f32 y_offset) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2028 *manager;

    result = 0;
    manager = &gui_manager_003E7590;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_f32x2_003E7590)(gui_shadow_offset_handlers, type_id);
        if (handler != 0) {
            result = handler(element, x_offset, y_offset);
        }
    }
    return result;
}
/* localdecomp:end func_003E7590 */

LINKER_REMNANT("asm/remnants", func_003E7678);

/* localdecomp:start func_003E7680 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2118;
extern S_003E2118 gui_manager_003E7680;
extern u8 gui_text_scale_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   stores a float at +0x28 of a text box's data (probably the text scale). Returns the handler's
   result, or 0 when there is no element or handler. */
s32 gui_text_box_set_scale_by_id(s32 element_id, f32 value)
{
  s32 *ready_manager;
  unsigned char element_missing;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E2118 *manager;
  result = 0;
  manager = &gui_manager_003E7680;
  if (manager->f4 != 0)
  {
    ready_manager = (s32 *) manager;
  }
  else
  {
    ready_manager = (s32 *) gui_manager_init(manager);
  }
  element = (void *) gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
  element_missing = element == 0;
  if (element_missing || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_001D9668) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
    type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element);
 do { } while (0);
    handler = (void *) gui_small_handlers_find_f32(gui_text_scale_handlers, type_id);
    if (handler != 0)
    {
      result = handler(element, value);
    }
  }
  return result;
}
/* localdecomp:end func_003E7680 */

LINKER_REMNANT("asm/remnants", func_003E7758);

/* localdecomp:start func_003E7760 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_f32_003E7760[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E21F8;
extern S_003E21F8 gui_manager_003E7760;
extern u8 gui_model_frame_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the animation frame of a model element. Returns the handler's result, or 0 when there is
   no element or handler. */
s32 gui_model_set_frame_by_id(s32 element_id, f32 frame) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E21F8 *manager;

    result = 0;
    manager = &gui_manager_003E7760;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_f32_003E7760)(gui_model_frame_handlers, type_id);
        if (handler != 0) {
            result = handler(element, frame);
        }
    }
    return result;
}
/* localdecomp:end func_003E7760 */

/* localdecomp:start func_003E7838 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_s32x2_003E7838[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E22D0;
extern S_003E22D0 gui_manager_003E7838;
extern u8 gui_set_flags_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets or clears bits of its flags word. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 gui_element_set_flags_by_id(s32 element_id, s32 mask, s32 set) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E22D0 *manager;

    result = 0;
    manager = &gui_manager_003E7838;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_s32x2_003E7838)(gui_set_flags_handlers, type_id);
        if (handler != 0) {
            result = handler(element, mask, set);
        }
    }
    return result;
}
/* localdecomp:end func_003E7838 */

LINKER_REMNANT("asm/remnants", func_003E7920);

/* localdecomp:start func_003E7928 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_s32x2_003E7928[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E23C0;
extern S_003E23C0 gui_manager_003E7928;
extern u8 gui_set_alignment_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets its horizontal and vertical alignment (1 start, 2 end, 3 center). Returns the handler's
   result, or 0 when there is no element or handler. */
s32 gui_element_set_alignment(s32 element_id, s32 horizontal, s32 vertical) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &gui_manager_003E7928;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_s32x2_003E7928)(gui_set_alignment_handlers, type_id);
        if (handler != 0) {
            result = handler(element, horizontal, vertical);
        }
    }
    return result;
}
/* localdecomp:end func_003E7928 */

LINKER_REMNANT("asm/remnants", func_003E7A10);

/* localdecomp:start func_003E7A18 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E24B0;
extern S_003E24B0 gui_manager_003E7A18[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern void gui_element_set_flags_front(void *p, s32, s32);
/* Finds the element by id on the current GUI page and shows or hides it (flag 1). Returns 1 when
   the element exists, else 0. */
s32 gui_element_set_visible_by_id(s32 element_id, s32 on) {
    S_003E24B0 *ready_manager;
    S_003E24B0 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = gui_manager_003E7A18;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_element_type_id) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        gui_element_set_flags_front(element, 1, on);
    }
    return result;
}
/* localdecomp:end func_003E7A18 */

/* localdecomp:start func_003E7AC8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E2560;
extern S_003E2560 gui_manager_003E7AC8[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern void gui_element_set_flags_front(void *p, s32, s32);
/* Finds the element by id on the current GUI page and turns the drop shadow on or off for it
   (flag 0x40). Returns 1 when the element exists, else 0. */
s32 gui_element_set_shadow_enabled(s32 element_id, s32 on) {
    S_003E2560 *ready_manager;
    S_003E2560 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = gui_manager_003E7AC8;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_element_type_id) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        gui_element_set_flags_front(element, 0x40, on);
    }
    return result;
}
/* localdecomp:end func_003E7AC8 */

LINKER_REMNANT("asm/remnants", func_003E7B78);

/* localdecomp:start func_003E7B80 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_get_bounds_003E7B80[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2618;
extern S_003E2618 gui_manager_003E7B80;
extern u8 gui_get_bounds_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   returns its bounding rectangle in screen fractions. Returns the handler's result, or 0 when
   there is no element or handler. */
s32 gui_element_get_bounds(s32 element_id, s32 out_left, s32 out_top, s32 out_right, s32 out_bottom) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2618 *manager;

    result = 0;
    manager = &gui_manager_003E7B80;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_get_bounds_003E7B80)(gui_get_bounds_handlers, type_id);
        if (handler != 0) {
            result = handler(element, out_left, out_top, out_right, out_bottom);
        }
    }
    return result;
}
/* localdecomp:end func_003E7B80 */

LINKER_REMNANT("asm/remnants", func_003E7C88);

/* localdecomp:start func_003E7C90 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_set_text_003E7C90[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_3E2728;
extern S_3E2728 gui_manager_003E7C90;
extern u8 gui_text_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the string it shows. The pointer is kept, not copied. Returns the handler's result, or 0
   when there is no element or handler. */
s32 gui_element_set_text_by_id(s32 element_id, s32 text) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_3E2728 *manager;

    result = 0;
    manager = &gui_manager_003E7C90;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_set_text_003E7C90)(gui_text_handlers, type_id);
        if (handler != 0) {
            result = handler(element, text);
        }
    }
    return result;
}
/* localdecomp:end func_003E7C90 */

LINKER_REMNANT("asm/remnants", func_003E7D68);

/* localdecomp:start func_003E7D70 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_value_003E7D70[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2808;
extern S_003E2808 gui_manager_003E7D70;
extern u8 gui_colour_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets its RGBA color. Returns the handler's result, or 0 when there is no element or handler. */
s32 gui_element_set_colour_by_id(s32 element_id, s32 colour) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2808 *manager;

    result = 0;
    manager = &gui_manager_003E7D70;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_value_003E7D70)(gui_colour_handlers, type_id);
        if (handler != 0) {
            result = handler(element, colour);
        }
    }
    return result;
}
/* localdecomp:end func_003E7D70 */

/* localdecomp:start func_003E7E48 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_value_003E7E48[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E28E0;
extern S_003E28E0 gui_manager_003E7E48;
extern u8 gui_sprite_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the sprite a sprite element shows. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 gui_sprite_set_sprite_by_id(s32 element_id, s32 sprite) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E28E0 *manager;

    result = 0;
    manager = &gui_manager_003E7E48;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_value_003E7E48)(gui_sprite_handlers, type_id);
        if (handler != 0) {
            result = handler(element, sprite);
        }
    }
    return result;
}
/* localdecomp:end func_003E7E48 */

/* localdecomp:start func_003E7F20 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern void *gui_small_handlers_find_value();
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E29B8;
extern S_003E29B8 gui_manager_003E7F20;
extern u8 gui_font_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the font of a text or text box element. Returns the handler's result, or 0 when there is
   no element or handler. */
s32 gui_element_set_font(s32 element_id, s32 font)
{
  s32 *ready_manager;
  s32 (*handler)(void *, s32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E29B8 *manager;
  result = 0;
  manager = &gui_manager_003E7F20;
  if (manager->f4 != 0)
  {
    ready_manager = (s32 *) manager;
  }
  else
  {
    ready_manager = (s32 *) gui_manager_init(manager);
  }
  element = (void *) gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
  if ((element == 0) || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_001D9668) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
 do { type_id = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element); } while (0);
    handler = (void *) gui_small_handlers_find_value(gui_font_handlers, type_id);
    if (handler != 0)
    {
      result = handler(element, font);
    }
  }
  return result;
}
/* localdecomp:end func_003E7F20 */

/* localdecomp:start func_003E7FF8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_corner_colors_003E7FF8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2A90;
extern S_003E2A90 gui_manager_003E7FF8;
extern u8 gui_corner_colour_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets the four corner colors of a sprite element. Returns the handler's result, or 0 when there
   is no element or handler. */
s32 gui_sprite_set_corner_colours(s32 element_id, s32 colour0, s32 colour1, s32 colour2, s32 colour3) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2A90 *manager;

    result = 0;
    manager = &gui_manager_003E7FF8;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_corner_colors_003E7FF8)(gui_corner_colour_handlers, type_id);
        if (handler != 0) {
            result = handler(element, colour0, colour1, colour2, colour3);
        }
    }
    return result;
}
/* localdecomp:end func_003E7FF8 */

/* localdecomp:start func_003E8100 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_model_003E8100[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2B98;
extern S_003E2B98 gui_manager_003E8100;
extern u8 gui_model_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets a model element's model table (+0x44) and the model's index in it (+0x40). Returns the
   handler's result, or 0 when there is no element or handler. */
s32 gui_model_set_model(s32 element_id, s32 model_table, s32 model_index) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2B98 *manager;

    result = 0;
    manager = &gui_manager_003E8100;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_model_003E8100)(gui_model_handlers, type_id);
        if (handler != 0) {
            result = handler(element, model_table, model_index);
        }
    }
    return result;
}
/* localdecomp:end func_003E8100 */

LINKER_REMNANT("asm/remnants", func_003E81E8);

/* localdecomp:start func_003E81F0 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_f32x2_003E81F0[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2C88;
extern S_003E2C88 gui_manager_003E81F0;
extern u8 gui_size_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   sets its width and height in screen fractions. Returns the handler's result, or 0 when there
   is no element or handler. */
s32 gui_element_set_size_by_id(s32 element_id, f32 width, f32 height) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2C88 *manager;

    result = 0;
    manager = &gui_manager_003E81F0;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_f32x2_003E81F0)(gui_size_handlers, type_id);
        if (handler != 0) {
            result = handler(element, width, height);
        }
    }
    return result;
}
/* localdecomp:end func_003E81F0 */

LINKER_REMNANT("asm/remnants", func_003E82D8);

/* localdecomp:start func_003E82F8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2D90;
extern S_3E2D90 gui_manager_003E82F8;
extern void *gui_manager_init();
extern void gui_manager_select_page();
/* Selects which of the GUI manager's contexts is current; page and element lookups go through
   it. */
void gui_context_select(s32 index) {
    S_3E2D90 *manager;
    if (gui_manager_003E82F8.x4) manager = &gui_manager_003E82F8;
    else manager = gui_manager_init(&gui_manager_003E82F8);
    gui_manager_select_page(manager, index);
}
/* localdecomp:end func_003E82F8 */

LINKER_REMNANT("asm/remnants", func_003E8340);

/* localdecomp:start func_003E8348 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2DE0;
extern S_3E2DE0 gui_manager_003E8348;
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_set_root(s32, s32, s32);
/* Puts the element with the given id into a numbered slot (0-34) of the current page. Returns 1
   when done, 0 when the slot is taken or the element does not exist. */
s32 gui_slot_assign(s32 slot, s32 element_id) {
    S_3E2DE0 *manager;
    s32 result = 0;
    s32 page;
    if (gui_manager_003E8348.x4) manager = &gui_manager_003E8348;
    else manager = gui_manager_init(&gui_manager_003E8348);
    page = gui_manager_current_page(manager);
    if (page) result = gui_page_set_root(page, slot, element_id);
    return result;
}
/* localdecomp:end func_003E8348 */

/* localdecomp:start func_003E83C8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2E60;
extern S_3E2E60 gui_manager_003E83C8;
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_set_next_screen();
/* Queues a screen to replace the one whose callbacks are running now, on the current page.
   Returns 1 when queued, else 0. */
s32 gui_screen_queue_next(s32 screen) {
    S_3E2E60 *manager;
    s32 result = 0;
    s32 page;
    if (gui_manager_003E83C8.x4) manager = &gui_manager_003E83C8;
    else manager = gui_manager_init(&gui_manager_003E83C8);
    page = gui_manager_current_page(manager);
    if (page) result = gui_page_set_next_screen(page, screen);
    return result;
}
/* localdecomp:end func_003E83C8 */

LINKER_REMNANT("asm/remnants", func_003E8438);

/* localdecomp:start func_003E8440 */
extern s32 gui_page_queue_screen(s32, s32);
s32 *gui_manager_init_003E8440(s32 *);                  /* extern */
s32 gui_manager_current_page_003E8440(s32 *);                       /* extern */
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E2ED8;
extern S_001DA9B8_003E2ED8 gui_manager_003E8440[];

/* Queues a screen in a free screen place of the current page. Returns the place's index, or -1. */
s32 gui_screen_open(s32 screen) {
    s32 *manager;
    s32 page;
    s32 place;

    place = -1;
    if (gui_manager_003E8440->f4 != 0) {
        manager = gui_manager_003E8440;
    } else {
        manager = gui_manager_init_003E8440(gui_manager_003E8440);
    }
    page = gui_manager_current_page_003E8440(manager);
    if (page != 0) {
        place = gui_page_queue_screen(page, screen);
    }
    return place;
}
/* localdecomp:end func_003E8440 */

/* localdecomp:start func_003E84B0 */
typedef struct { s32 a; s32 b; } S_3E2F48;
extern S_3E2F48 gui_manager_003E84B0[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_close_screen(void *, s32);
static inline S_3E2F48 *get_3E2F48(void) {
    S_3E2F48 *p = gui_manager_003E84B0;
    if (p->b != 0) return p;
    return gui_manager_init();
}
/* Asks the screen in the given place of the current page to close and drops any screen queued
   behind it. Returns 1 when a request was made, else 0. */
s32 gui_screen_close(s32 place) {
    s32 result = 0;
    void *page = gui_manager_current_page(get_3E2F48());
    if (page != 0) result = gui_page_close_screen(page, place);
    return result;
}
/* localdecomp:end func_003E84B0 */

LINKER_REMNANT("asm/remnants", func_003E8520);

/* localdecomp:start func_003E8528 */
s32 gui_page_screen(s32, s32);                        /* extern */
s32 *gui_manager_init_003E8528(s32 *);                  /* extern */
s32 gui_manager_current_page_003E8528(s32 *);                       /* extern */
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E2FC0;
extern S_001DA9B8_003E2FC0 gui_manager_003E8528[];

/* Writes the screen running in the given place of the current page to *arg1. Returns 0 when
   there is no current page, else 1. */
s32 gui_screen_get(s32 place, s32 *out_screen) {
    s32 *manager;
    s32 page;
    s32 result;

    result = 0;
    if (gui_manager_003E8528->f4 != 0) {
        manager = gui_manager_003E8528;
    } else {
        manager = gui_manager_init_003E8528(gui_manager_003E8528);
    }
    page = gui_manager_current_page_003E8528(manager);
    if (page != 0) {
        result = 1;
        *out_screen = gui_page_screen(page, place);
    }
    return result;
}
/* localdecomp:end func_003E8528 */

/* localdecomp:start func_003E85A8 */
typedef struct { s32 a; s32 b; } S_3E3040;
extern S_3E3040 gui_manager_003E85A8[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern void gui_page_release_root(void *, s32);
/* Releases a numbered slot of the current page, dropping its reference to the element. Returns 1
   when there is a current page. */
s32 gui_slot_release_current_page(s32 slot) {
    S_3E3040 *manager = gui_manager_003E85A8;
    void *page;
    s32 result = 0;
    { S_3E3040 *ready_manager; if (manager->b != 0) ready_manager = manager; else ready_manager = gui_manager_init(); page = gui_manager_current_page(ready_manager); }
    if (page) { gui_page_release_root(page, slot); result = 1; }
    return result;
}
/* localdecomp:end func_003E85A8 */

LINKER_REMNANT("asm/remnants", func_003E8618);

/* localdecomp:start func_003E8630 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_value_003E8630[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E30C8;
extern S_003E30C8 gui_manager_003E8630;
extern u8 gui_add_child_handlers[];
/* Finds the element by id on the current GUI page and, through the handler its type registered,
   adds a child element to a container. Returns the handler's result, or 0 when there is no
   element or handler. */
s32 gui_container_add(s32 container_id, s32 child_id) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *container;
    S_003E30C8 *manager;

    result = 0;
    manager = &gui_manager_003E8630;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    container = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), container_id);
    if ((container == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)container + 8)) + 0x10))(container, D_001D9668) == 0)) {
        container = 0;
    }
    if (container != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)container + 8)) + 0xC))(container);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_value_003E8630)(gui_add_child_handlers, type_id);
        if (handler != 0) {
            result = handler(container, child_id);
        } else {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_003E8630 */

/* localdecomp:start func_003E8710 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_sprite_class_id;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E31A8;
extern S_003E31A8 gui_manager_003E8710;
/* Finds the sprite element by id and stores a pointer at its +0x50, the object its sprite
   changes drive (probably an animation player). Returns 1 when found. */
s32 gui_sprite_set_image_loader_by_id(s32 element_id, s32 player) {
    s32 *ready_manager;
    s32 result;
    void *found;
    void *element;
    S_003E31A8 *manager;

    result = 0;
    manager = &gui_manager_003E8710;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_sprite_class_id) != 0) ? found : 0;
    if (element != 0) {
        *(s32 *)((u8 *)element + 0x50) = player;
        result = 1;
    }
    return result;
}
/* localdecomp:end func_003E8710 */

/* localdecomp:start func_003E87B8 */
void *gui_page_find_element_003E87B8(s32, s32);                      /* extern */
s32 *gui_manager_init_003E87B8(s32 *);                  /* extern */
s32 gui_manager_current_page_003E87B8(s32 *);                       /* extern */
s32 gui_element_set_flags_by_id(s32, s32, s32);
void image_widget_set_fade_frames(void *, s32);
extern s32 gui_sprite_class_id;
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E3250;
extern S_001DA9B8_003E3250 gui_manager_003E87B8[];

/* For a sprite element, sets or clears flag 0x8000 and stores a byte at +0x4C (0 becomes 1);
   with the flag set a sprite change is deferred, so this probably configures animated sprite
   changes. Returns 1 when the element is a sprite. */
s32 gui_sprite_set_fade_frames_by_id(s32 element_id, s32 on, s32 value) {
    s32 *manager;
    s32 result;
    void *element;

    result = 0;
    if (gui_manager_003E87B8->f4 != 0) {
        manager = gui_manager_003E87B8;
    } else {
        manager = gui_manager_init_003E87B8(gui_manager_003E87B8);
    }
    element = gui_page_find_element_003E87B8(gui_manager_current_page_003E87B8(manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)((*(void **)((u8 *)(element) + 8))) + 0x10))(element, gui_sprite_class_id) == 0)) {
        element = 0;
    }
    if (element != 0) {
        result = 1;
        gui_element_set_flags_by_id(element_id, 0x8000, on);
        image_widget_set_fade_frames(element, value);
    }
    return result;
}
/* localdecomp:end func_003E87B8 */

LINKER_REMNANT("asm/remnants", func_003E8888);

/* localdecomp:start func_003E8898 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E3330;
extern S_003E3330 gui_manager_003E8898[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_text_class_id;
extern void text_widget_set_fit(void *p, f32, f32);
/* For a text element, sets the width its text is fitted to and the smallest scale it may shrink
   to. Returns 1 when found. */
s32 gui_text_set_fit(s32 element_id, f32 width, f32 min_scale) {
    S_003E3330 *ready_manager;
    S_003E3330 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = gui_manager_003E8898;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_text_class_id) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        text_widget_set_fit(element, width, min_scale);
    }
    return result;
}
/* localdecomp:end func_003E8898 */

LINKER_REMNANT("asm/remnants", func_003E8950);

/* localdecomp:start func_003E8958 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E33F0;
extern S_003E33F0 gui_manager_003E8958[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_text_class_id;
extern void text_widget_set_flag(u8 *p, u8, s32);
/* For a text element, turns shrinking to the fit width on or off. Returns 1 when found. */
s32 gui_text_set_shrink_to_fit_by_id(s32 element_id, s32 on) {
    S_003E33F0 *ready_manager;
    S_003E33F0 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = gui_manager_003E8958;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_text_class_id) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        text_widget_set_flag(element, 1, on);
    }
    return result;
}
/* localdecomp:end func_003E8958 */

/* localdecomp:start func_003E8A08 */
s32 gui_container_add(s32, s32);
/* Adds two child elements to a container, trying every one. Returns 1 only if all were added. */
s32 gui_container_add_two(s32 container_id, s32 child1_id, s32 child2_id) {
    s32 first_added = gui_container_add(container_id, child1_id) != 0;
    s32 second_added = gui_container_add(container_id, child2_id) != 0;
    return first_added & second_added;
}
/* localdecomp:end func_003E8A08 */

/* localdecomp:start func_003E8A58 */
extern s32 gui_container_add();
/* Adds four child elements to a container, trying every one. Returns 1 only if all were added. */
s32 gui_container_add_four(s32 container_id, s32 child1_id, s32 child2_id, s32 child3_id, s32 child4_id) {
    s32 all_added;
    s32 added;
    all_added = gui_container_add(container_id, child1_id) != 0;
    added = gui_container_add(container_id, child2_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child3_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child4_id) != 0;
    return all_added & added;
}
/* localdecomp:end func_003E8A58 */

/* localdecomp:start func_003E8AE8 */
extern s32 gui_container_add();
/* Adds five child elements to a container, trying every one. Returns 1 only if all were added. */
s32 gui_container_add_five(s32 container_id, s32 child1_id, s32 child2_id, s32 child3_id, s32 child4_id, s32 child5_id) {
    s32 all_added;
    s32 added;
    all_added = gui_container_add(container_id, child1_id) != 0;
    added = gui_container_add(container_id, child2_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child3_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child4_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child5_id) != 0;
    return all_added & added;
}
/* localdecomp:end func_003E8AE8 */

/* localdecomp:start func_003E8B98 */
extern s32 gui_container_add();
/* Adds six child elements to a container, trying every one. Returns 1 only if all were added. */
s32 gui_container_add_six(s32 container_id, s32 child1_id, s32 child2_id, s32 child3_id, s32 child4_id, s32 child5_id, s32 child6_id) {
    s32 all_added;
    s32 added;
    all_added = gui_container_add(container_id, child1_id) != 0;
    added = gui_container_add(container_id, child2_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child3_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child4_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child5_id) != 0;
    all_added = all_added & added;
    added = gui_container_add(container_id, child6_id) != 0;
    return all_added & added;
}
/* localdecomp:end func_003E8B98 */

/* localdecomp:start func_003E8C68 */
extern s32 gui_container_add(s32, s32);
/* Adds seven child elements to a container, trying every one. Returns 1 only if all were added. */
s32 gui_container_add_seven(s32 container_id, s32 child1_id, s32 child2_id, s32 child3_id, s32 child4_id, s32 child5_id, s32 child6_id, s32 child7_id) {
    s32 all_added;
    s32 added;
    all_added = gui_container_add(container_id, child1_id) != 0;
    added = gui_container_add(container_id, child2_id) != 0; all_added = all_added & added;
    added = gui_container_add(container_id, child3_id) != 0; all_added = all_added & added;
    added = gui_container_add(container_id, child4_id) != 0; all_added = all_added & added;
    added = gui_container_add(container_id, child5_id) != 0; all_added = all_added & added;
    added = gui_container_add(container_id, child6_id) != 0; all_added = all_added & added;
    added = gui_container_add(container_id, child7_id) != 0; all_added = all_added & added;
    return all_added;
}
/* localdecomp:end func_003E8C68 */

/* localdecomp:start func_003E8D58 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E37F0;
extern S_003E37F0 gui_manager_003E8D58[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_container_class_id;
extern void container_widget_set_flag(void *p, s32, s32);
/* For a container element, sets or clears bits of the flag byte in its child list (bit 0 clips
   the children to the container). Returns 1 when found. */
s32 gui_container_set_flags_by_id(s32 element_id, s32 mask, s32 set) {
    S_003E37F0 *ready_manager;
    S_003E37F0 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = gui_manager_003E8D58;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_container_class_id) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        container_widget_set_flag(element, mask, set);
    }
    return result;
}
/* localdecomp:end func_003E8D58 */

LINKER_REMNANT("asm/remnants", func_003E8E10);

/* localdecomp:start func_003E8E18 */
extern s32 gui_container_set_flags_by_id(s32 arg0, s32 arg1, s32 arg2);
 
/* Turns clipping of a container's children to its rectangle on or off. */
void gui_container_set_clip(void *container_id, s32 on) {
    gui_container_set_flags_by_id(container_id, 1, on);
}
/* localdecomp:end func_003E8E18 */

/* localdecomp:start func_003E8E38 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E38D0;
extern S_003E38D0 gui_manager_003E8E38[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_text_box_class_id;
extern s32 text_box_widget_set_alignment(u8 *arg0, s32, s32);
/* For a text box element, sets its alignment: horizontal 0 left or 1 center, vertical 0 top or 1
   middle. Returns 1 when the element is a text box, whatever the values. */
s32 gui_text_box_set_alignment(s32 element_id, s32 horizontal, s32 vertical) {
    S_003E38D0 *ready_manager;
    S_003E38D0 *manager;
    void *found;
    void *element;
    s32 result = 0;
    manager = gui_manager_003E8E38;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_text_box_class_id) != 0) ? found : 0;
    if (element != 0) {
        result = 1;
        text_box_widget_set_alignment(element, horizontal, vertical);
    }
    return result;
}
/* localdecomp:end func_003E8E38 */

/* localdecomp:start func_003E8EF0 */
extern s32 gui_create_model();
extern s32 func_00392A18();
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_model_set_frame_by_id(s32, f32);
/* Creates a model element and sets its model, color, size, position and frame. Returns 1 only if
   every step succeeded. */
s32 gui_model_create(s32 element_id, s32 model_index, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 frame) {
    s32 created = gui_create_model(element_id);
    s32 ok = gui_model_set_model(element_id, func_00392A18(), model_index) != 0;
    s32 step_ok;
    if (!created) ok = 0;
    step_ok = gui_element_set_colour_by_id(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_size_by_id(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_position_by_id(element_id, x, y) != 0;
    ok = ok & step_ok;
    step_ok = gui_model_set_frame_by_id(element_id, frame) != 0;
    return ok & step_ok;
}
/* localdecomp:end func_003E8EF0 */

/* localdecomp:start func_003E8FE8 */
extern s32 gui_create_text();
extern s32 gui_element_set_text_by_id(s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
/* Creates a text element and sets its string, color, size and position. Returns 1 only if every
   step succeeded. */
s32 gui_text_create(s32 element_id, s32 text, s32 colour, f32 x, f32 y, f32 width, f32 height) {
    s32 created = gui_create_text(element_id);
    s32 ok = gui_element_set_text_by_id(element_id, text) != 0;
    s32 step_ok;
    if (!created) ok = 0;
    step_ok = gui_element_set_colour_by_id(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_size_by_id(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_position_by_id(element_id, x, y) != 0;
    return ok & step_ok;
}
/* localdecomp:end func_003E8FE8 */

/* localdecomp:start func_003E90B8 */
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_offset_by_id(s32, f32, f32);
/* Creates a text element with a drop shadow at the given offset. Returns 1 only if it was
   created and the shadow set up. */
s32 gui_text_create_shadowed(s32 element_id, s32 text, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 shadow_x, f32 shadow_y) {
    s32 ok;
    s32 flag_ok;
    s32 created;
    created = gui_text_create(element_id, text, colour, x, y, width, height);
    ok = gui_element_set_shadow_offset_by_id(element_id, shadow_x, shadow_y) != 0;
    if (created == 0) ok = 0;
    flag_ok = ((s32 (*)(s32, s32, s32))gui_element_set_flags_by_id)(element_id, 0x40, 1) != 0;
    return ok & flag_ok;
}
/* localdecomp:end func_003E90B8 */

/* localdecomp:start func_003E9138 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E3BD0;
extern S_003E3BD0 gui_manager_003E9138[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_create_sprite(s32);
extern s32 gui_sprite_class_id;
/* Creates a sprite element, sets its position, color, size and sprite, and clears its halfword
   at +0x4A. Returns 1 only if every step succeeded. */
s32 gui_sprite_create(s32 element_id, s32 colour, s32 sprite, f32 x, f32 y, f32 width, f32 height) {
    S_003E3BD0 *manager;
    S_003E3BD0 *ready_manager;
    void *found;
    void *element;
    s32 ok;
    s32 step_ok;
    ok = gui_create_sprite(element_id);
    step_ok = gui_element_set_position_by_id(element_id, x, y) != 0;
    if (!ok) step_ok = 0;
    ok = step_ok;
    step_ok = gui_element_set_colour_by_id(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_size_by_id(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = gui_sprite_set_sprite_by_id(element_id, sprite) != 0;
    ok = ok & step_ok;
    manager = gui_manager_003E9138;
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_sprite_class_id) != 0) ? found : 0;
    *(s16 *)((u8 *)element + 0x4A) = 0;
    return ok;
}
/* localdecomp:end func_003E9138 */

/* localdecomp:start func_003E9270 */
extern s32 gui_outline_add();
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_outline_set_thickness(s32, f32, f32);
/* Creates an outline element (a rectangle drawn as four bars) and sets its position, color, size
   and bar thickness. Returns 1 only if every step succeeded. */
s32 gui_outline_create(s32 element_id, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 bar_width, f32 bar_height) {
    s32 created = gui_outline_add(element_id);
    s32 ok = gui_element_set_position_by_id(element_id, x, y) != 0;
    s32 step_ok;
    if (!created) ok = 0;
    step_ok = gui_element_set_colour_by_id(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_size_by_id(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = gui_outline_set_thickness(element_id, bar_width, bar_height) != 0;
    return ok & step_ok;
}
/* localdecomp:end func_003E9270 */

/* localdecomp:start func_003E9358 */
extern s32 gui_text_box_add();
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_text_by_id(s32, s32);
extern s32 gui_text_box_set_scale_by_id(s32, f32);
/* Creates a text box element and sets its position, color, size, string and the float at +0x28
   (probably the text scale). Returns 1 only if every step succeeded. */
s32 gui_text_box_create(s32 element_id, s32 text, s32 colour, f32 x, f32 y, f32 width, f32 height, f32 scale) {
    s32 created = gui_text_box_add(element_id);
    s32 ok = gui_element_set_position_by_id(element_id, x, y) != 0;
    s32 step_ok;
    if (!created) ok = 0;
    step_ok = gui_element_set_colour_by_id(element_id, colour) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_size_by_id(element_id, width, height) != 0;
    ok = ok & step_ok;
    step_ok = gui_element_set_text_by_id(element_id, text) != 0;
    ok = ok & step_ok;
    step_ok = gui_text_box_set_scale_by_id(element_id, scale) != 0;
    return ok & step_ok;
}
/* localdecomp:end func_003E9358 */

/* localdecomp:start func_003E9450 */
extern void gui_container_create();
 
/* Calls `gui_container_create`. */
void gui_container_create_by_id(void) {
    gui_container_create();
}
/* localdecomp:end func_003E9450 */

extern u8 gui_handlers_registered;
extern s32 gui_container_class_id;
extern s32 gui_outline_class_id;
extern s32 gui_sprite_class_id;
extern s32 gui_text_class_id;
extern s32 gui_text_box_class_id;
extern s32 gui_model_class_id;
extern s32 gui_scroll_handlers[2];
extern s32 gui_text_scale_handlers_003E9470[2];
extern s32 gui_line_height_handlers[2];
extern s32 D_001DA9A8[2];
extern s32 gui_thickness_handlers[2];
extern s32 gui_font_handlers_003E9470[2];
extern u8 gui_position_handlers[];
extern u8 gui_get_position_handlers[];
extern u8 gui_size_handlers[];
extern u8 gui_text_handlers[];
extern u8 D_0031B8E8[];
extern u8 gui_colour_handlers[];
extern u8 gui_shadow_offset_handlers[];
extern u8 gui_get_line_height_handlers[];
extern u8 D_0031BA08[];
extern u8 gui_sprite_handlers[];
extern u8 gui_add_child_handlers[];
extern u8 gui_remove_children_handlers[];
extern u8 gui_child_area_handlers[];
extern u8 gui_model_handlers[];
extern u8 gui_model_frame_handlers[];
extern u8 gui_set_flags_handlers[];
extern u8 gui_get_flag_handlers[];
extern u8 gui_set_alignment_handlers[];
extern u8 gui_get_alignment_handlers[];
extern u8 gui_get_bounds_handlers[];
extern u8 gui_corner_colour_handlers[];
extern u8 gui_rotation_handlers[];
extern s32 gui_handlers_add_f32x2(void *, s32, void *);
extern s32 gui_handlers_add_get_pair_front(void *, s32, void *);
extern s32 gui_handlers_add_set_text_front(void *, s32, void *);
extern s32 gui_handlers_add_value_front(void *, s32, void *);
extern s32 gui_handlers_add_s32x2_front(void *, s32, void *);
extern s32 gui_handlers_add_get_flag_front(void *, s32, void *);
extern s32 gui_handlers_add_get_alignment_front(void *, s32, void *);
extern s32 gui_handlers_add_get_bounds_front(void *, s32, void *);
extern s32 gui_small_handlers_add_value_front(void *, s32, void *);
extern s32 gui_handlers_add_s32_s16_s16_s32(void *, s32, void *);
extern s32 gui_small_handlers_add_set_scroll_offset(void *, s32, void *);
extern s32 gui_small_handlers_add_set_float(void *, s32, void *);
extern s32 gui_handlers_add_get_line_spacing(void *, s32, void *);
extern s32 gui_handlers_add_corner_colors_front(void *, s32, void *);
extern s32 gui_handlers_add_f32_front(void *, s32, void *);
extern s32 gui_handlers_add_model_front(void *, s32, void *);
extern s32 gui_handlers_add_set_child_area(void *, s32, void *);
extern s32 gui_handlers_add_release_children(void *, s32, void *);
extern s32 gui_text_set_position_front(u8 *p, f32 a, f32 b);
extern s32 gui_text_get_position_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_set_text(u8 *p, s32 a);
extern s32 gui_text_set_size_front(u8 *p, f32 a, f32 b);
extern s32 gui_text_set_colour(u8 *p, s32 a);
extern s32 gui_text_set_flags_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_get_flag_front(u8 *p, s32 a, u8 *out);
extern s32 gui_text_set_alignment_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_get_alignment_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_set_shadow_offset_front(u8 *p, f32 a, f32 b);
extern s32 front_gui_text_get_edges_handler(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_text_set_font(u8 *p, s32 a);
extern s32 gui_text_box_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_text_box_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_text(u8 *p, s32 a);
extern s32 gui_text_box_set_cursor_text_handler(u8 *p, s32 a, s16 b, s16 c, s32 d);
extern s32 gui_text_box_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_text_box_set_colour(u8 *p, s32 a);
extern s32 gui_text_box_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_text_box_set_element_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_get_element_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_text_box_get_bounds(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_textbox_set_scroll_offset_handler(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_set_text_scale_handler(u8 *p, f32 a);
extern s32 gui_textbox_set_line_spacing_handler(u8 *p, f32 a);
extern s32 gui_textbox_set_scroll_offset_2_handler(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_get_line_spacing_handler(u8 *p, s32 a);
extern s32 gui_textbox_get_end_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_font(u8 *p, s32 a);
extern s32 gui_sprite_set_position_handler(u8 *p, f32 a, f32 b);
extern s32 gui_sprite_get_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_set_size_handler(u8 *p, f32 a, f32 b);
extern s32 gui_sprite_set_colour();
extern s32 gui_sprite_set_sprite();
extern s32 gui_sprite_set_flags_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_get_flag_handler(u8 *p, s32 a, u8 *out);
extern s32 gui_sprite_set_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_get_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_set_shadow_offset_handler(u8 *p, f32 a, f32 b);
extern s32 front_gui_sprite_get_edges_handler(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_sprite_set_corner_colors_handler(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gui_sprite_set_rotation(u8 *p, f32 a);
extern s32 gui_outline_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_outline_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_outline_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_outline_set_color(u8 *p, s32 a);
extern s32 gui_outline_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_outline_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_outline_set_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_outline_get_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_outline_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_outline_get_bounds(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_frame_set_thickness_front(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_model_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_model_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_colour(u8 *p, s32 a);
extern s32 gui_model_set_source();
extern s32 gui_model_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_model_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_model_set_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_model_get_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_model_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_anim_frame(u8 *p, f32 a);
extern s32 gui_model_get_bounds(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_container_set_child_area(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern s32 gui_container_add_child();
extern s32 gui_container_release_children_handler();
extern s32 gui_container_set_flags_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_get_flag_handler(u8 *p, s32 a, u8 *out);
extern s32 gui_container_set_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_get_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_set_shadow_offset_handler(u8 *p, f32 a, f32 b);
extern s32 gui_container_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_container_get_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_set_size_handler(u8 *p, f32 a, f32 b);
/* localdecomp:start func_003E9470 */
__asm__(".extern D_001D96BC, 1");
__asm__(".extern D_001D9700_003E9470, 48");
__asm__(".extern D_001D9730_003E9470, 48");
__asm__(".extern D_001D9760_003E9470, 48");
__asm__(".extern D_001D9790_003E9470, 48");
__asm__(".extern D_001D97C0_003E9470, 48");
__asm__(".extern D_001D97F0_003E9470, 48");
extern u8 gui_handlers_registered;
extern s32 gui_container_class_id_003E9470;
extern s32 gui_outline_class_id_003E9470;
extern s32 gui_sprite_class_id_003E9470;
extern s32 gui_text_class_id_003E9470;
extern s32 gui_text_box_class_id_003E9470;
extern s32 gui_model_class_id_003E9470;
__asm__(".extern D_001DA948, 32");
__asm__(".extern D_001DA968_003E9470, 32");
__asm__(".extern D_001DA988, 32");
__asm__(".extern D_001DA9A8, 32");
__asm__(".extern D_001DA9C8, 32");
__asm__(".extern D_001DA9E8_003E9470, 32");
extern s32 gui_scroll_handlers[2];
extern s32 gui_text_scale_handlers_003E9470[2];
extern s32 gui_line_height_handlers[2];
extern s32 D_001DA9A8[2];
extern s32 gui_thickness_handlers[2];
extern s32 gui_font_handlers_003E9470[2];
extern u8 gui_position_handlers[];
extern u8 gui_get_position_handlers[];
extern u8 gui_size_handlers[];
extern u8 gui_text_handlers[];
extern u8 D_0031B8E8[];
extern u8 gui_colour_handlers[];
extern u8 gui_shadow_offset_handlers[];
extern u8 gui_get_line_height_handlers[];
extern u8 D_0031BA08[];
extern u8 gui_sprite_handlers[];
extern u8 gui_add_child_handlers[];
extern u8 gui_remove_children_handlers[];
extern u8 gui_child_area_handlers[];
extern u8 gui_model_handlers[];
extern u8 gui_model_frame_handlers[];
extern u8 gui_set_flags_handlers[];
extern u8 gui_get_flag_handlers[];
extern u8 gui_set_alignment_handlers[];
extern u8 gui_get_alignment_handlers[];
extern u8 gui_get_bounds_handlers[];
extern u8 gui_corner_colour_handlers[];
extern u8 gui_rotation_handlers[];
extern s32 gui_handlers_add_f32x2(void *, s32, void *);
extern s32 gui_handlers_add_get_pair_front(void *, s32, void *);
extern s32 gui_handlers_add_set_text_front(void *, s32, void *);
extern s32 gui_handlers_add_value_front(void *, s32, void *);
extern s32 gui_handlers_add_s32x2_front(void *, s32, void *);
extern s32 gui_handlers_add_get_flag_front(void *, s32, void *);
extern s32 gui_handlers_add_get_alignment_front(void *, s32, void *);
extern s32 gui_handlers_add_get_bounds_front(void *, s32, void *);
extern s32 gui_small_handlers_add_value_front(void *, s32, void *);
extern s32 gui_handlers_add_s32_s16_s16_s32(void *, s32, void *);
extern s32 gui_small_handlers_add_set_scroll_offset(void *, s32, void *);
extern s32 gui_small_handlers_add_set_float(void *, s32, void *);
extern s32 gui_handlers_add_get_line_spacing(void *, s32, void *);
extern s32 gui_handlers_add_corner_colors_front(void *, s32, void *);
extern s32 gui_handlers_add_f32_front(void *, s32, void *);
extern s32 gui_handlers_add_model_front(void *, s32, void *);
extern s32 gui_handlers_add_set_child_area(void *, s32, void *);
extern s32 gui_handlers_add_release_children(void *, s32, void *);
extern s32 gui_text_set_position_front(u8 *p, f32 a, f32 b);
extern s32 gui_text_get_position_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_set_text(u8 *p, s32 a);
extern s32 gui_text_set_size_front(u8 *p, f32 a, f32 b);
extern s32 gui_text_set_colour(u8 *p, s32 a);
extern s32 gui_text_set_flags_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_get_flag_front(u8 *p, s32 a, u8 *out);
extern s32 gui_text_set_alignment_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_get_alignment_front(u8 *p, s32 a, s32 b);
extern s32 gui_text_set_shadow_offset_front(u8 *p, f32 a, f32 b);
extern s32 front_gui_text_get_edges_handler(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_text_set_font(u8 *p, s32 a);
extern s32 gui_text_box_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_text_box_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_text(u8 *p, s32 a);
extern s32 gui_text_box_set_cursor_text_handler(u8 *p, s32 a, s16 b, s16 c, s32 d);
extern s32 gui_text_box_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_text_box_set_colour(u8 *p, s32 a);
extern s32 gui_text_box_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_text_box_set_element_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_get_element_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_text_box_get_bounds(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_textbox_set_scroll_offset_handler(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_set_text_scale_handler(u8 *p, f32 a);
extern s32 gui_textbox_set_line_spacing_handler(u8 *p, f32 a);
extern s32 gui_textbox_set_scroll_offset_2_handler(u8 *p, f32 a, f32 b);
extern s32 gui_textbox_get_line_spacing_handler(u8 *p, s32 a);
extern s32 gui_textbox_get_end_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_text_box_set_font(u8 *p, s32 a);
extern s32 gui_sprite_set_position_handler(u8 *p, f32 a, f32 b);
extern s32 gui_sprite_get_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_set_size_handler(u8 *p, f32 a, f32 b);
extern s32 gui_sprite_set_colour();
extern s32 gui_sprite_set_sprite();
extern s32 gui_sprite_set_flags_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_get_flag_handler(u8 *p, s32 a, u8 *out);
extern s32 gui_sprite_set_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_get_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_sprite_set_shadow_offset_handler(u8 *p, f32 a, f32 b);
extern s32 front_gui_sprite_get_edges_handler(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_sprite_set_corner_colors_handler(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gui_sprite_set_rotation(u8 *p, f32 a);
extern s32 gui_outline_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_outline_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_outline_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_outline_set_color(u8 *p, s32 a);
extern s32 gui_outline_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_outline_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_outline_set_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_outline_get_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_outline_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_outline_get_bounds(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_frame_set_thickness_front(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_model_get_position(u8 *p, s32 a, s32 b);
extern s32 gui_model_set_size(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_colour(u8 *p, s32 a);
extern s32 gui_model_set_source();
extern s32 gui_model_set_flags(u8 *p, s32 a, s32 b);
extern s32 gui_model_get_flag(u8 *p, s32 a, u8 *out);
extern s32 gui_model_set_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_model_get_alignment(u8 *p, s32 a, s32 b);
extern s32 gui_model_set_shadow_offset(u8 *p, f32 a, f32 b);
extern s32 gui_model_set_anim_frame(u8 *p, f32 a);
extern s32 gui_model_get_bounds(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);
extern s32 gui_container_set_child_area(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern s32 gui_container_add_child();
extern s32 gui_container_release_children_handler();
extern s32 gui_container_set_flags_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_get_flag_handler(u8 *p, s32 a, u8 *out);
extern s32 gui_container_set_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_get_alignment_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_set_shadow_offset_handler(u8 *p, f32 a, f32 b);
extern s32 gui_container_set_position(u8 *p, f32 a, f32 b);
extern s32 gui_container_get_position_handler(u8 *p, s32 a, s32 b);
extern s32 gui_container_set_size_handler(u8 *p, f32 a, f32 b);

/* On first call, fills the per-property handler tables with the function each element type
   (text, text box, sprite, outline, model, container) uses for that property. Returns 1. */
s32 gui_handlers_register(void) {
    if (gui_handlers_registered == 0) {
        gui_handlers_registered = 1;
        gui_handlers_add_f32x2(gui_position_handlers, gui_text_class_id_003E9470, gui_text_set_position_front);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_text_class_id_003E9470, gui_text_get_position_front);
        gui_handlers_add_set_text_front(gui_text_handlers, gui_text_class_id_003E9470, gui_text_set_text);
        gui_handlers_add_f32x2(gui_size_handlers, gui_text_class_id_003E9470, gui_text_set_size_front);
        gui_handlers_add_value_front(gui_colour_handlers, gui_text_class_id_003E9470, gui_text_set_colour);
        gui_handlers_add_s32x2_front(gui_set_flags_handlers, gui_text_class_id_003E9470, gui_text_set_flags_front);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_text_class_id_003E9470, gui_text_get_flag_front);
        gui_handlers_add_s32x2_front(gui_set_alignment_handlers, gui_text_class_id_003E9470, gui_text_set_alignment_front);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_text_class_id_003E9470, gui_text_get_alignment_front);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_text_class_id_003E9470, gui_text_set_shadow_offset_front);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_text_class_id_003E9470, front_gui_text_get_edges_handler);
        gui_small_handlers_add_value_front(gui_font_handlers_003E9470, gui_text_class_id_003E9470, gui_text_set_font);
        gui_handlers_add_f32x2(gui_position_handlers, gui_text_box_class_id_003E9470, gui_text_box_set_position);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_text_box_class_id_003E9470, gui_text_box_get_position);
        gui_handlers_add_set_text_front(gui_text_handlers, gui_text_box_class_id_003E9470, gui_text_box_set_text);
        gui_handlers_add_s32_s16_s16_s32(D_0031B8E8, gui_text_box_class_id_003E9470, gui_text_box_set_cursor_text_handler);
        gui_handlers_add_f32x2(gui_size_handlers, gui_text_box_class_id_003E9470, gui_text_box_set_size);
        gui_handlers_add_value_front(gui_colour_handlers, gui_text_box_class_id_003E9470, gui_text_box_set_colour);
        gui_handlers_add_s32x2_front(gui_set_flags_handlers, gui_text_box_class_id_003E9470, gui_text_box_set_flags);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_text_box_class_id_003E9470, gui_text_box_get_flag);
        gui_handlers_add_s32x2_front(gui_set_alignment_handlers, gui_text_box_class_id_003E9470, gui_text_box_set_element_alignment);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_text_box_class_id_003E9470, gui_text_box_get_element_alignment);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_text_box_class_id_003E9470, gui_text_box_set_shadow_offset);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_text_box_class_id_003E9470, gui_text_box_get_bounds);
        gui_small_handlers_add_set_scroll_offset(gui_scroll_handlers, gui_text_box_class_id_003E9470, gui_textbox_set_scroll_offset_handler);
        gui_small_handlers_add_set_float(gui_text_scale_handlers_003E9470, gui_text_box_class_id_003E9470, gui_textbox_set_text_scale_handler);
        gui_small_handlers_add_set_float(gui_line_height_handlers, gui_text_box_class_id_003E9470, gui_textbox_set_line_spacing_handler);
        gui_small_handlers_add_set_scroll_offset(D_001DA9A8, gui_text_box_class_id_003E9470, gui_textbox_set_scroll_offset_2_handler);
        gui_handlers_add_get_line_spacing(gui_get_line_height_handlers, gui_text_box_class_id_003E9470, gui_textbox_get_line_spacing_handler);
        gui_handlers_add_get_pair_front(D_0031BA08, gui_text_box_class_id_003E9470, gui_textbox_get_end_position_handler);
        gui_small_handlers_add_value_front(gui_font_handlers_003E9470, gui_text_box_class_id_003E9470, gui_text_box_set_font);
        gui_handlers_add_f32x2(gui_position_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_position_handler);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_sprite_class_id_003E9470, gui_sprite_get_position_handler);
        gui_handlers_add_f32x2(gui_size_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_size_handler);
        gui_handlers_add_value_front(gui_colour_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_colour);
        gui_handlers_add_value_front(gui_sprite_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_sprite);
        gui_handlers_add_s32x2_front(gui_set_flags_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_flags_handler);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_sprite_class_id_003E9470, gui_sprite_get_flag_handler);
        gui_handlers_add_s32x2_front(gui_set_alignment_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_alignment_handler);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_sprite_class_id_003E9470, gui_sprite_get_alignment_handler);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_shadow_offset_handler);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_sprite_class_id_003E9470, front_gui_sprite_get_edges_handler);
        gui_handlers_add_corner_colors_front(gui_corner_colour_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_corner_colors_handler);
        gui_handlers_add_f32_front(gui_rotation_handlers, gui_sprite_class_id_003E9470, gui_sprite_set_rotation);
        gui_handlers_add_f32x2(gui_position_handlers, gui_outline_class_id_003E9470, gui_outline_set_position);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_outline_class_id_003E9470, gui_outline_get_position);
        gui_handlers_add_f32x2(gui_size_handlers, gui_outline_class_id_003E9470, gui_outline_set_size);
        gui_handlers_add_value_front(gui_colour_handlers, gui_outline_class_id_003E9470, gui_outline_set_color);
        gui_handlers_add_s32x2_front(gui_set_flags_handlers, gui_outline_class_id_003E9470, gui_outline_set_flags);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_outline_class_id_003E9470, gui_outline_get_flag);
        gui_handlers_add_s32x2_front(gui_set_alignment_handlers, gui_outline_class_id_003E9470, gui_outline_set_alignment);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_outline_class_id_003E9470, gui_outline_get_alignment);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_outline_class_id_003E9470, gui_outline_set_shadow_offset);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_outline_class_id_003E9470, gui_outline_get_bounds);
        gui_small_handlers_add_set_scroll_offset(gui_thickness_handlers, gui_outline_class_id_003E9470, gui_frame_set_thickness_front);
        gui_handlers_add_f32x2(gui_position_handlers, gui_model_class_id_003E9470, gui_model_set_position);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_model_class_id_003E9470, gui_model_get_position);
        gui_handlers_add_f32x2(gui_size_handlers, gui_model_class_id_003E9470, gui_model_set_size);
        gui_handlers_add_value_front(gui_colour_handlers, gui_model_class_id_003E9470, gui_model_set_colour);
        gui_handlers_add_model_front(gui_model_handlers, gui_model_class_id_003E9470, gui_model_set_source);
        gui_handlers_add_s32x2_front(gui_set_flags_handlers, gui_model_class_id_003E9470, gui_model_set_flags);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_model_class_id_003E9470, gui_model_get_flag);
        gui_handlers_add_s32x2_front(gui_set_alignment_handlers, gui_model_class_id_003E9470, gui_model_set_alignment);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_model_class_id_003E9470, gui_model_get_alignment);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_model_class_id_003E9470, gui_model_set_shadow_offset);
        gui_handlers_add_f32_front(gui_model_frame_handlers, gui_model_class_id_003E9470, gui_model_set_anim_frame);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_model_class_id_003E9470, gui_model_get_bounds);
        gui_handlers_add_set_child_area(gui_child_area_handlers, gui_container_class_id_003E9470, gui_container_set_child_area);
        gui_handlers_add_value_front(gui_add_child_handlers, gui_container_class_id_003E9470, gui_container_add_child);
        gui_handlers_add_release_children(gui_remove_children_handlers, gui_container_class_id_003E9470, gui_container_release_children_handler);
        gui_handlers_add_s32x2_front(gui_set_flags_handlers, gui_container_class_id_003E9470, gui_container_set_flags_handler);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_container_class_id_003E9470, gui_container_get_flag_handler);
        gui_handlers_add_s32x2_front(gui_set_alignment_handlers, gui_container_class_id_003E9470, gui_container_set_alignment_handler);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_container_class_id_003E9470, gui_container_get_alignment_handler);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_container_class_id_003E9470, gui_container_set_shadow_offset_handler);
        gui_handlers_add_f32x2(gui_position_handlers, gui_container_class_id_003E9470, gui_container_set_position);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_container_class_id_003E9470, gui_container_get_position_handler);
        gui_handlers_add_f32x2(gui_size_handlers, gui_container_class_id_003E9470, gui_container_set_size_handler);
    }
    return 1;
}
/* localdecomp:end func_003E9470 */

LINKER_REMNANT("asm/remnants", func_003E9CF0);

/* localdecomp:start func_003E9CF8 */
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
extern u8 gui_handlers_removed_f32x2;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_f32x2(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_f32x2) return handler;
    }
    return 0;
}
/* localdecomp:end func_003E9CF8 */

/* localdecomp:start func_003E9D78 */
extern u8 gui_handlers_removed_get_pair;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_get_pair(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_get_pair) return handler;
    }
    return 0;
}
/* localdecomp:end func_003E9D78 */

/* localdecomp:start func_003E9DF8 */
typedef struct { u32 key; void *val; } GuiSmallHandlerEntry;
typedef struct { s32 f0; s32 n; GuiSmallHandlerEntry e[3]; } GuiSmallHandlerTable;
extern u8 gui_scroll_table_deleted_slot;
/* Looks up the handler registered for an element type in a 3-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_small_handlers_find_f32x2(GuiSmallHandlerTable *table, u32 type_id) {
    s32 probe_offset;
    s32 table_size;
    void *deleted_marker;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    table_size = 3;
    deleted_marker = &gui_scroll_table_deleted_slot;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % table_size) + probe_offset) % table_size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != deleted_marker) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003E9DF8 */

/* localdecomp:start func_003E9E80 */
typedef struct { u32 key; void *val; } HE_003E4918;
typedef struct { s32 f0; s32 n; HE_003E4918 e[3]; } HT_003E4918;
extern u8 D_001DAA0C;
/* Looks up the handler registered for an element type in a 3-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_small_handlers_find_f32(HT_003E4918 *table, u32 type_id) {
    s32 probe_offset;
    s32 table_size;
    void *deleted_marker;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    table_size = 3;
    deleted_marker = &D_001DAA0C;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % table_size) + probe_offset) % table_size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != deleted_marker) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003E9E80 */

/* localdecomp:start func_003E9F08 */
extern u8 gui_handlers_removed_f32;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_f32(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_f32) return handler;
    }
    return 0;
}
/* localdecomp:end func_003E9F08 */

/* localdecomp:start func_003E9F88 */
extern u8 gui_handlers_removed_s32x2;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_s32x2(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_s32x2) return handler;
    }
    return 0;
}
/* localdecomp:end func_003E9F88 */

/* localdecomp:start func_003EA008 */
extern u8 gui_handlers_removed_get_flag;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_get_flag(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_get_flag) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA008 */

/* localdecomp:start func_003EA088 */
extern u8 gui_handlers_removed_get_alignment;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_get_alignment(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_get_alignment) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA088 */

/* localdecomp:start func_003EA108 */
extern u8 gui_handlers_removed_get_bounds;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_get_bounds(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_get_bounds) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA108 */

/* localdecomp:start func_003EA188 */
extern u8 gui_handlers_removed_set_text;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_set_text(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_set_text) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA188 */

/* localdecomp:start func_003EA208 */
extern u8 gui_handlers_removed_s32_s16_s16_s32;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_s32_s16_s16_s32(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_s32_s16_s16_s32) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA208 */

/* localdecomp:start func_003EA288 */
extern u8 gui_handlers_removed_value;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_value(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_value) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA288 */

/* localdecomp:start func_003EA308 */
typedef struct { u32 key; void *val; } HE_003E4DA0;
typedef struct { s32 f0; s32 n; HE_003E4DA0 e[3]; } HT_003E4DA0;
extern u8 gui_handlers_removed_small_value;
/* Looks up the handler registered for an element type in a 3-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_small_handlers_find_value(HT_003E4DA0 *table, u32 type_id) {
    s32 probe_offset;
    s32 table_size;
    void *deleted_marker;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    table_size = 3;
    deleted_marker = &gui_handlers_removed_small_value;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % table_size) + probe_offset) % table_size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != deleted_marker) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003EA308 */

/* localdecomp:start func_003EA390 */
extern u8 gui_handlers_removed_corner_colors;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_corner_colors(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_corner_colors) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA390 */

/* localdecomp:start func_003EA410 */
extern u8 gui_handlers_removed_model;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_model(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_model) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA410 */

/* localdecomp:start func_003EA490 */
extern u8 gui_child_area_table_deleted_slot;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_child_area(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_child_area_table_deleted_slot) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA490 */

/* localdecomp:start func_003EA510 */
extern u8 gui_line_spacing_table_deleted_slot;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_get_value(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_line_spacing_table_deleted_slot) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA510 */

/* localdecomp:start func_003EA590 */
extern u8 gui_release_table_deleted_slot;
/* Looks up the handler registered for an element type in a 8-entry open-addressed hash table.
   Returns the handler, or 0. */
void *gui_handlers_find_no_args(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_release_table_deleted_slot) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA590 */

/* localdecomp:start func_003EA610 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E50A8;
extern S_003E50A8 gui_manager_003EA610[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern s32 gui_page_add_element();
extern void *frame_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
/* Creates an outline element with the given id on the current page, unless the id is already
   used; frees it again if the page will not take it. Returns 1 when it was added. */
s32 gui_outline_add(s32 element_id) {
    S_003E50A8 *manager;
    S_003E50A8 *ready_manager;
    s32 result = 0;
    s32 page;
    s32 memory;
    s32 element;
    s32 size;
    s32 free_heap;
    s32 heap;
    ready_manager = gui_manager_003EA610;
    if (!ready_manager->x4) ready_manager = gui_manager_init();
    page = gui_manager_current_page(ready_manager);
    gui_heap_alloc_size_set(0x3C);
    size = gui_heap_alloc_size_get();
    if (page != 0) {
        if (gui_page_has_element(page, element_id) == 0) {
            manager = gui_manager_003EA610;
            if (manager->x4) ready_manager = manager;
            else ready_manager = gui_manager_init(manager);
            heap = gui_manager_pool(ready_manager, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap + 8))(heap, size);
            if (memory != 0) {
                element = (s32)frame_widget_construct(operator_new_placement(0x3C, memory));
                result = gui_page_add_element(page, element, element_id) != 0;
                if (result == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    manager = gui_manager_003EA610;
                    if (manager->x4) ready_manager = manager;
                    else ready_manager = gui_manager_init(manager);
                    free_heap = gui_manager_pool(ready_manager, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)free_heap + 0xC))(free_heap, memory);
                }
            }
        }
    }
    return result;
}
/* localdecomp:end func_003EA610 */

/* localdecomp:start func_003EA778 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E5210;
extern S_003E5210 gui_manager_003EA778[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern s32 gui_page_add_element();
extern void *text_box_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
/* Creates a text box element with the given id on the current page, unless the id is already
   used; frees it again if the page will not take it. Returns 1 when it was added. */
s32 gui_text_box_add(s32 element_id) {
    S_003E5210 *manager;
    S_003E5210 *ready_manager;
    s32 result = 0;
    s32 page;
    s32 memory;
    s32 element;
    s32 size;
    s32 free_heap;
    s32 heap;
    ready_manager = gui_manager_003EA778;
    if (!ready_manager->x4) ready_manager = gui_manager_init();
    page = gui_manager_current_page(ready_manager);
    gui_heap_alloc_size_set(0x38);
    size = gui_heap_alloc_size_get();
    if (page != 0) {
        if (gui_page_has_element(page, element_id) == 0) {
            manager = gui_manager_003EA778;
            if (manager->x4) ready_manager = manager;
            else ready_manager = gui_manager_init(manager);
            heap = gui_manager_pool(ready_manager, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap + 8))(heap, size);
            if (memory != 0) {
                element = (s32)text_box_widget_construct(operator_new_placement(0x38, memory));
                result = gui_page_add_element(page, element, element_id) != 0;
                if (result == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    manager = gui_manager_003EA778;
                    if (manager->x4) ready_manager = manager;
                    else ready_manager = gui_manager_init(manager);
                    free_heap = gui_manager_pool(ready_manager, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)free_heap + 0xC))(free_heap, memory);
                }
            }
        }
    }
    return result;
}
/* localdecomp:end func_003EA778 */
