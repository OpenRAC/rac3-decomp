#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/gui_alloc_size_set_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_screen_get(s32, s32 *);
extern s32 gui_screen_close(s32);
extern s32 gui_screen_open(s32 arg0);
extern s32 gui_screen_get(s32 arg0, s32 *arg1);
extern s32 gui_screen_close(s32 a);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 gui_handlers_register(void);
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
extern s32 gui_container_add_six(s32, s32, s32, s32, s32, s32, s32);
extern s32 gui_model_set_frame_by_id(s32, f32);
extern s32 gui_element_set_colour_by_id();
extern s32 gui_element_set_flags_by_id();
extern s32 gui_element_set_text_by_id();
extern s32 gui_sprite_set_corner_colours(s32, s32, s32, s32, s32);
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_heap_alloc_size_get(void);
/* --- end of declarations from other files --- */

extern f32 gui_draw_scale_x;
extern f32 gui_draw_scale_y;
extern s32 gui_draw_offset_x;
extern s32 gui_draw_offset_y;
extern f32 gui_screen_width;
extern f32 gui_screen_height;
extern f32 gui_layout_width;
extern f32 gui_layout_height;
extern f32 gui_font_line_height;
extern f32 gui_font_center_offset;
extern void gui_screen_update_scale_front();
extern void font_get_line_metrics_forward(f32 *, f32 *, s32);
/* localdecomp:start func_003E7758 */
extern s32 gui_alloc_size;
/* Records the byte size of the next GUI allocation. */
void gui_heap_alloc_size_set(s32 bytes) {
    gui_alloc_size = bytes;
}
/* localdecomp:end func_003E7758 */

/* localdecomp:start func_003E7760 */
extern s32 gui_alloc_size;
/* Returns the byte size recorded for the next GUI allocation. */
s32 gui_heap_alloc_size_get(void) {
    return gui_alloc_size;
}
/* localdecomp:end func_003E7760 */

/* localdecomp:start func_003E7768 */
/* Empty function; returns nothing meaningful. */
s32 func_003E7768(void) {
}
/* localdecomp:end func_003E7768 */

/* localdecomp:start func_003E7770 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_f32x2_003E7770[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
extern GuiManager gui_manager;
extern u8 gui_position_handlers[];
/* Sets the position of GUI element id, through the handler registered for its type. Returns the
   handler's result, or 0 if there is no such element or handler. */
s32 gui_element_set_position_by_id(s32 id, f32 x, f32 y) {
    s32 *manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    GuiManager *gui;

    result = 0;
    gui = &gui_manager;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_f32x2_003E7770)(gui_position_handlers, type_id);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_003E7770 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7858);

extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_small_handlers_find_f32x2_003E7860[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E1F40;
extern S_003E1F40 gui_manager_003E7860;
extern s32 gui_thickness_handlers[2];
/* localdecomp:start func_003E7860 */
/* from frontbin's twin func_003E74A8 */
/* declarations are above the marker in 3E7758.c */
__asm__(".extern D_001DA9C8, 32");
/* Sets the bar thickness of frame element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 gui_outline_set_thickness(s32 id, f32 width, f32 height) {
    s32 *manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E1F40 *gui;

    result = 0;
    gui = &gui_manager_003E7860;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_small_handlers_find_f32x2_003E7860)(gui_thickness_handlers, type_id);
        if (handler != 0) {
            result = handler(element, width, height);
        }
    }
    return result;
}
/* localdecomp:end func_003E7860 */

/* localdecomp:start func_003E7948 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_f32x2_003E7948[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2028;
extern S_003E2028 gui_manager_003E7948;
extern u8 gui_shadow_offset_handlers[];
/* Sets the drop shadow offset of GUI element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 gui_element_set_shadow_offset_by_id(s32 id, f32 x, f32 y) {
    s32 *manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2028 *gui;

    result = 0;
    gui = &gui_manager_003E7948;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_f32x2_003E7948)(gui_shadow_offset_handlers, type_id);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_003E7948 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7A30);

/* localdecomp:start func_003E7A38 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2118;
extern S_003E2118 gui_manager_003E7A38;
extern u8 gui_text_scale_handlers[];
/* Sets the value at +0x28 of the data of text box id (1.0 when new), through the handler
   registered for its type. Returns the handler's result, or 0 if there is no such element or
   handler. */
s32 gui_text_box_set_scale_by_id(s32 id, f32 value)
{
  s32 *manager;
  unsigned char new_var;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E2118 *gui;
  result = 0;
  gui = &gui_manager_003E7A38;
  if (gui->f4 != 0)
  {
    manager = (s32 *) gui;
  }
  else
  {
    manager = (s32 *) gui_manager_init(gui);
  }
  element = (void *) gui_page_find_element(gui_manager_current_page(manager), id);
  new_var = element == 0;
  if (new_var || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, D_001D9668) == 0))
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
/* localdecomp:end func_003E7A38 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7B10);

/* localdecomp:start func_003E7B18 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_f32_003E7B18[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E21F8;
extern S_003E21F8 gui_manager_003E7B18;
extern u8 gui_model_frame_handlers[];
/* Sets the animation frame of model element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 gui_model_set_frame_by_id(s32 id, f32 frame) {
    s32 *manager;
    s32 (*handler)(void *, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E21F8 *gui;

    result = 0;
    gui = &gui_manager_003E7B18;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_f32_003E7B18)(gui_model_frame_handlers, type_id);
        if (handler != 0) {
            result = handler(element, frame);
        }
    }
    return result;
}
/* localdecomp:end func_003E7B18 */

/* localdecomp:start func_003E7BF0 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_s32x2_003E7BF0[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E22D0;
extern S_003E22D0 gui_manager_003E7BF0;
extern u8 gui_flags_handlers[];
/* Sets or clears flag bits of GUI element id (the bits in mask; on non-zero sets them), through
   the handler registered for its type. Returns the handler's result, or 0 if there is no such
   element or handler. */
s32 gui_element_set_flags_by_id(s32 id, s32 mask, s32 on) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E22D0 *gui;

    result = 0;
    gui = &gui_manager_003E7BF0;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_s32x2_003E7BF0)(gui_flags_handlers, type_id);
        if (handler != 0) {
            result = handler(element, mask, on);
        }
    }
    return result;
}
/* localdecomp:end func_003E7BF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7CD8);

/* localdecomp:start func_003E7CE0 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_s32x2_003E7CE0[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E23C0;
extern S_003E23C0 gui_manager_003E7CE0;
extern u8 gui_alignment_handlers[];
/* Sets the two 2-bit alignment fields in the flags of GUI element id, through the handler
   registered for its type. Returns the handler's result, or 0 if there is no such element or
   handler. */
s32 gui_element_set_alignment(s32 id, s32 align_x, s32 align_y) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E23C0 *gui;

    result = 0;
    gui = &gui_manager_003E7CE0;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_s32x2_003E7CE0)(gui_alignment_handlers, type_id);
        if (handler != 0) {
            result = handler(element, align_x, align_y);
        }
    }
    return result;
}
/* localdecomp:end func_003E7CE0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7DC8);

/* localdecomp:start func_003E7DD0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E24B0;
extern S_003E24B0 gui_manager_003E7DD0[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern void gui_element_set_flags_front(void *p, s32, s32);
/* Shows or hides GUI element id (flag 1). Returns 1 if the element exists. */
s32 gui_element_set_visible_by_id(s32 id, s32 visible) {
    S_003E24B0 *gui;
    S_003E24B0 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = gui_manager_003E7DD0;
    if (manager->x4) gui = manager;
    else gui = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_element_type_id) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        gui_element_set_flags_front(element, 1, visible);
    }
    return ok;
}
/* localdecomp:end func_003E7DD0 */

/* localdecomp:start func_003E7E80 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E2560;
extern S_003E2560 gui_manager_003E7E80[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_element_type_id;
extern void gui_element_set_flags_front(void *p, s32, s32);
/* Turns the drop shadow of GUI element id on or off (flag 0x40). Returns 1 if the element
   exists. */
s32 gui_element_set_shadow_enabled(s32 id, s32 on) {
    S_003E2560 *gui;
    S_003E2560 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = gui_manager_003E7E80;
    if (manager->x4) gui = manager;
    else gui = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_element_type_id) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        gui_element_set_flags_front(element, 0x40, on);
    }
    return ok;
}
/* localdecomp:end func_003E7E80 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E7F30);

/* localdecomp:start func_003E7F38 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_get_bounds_003E7F38[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2618;
extern S_003E2618 gui_manager_003E7F38;
extern u8 gui_get_bounds_handlers[];
/* Writes the four bounds values of GUI element id through the pointers, through the handler
   registered for its type. Returns the handler's result, or 0 if there is no such element or
   handler. */
s32 gui_element_get_bounds(s32 id, s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2618 *gui;

    result = 0;
    gui = &gui_manager_003E7F38;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_get_bounds_003E7F38)(gui_get_bounds_handlers, type_id);
        if (handler != 0) {
            result = handler(element, x0, y0, x1, y1);
        }
    }
    return result;
}
/* localdecomp:end func_003E7F38 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8040);

/* localdecomp:start func_003E8048 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_set_text_003E8048[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_3E2728;
extern S_3E2728 gui_manager_003E8048;
extern u8 gui_text_handlers[];
/* Sets the string of a text or text box element, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 gui_element_set_text_by_id(s32 id, s32 text) {
    s32 *manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_3E2728 *gui;

    result = 0;
    gui = &gui_manager_003E8048;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_set_text_003E8048)(gui_text_handlers, type_id);
        if (handler != 0) {
            result = handler(element, text);
        }
    }
    return result;
}
/* localdecomp:end func_003E8048 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8120);

/* localdecomp:start func_003E8128 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_value_003E8128[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2808;
extern S_003E2808 gui_manager_003E8128;
extern u8 gui_color_handlers[];
/* Sets the color of GUI element id, through the handler registered for its type. Returns the
   handler's result, or 0 if there is no such element or handler. */
s32 gui_element_set_colour_by_id(s32 id, s32 color) {
    s32 *manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2808 *gui;

    result = 0;
    gui = &gui_manager_003E8128;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_value_003E8128)(gui_color_handlers, type_id);
        if (handler != 0) {
            result = handler(element, color);
        }
    }
    return result;
}
/* localdecomp:end func_003E8128 */

/* localdecomp:start func_003E8200 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_value_003E8200[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E28E0;
extern S_003E28E0 gui_manager_003E8200;
extern u8 gui_image_handlers[];
/* Sets the image of sprite element id, through the handler registered for its type. Returns the
   handler's result, or 0 if there is no such element or handler. */
s32 gui_sprite_set_sprite_by_id(s32 id, s32 image) {
    s32 *manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E28E0 *gui;

    result = 0;
    gui = &gui_manager_003E8200;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_value_003E8200)(gui_image_handlers, type_id);
        if (handler != 0) {
            result = handler(element, image);
        }
    }
    return result;
}
/* localdecomp:end func_003E8200 */

/* localdecomp:start func_003E82D8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern void *gui_small_handlers_find_value();
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E29B8;
extern S_003E29B8 gui_manager_003E82D8;
extern u8 gui_font_handlers[];
/* Passes a value to the handler in table `gui_font_handlers` for element id; for text elements it is
   stored at +0x58, through the handler registered for its type. Returns the handler's result, or
   0 if there is no such element or handler. */
s32 gui_element_set_font(s32 id, s32 value)
{
  s32 *manager;
  s32 (*handler)(void *, s32);
  s32 result;
  s32 type_id;
  void *element;
  S_003E29B8 *gui;
  result = 0;
  gui = &gui_manager_003E82D8;
  if (gui->f4 != 0)
  {
    manager = (s32 *) gui;
  }
  else
  {
    manager = (s32 *) gui_manager_init(gui);
  }
  element = (void *) gui_page_find_element(gui_manager_current_page(manager), id);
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
      result = handler(element, value);
    }
  }
  return result;
}
/* localdecomp:end func_003E82D8 */

/* localdecomp:start func_003E83B0 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_corner_colors_003E83B0[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2A90;
extern S_003E2A90 gui_manager_003E83B0;
extern u8 gui_corner_color_handlers[];
/* Sets the four corner colors of sprite element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 gui_sprite_set_corner_colours(s32 id, s32 color0, s32 color1, s32 color2, s32 color3) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2A90 *gui;

    result = 0;
    gui = &gui_manager_003E83B0;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_corner_colors_003E83B0)(gui_corner_color_handlers, type_id);
        if (handler != 0) {
            result = handler(element, color0, color1, color2, color3);
        }
    }
    return result;
}
/* localdecomp:end func_003E83B0 */

/* localdecomp:start func_003E84B8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_model_003E84B8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2B98;
extern S_003E2B98 gui_manager_003E84B8;
extern u8 gui_model_handlers[];
/* Sets the two model source words (+0x40, +0x44) of model element id, through the handler
   registered for its type. Returns the handler's result, or 0 if there is no such element or
   handler. */
s32 gui_model_set_model(s32 id, s32 class_data, s32 model) {
    s32 *manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2B98 *gui;

    result = 0;
    gui = &gui_manager_003E84B8;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_model_003E84B8)(gui_model_handlers, type_id);
        if (handler != 0) {
            result = handler(element, class_data, model);
        }
    }
    return result;
}
/* localdecomp:end func_003E84B8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E85A0);

/* localdecomp:start func_003E85A8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_f32x2_003E85A8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2C88;
extern S_003E2C88 gui_manager_003E85A8;
extern u8 gui_size_handlers[];
/* Sets the size (for text, the scale) of GUI element id, through the handler registered for its
   type. Returns the handler's result, or 0 if there is no such element or handler. */
s32 gui_element_set_size_by_id(s32 id, f32 width, f32 height) {
    s32 *manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E2C88 *gui;

    result = 0;
    gui = &gui_manager_003E85A8;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_f32x2_003E85A8)(gui_size_handlers, type_id);
        if (handler != 0) {
            result = handler(element, width, height);
        }
    }
    return result;
}
/* localdecomp:end func_003E85A8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8690);

/* localdecomp:start func_003E86B0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2D90;
extern S_3E2D90 gui_manager_003E86B0;
extern void *gui_manager_init();
extern void gui_manager_select_page();
/* Makes GUI context a current, initializing the manager first if needed. */
void gui_context_select(s32 index) {
    S_3E2D90 *manager;
    if (gui_manager_003E86B0.x4) manager = &gui_manager_003E86B0;
    else manager = gui_manager_init(&gui_manager_003E86B0);
    gui_manager_select_page(manager, index);
}
/* localdecomp:end func_003E86B0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E86F8);

/* localdecomp:start func_003E8700 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2DE0;
extern S_3E2DE0 gui_manager_003E8700;
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_set_root(s32, s32, s32);
/* Puts the element with the given id into the given root slot of the current context. Returns 0
   on failure. */
s32 gui_slot_assign(s32 slot, s32 id) {
    S_3E2DE0 *manager;
    s32 ok = 0;
    s32 context;
    if (gui_manager_003E8700.x4) manager = &gui_manager_003E8700;
    else manager = gui_manager_init(&gui_manager_003E8700);
    context = gui_manager_current_page(manager);
    if (context) ok = gui_page_set_root(context, slot, id);
    return ok;
}
/* localdecomp:end func_003E8700 */

/* localdecomp:start func_003E8780 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_3E2E60;
extern S_3E2E60 gui_manager_003E8780;
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_set_next_screen();
/* Queues the screen to follow the one currently running in the current context. Returns 1 if it
   was queued. */
s32 gui_screen_queue_next(s32 screen) {
    S_3E2E60 *manager;
    s32 ok = 0;
    s32 context;
    if (gui_manager_003E8780.x4) manager = &gui_manager_003E8780;
    else manager = gui_manager_init(&gui_manager_003E8780);
    context = gui_manager_current_page(manager);
    if (context) ok = gui_page_set_next_screen(context, screen);
    return ok;
}
/* localdecomp:end func_003E8780 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E87F0);

/* localdecomp:start func_003E87F8 */
extern s32 gui_page_queue_screen(s32, s32);
s32 *gui_manager_init_003E87F8(s32 *);                  /* extern */
s32 gui_manager_current_page_003E87F8(s32 *);                       /* extern */
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E2ED8;
extern S_001DA9B8_003E2ED8 gui_manager_003E87F8[];

/* Queues a screen in a free place of the current context. Returns the place's index, or -1. */
s32 gui_screen_open(s32 screen) {
    s32 *manager;
    s32 context;
    s32 place;

    place = -1;
    if (gui_manager_003E87F8->f4 != 0) {
        manager = gui_manager_003E87F8;
    } else {
        manager = gui_manager_init_003E87F8(gui_manager_003E87F8);
    }
    context = gui_manager_current_page_003E87F8(manager);
    if (context != 0) {
        place = gui_page_queue_screen(context, screen);
    }
    return place;
}
/* localdecomp:end func_003E87F8 */

/* localdecomp:start func_003E8868 */
typedef struct { s32 a; s32 b; } S_3E2F48;
extern S_3E2F48 gui_manager_003E8868[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_close_screen(void *, s32);
static inline S_3E2F48 *get_3E2F48(void) {
    S_3E2F48 *p = gui_manager_003E8868;
    if (p->b != 0) return p;
    return gui_manager_init();
}
/* Closes the screen in the given place of the current context. Returns 1 if it did. */
s32 gui_screen_close(s32 place) {
    s32 closed = 0;
    void *context = gui_manager_current_page(get_3E2F48());
    if (context != 0) closed = gui_page_close_screen(context, place);
    return closed;
}
/* localdecomp:end func_003E8868 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E88D8);

/* localdecomp:start func_003E88E0 */
s32 gui_page_screen(s32, s32);                        /* extern */
s32 *gui_manager_init_003E88E0(s32 *);                  /* extern */
s32 gui_manager_current_page_003E88E0(s32 *);                       /* extern */
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E2FC0;
extern S_001DA9B8_003E2FC0 gui_manager_003E88E0[];

/* Writes the screen running in the given place of the current context to *screen_out. Returns 0
   only when there is no context. */
s32 gui_screen_get(s32 place, s32 *screen_out) {
    s32 *manager;
    s32 context;
    s32 ok;

    ok = 0;
    if (gui_manager_003E88E0->f4 != 0) {
        manager = gui_manager_003E88E0;
    } else {
        manager = gui_manager_init_003E88E0(gui_manager_003E88E0);
    }
    context = gui_manager_current_page_003E88E0(manager);
    if (context != 0) {
        ok = 1;
        *screen_out = gui_page_screen(context, place);
    }
    return ok;
}
/* localdecomp:end func_003E88E0 */

/* localdecomp:start func_003E8960 */
typedef struct { s32 a; s32 b; } S_3E3040;
extern S_3E3040 gui_manager_003E8960[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern void gui_page_release_root(void *, s32);
/* Releases the given root slot of the current context. Returns 1 if there is a context. */
s32 gui_slot_release_current_page(s32 slot) {
    S_3E3040 *manager = gui_manager_003E8960;
    void *context;
    s32 ok = 0;
    { S_3E3040 *ready; if (manager->b != 0) ready = manager; else ready = gui_manager_init(); context = gui_manager_current_page(ready); }
    if (context) { gui_page_release_root(context, slot); ok = 1; }
    return ok;
}
/* localdecomp:end func_003E8960 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E89D0);

/* localdecomp:start func_003E89E8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_handlers_find_value_003E89E8[];
extern s32 D_001D9668;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E30C8;
extern S_003E30C8 gui_manager_003E89E8;
extern u8 gui_add_child_handlers[];
/* Adds element child_id to container element id, through the handler registered for its type.
   Returns the handler's result, or 0 if there is no such element or handler. */
s32 gui_container_add(s32 id, s32 child_id) {
    s32 *manager;
    s32 (*handler)(void *, s32);
    s32 result;
    s32 type_id;
    void *element;
    S_003E30C8 *gui;

    result = 0;
    gui = &gui_manager_003E89E8;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9668) == 0)) {
        element = 0;
    }
    if (element != 0) {
        type_id = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_handlers_find_value_003E89E8)(gui_add_child_handlers, type_id);
        if (handler != 0) {
            result = handler(element, child_id);
        } else {
            result = 0;
        }
    }
    return result;
}
/* localdecomp:end func_003E89E8 */

/* localdecomp:start func_003E8AC8 */
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_sprite_type_id;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E31A8;
extern S_003E31A8 gui_manager_003E8AC8;
/* Stores value at +0x50 of sprite element id. Returns 1 if the sprite exists. */
s32 gui_sprite_set_image_loader_by_id(s32 id, s32 value) {
    s32 *manager;
    s32 ok;
    void *found;
    void *sprite;
    S_003E31A8 *gui;

    ok = 0;
    gui = &gui_manager_003E8AC8;
    if (gui->f4 != 0) {
        manager = (s32 *)gui;
    } else {
        manager = (s32 *)gui_manager_init(gui);
    }
    found = (void *)gui_page_find_element(gui_manager_current_page(manager), id);
    sprite = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_sprite_type_id) != 0) ? found : 0;
    if (sprite != 0) {
        *(s32 *)((u8 *)sprite + 0x50) = value;
        ok = 1;
    }
    return ok;
}
/* localdecomp:end func_003E8AC8 */

/* localdecomp:start func_003E8B70 */
void *gui_page_find_element_003E8B70(s32, s32);                      /* extern */
s32 *gui_manager_init_003E8B70(s32 *);                  /* extern */
s32 gui_manager_current_page_003E8B70(s32 *);                       /* extern */
s32 gui_element_set_flags_by_id(s32, s32, s32);
void image_widget_set_fade_frames(void *, s32);
extern s32 gui_sprite_type_id;
typedef struct { u8 pad0[0x4]; s32 f4; } S_001DA9B8_003E3250;
extern S_001DA9B8_003E3250 gui_manager_003E8B70[];

/* For sprite element id, sets or clears flag 0x8000 from on and stores value (0 becomes 1) in
   its byte at +0x4C. Returns 1 if the sprite exists. */
s32 gui_sprite_set_fade_frames_by_id(s32 id, s32 on, s32 value) {
    s32 *manager;
    s32 ok;
    void *sprite;

    ok = 0;
    if (gui_manager_003E8B70->f4 != 0) {
        manager = gui_manager_003E8B70;
    } else {
        manager = gui_manager_init_003E8B70(gui_manager_003E8B70);
    }
    sprite = gui_page_find_element_003E8B70(gui_manager_current_page_003E8B70(manager), id);
    if ((sprite == 0) || ((*(s32 (**)(void *, s32))((u8 *)((*(void **)((u8 *)(sprite) + 8))) + 0x10))(sprite, gui_sprite_type_id) == 0)) {
        sprite = 0;
    }
    if (sprite != 0) {
        ok = 1;
        gui_element_set_flags_by_id(id, 0x8000, on);
        image_widget_set_fade_frames(sprite, value);
    }
    return ok;
}
/* localdecomp:end func_003E8B70 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8C40);

/* localdecomp:start func_003E8C50 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E3330;
extern S_003E3330 gui_manager_003E8C50[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_text_type_id;
extern void text_widget_set_fit(void *p, f32, f32);
/* Sets the width limit and the minimum scale used to shrink the text of text element id to fit.
   Returns 1 if the element exists. */
s32 gui_text_set_fit(s32 id, f32 max_width, f32 min_scale) {
    S_003E3330 *gui;
    S_003E3330 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = gui_manager_003E8C50;
    if (manager->x4) gui = manager;
    else gui = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_text_type_id) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        text_widget_set_fit(element, max_width, min_scale);
    }
    return ok;
}
/* localdecomp:end func_003E8C50 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E8D08);

/* localdecomp:start func_003E8D10 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E33F0;
extern S_003E33F0 gui_manager_003E8D10[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_text_type_id;
extern void text_widget_set_flag(u8 *p, u8, s32);
/* Turns shrink-to-fit on or off for text element id. Returns 1 if the element exists. */
s32 gui_text_set_shrink_to_fit_by_id(s32 id, s32 on) {
    S_003E33F0 *gui;
    S_003E33F0 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = gui_manager_003E8D10;
    if (manager->x4) gui = manager;
    else gui = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_text_type_id) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        text_widget_set_flag(element, 1, on);
    }
    return ok;
}
/* localdecomp:end func_003E8D10 */

/* localdecomp:start func_003E8DC0 */
s32 gui_container_add(s32, s32);
/* Adds two elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 gui_container_add_two(s32 container_id, s32 child1, s32 child2) {
    s32 x = gui_container_add(container_id, child1) != 0;
    s32 y = gui_container_add(container_id, child2) != 0;
    return x & y;
}
/* localdecomp:end func_003E8DC0 */

/* localdecomp:start func_003E8E10 */
extern s32 gui_container_add();
/* Adds four elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 gui_container_add_four(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4) {
    s32 ok;
    s32 added;
    ok = gui_container_add(container_id, child1) != 0;
    added = gui_container_add(container_id, child2) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child3) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child4) != 0;
    return ok & added;
}
/* localdecomp:end func_003E8E10 */

/* localdecomp:start func_003E8EA0 */
extern s32 gui_container_add();
/* Adds five elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 gui_container_add_five(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4, s32 child5) {
    s32 ok;
    s32 added;
    ok = gui_container_add(container_id, child1) != 0;
    added = gui_container_add(container_id, child2) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child3) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child4) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child5) != 0;
    return ok & added;
}
/* localdecomp:end func_003E8EA0 */

/* localdecomp:start func_003E8F50 */
extern s32 gui_container_add();
/* Adds six elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 gui_container_add_six(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4, s32 child5, s32 child6) {
    s32 ok;
    s32 added;
    ok = gui_container_add(container_id, child1) != 0;
    added = gui_container_add(container_id, child2) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child3) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child4) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child5) != 0;
    ok = ok & added;
    added = gui_container_add(container_id, child6) != 0;
    return ok & added;
}
/* localdecomp:end func_003E8F50 */

/* localdecomp:start func_003E9020 */
extern s32 gui_container_add(s32, s32);
/* Adds seven elements to a container. Every add is attempted; returns 1 only if all succeeded. */
s32 gui_container_add_seven(s32 container_id, s32 child1, s32 child2, s32 child3, s32 child4, s32 child5, s32 child6, s32 child7) {
    s32 ok;
    s32 added;
    ok = gui_container_add(container_id, child1) != 0;
    added = gui_container_add(container_id, child2) != 0; ok = ok & added;
    added = gui_container_add(container_id, child3) != 0; ok = ok & added;
    added = gui_container_add(container_id, child4) != 0; ok = ok & added;
    added = gui_container_add(container_id, child5) != 0; ok = ok & added;
    added = gui_container_add(container_id, child6) != 0; ok = ok & added;
    added = gui_container_add(container_id, child7) != 0; ok = ok & added;
    return ok;
}
/* localdecomp:end func_003E9020 */

/* localdecomp:start func_003E9110 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E37F0;
extern S_003E37F0 gui_manager_003E9110[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_container_type_id;
extern void container_widget_set_flag(void *p, s32, s32);
/* Sets or clears the bits in mask in the flag byte of container element id (set when on is
   non-zero). Returns 1 if the container exists. */
s32 gui_container_set_flags_by_id(s32 id, s32 mask, s32 on) {
    S_003E37F0 *gui;
    S_003E37F0 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = gui_manager_003E9110;
    if (manager->x4) gui = manager;
    else gui = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_container_type_id) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        container_widget_set_flag(element, mask, on);
    }
    return ok;
}
/* localdecomp:end func_003E9110 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E91C8);

/* localdecomp:start func_003E91D0 */
extern s32 gui_container_set_flags_by_id(s32 arg0, s32 arg1, s32 arg2);
 
/* Turns flag 1 of a container on or off, which probably clips its children to its rectangle. */
void gui_container_set_clip(void *id, s32 on) {
    gui_container_set_flags_by_id(id, 1, on);
}
/* localdecomp:end func_003E91D0 */

/* localdecomp:start func_003E91F0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E38D0;
extern S_003E38D0 gui_manager_003E91F0[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_text_box_type_id;
extern s32 text_box_widget_set_alignment(u8 *arg0, s32, s32);
/* Sets the two options of text box id (each 0 or 1). Returns 1 if the element exists; the
   handler's own result is ignored. */
s32 gui_text_box_set_alignment(s32 id, s32 option1, s32 option2) {
    S_003E38D0 *gui;
    S_003E38D0 *manager;
    void *found;
    void *element;
    s32 ok = 0;
    manager = gui_manager_003E91F0;
    if (manager->x4) gui = manager;
    else gui = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_text_box_type_id) != 0) ? found : 0;
    if (element != 0) {
        ok = 1;
        text_box_widget_set_alignment(element, option1, option2);
    }
    return ok;
}
/* localdecomp:end func_003E91F0 */

/* localdecomp:start func_003E92A8 */
extern s32 gui_create_model();
extern s32 func_00392DF8();
extern s32 gui_model_set_model(s32, s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_model_set_frame_by_id(s32, f32);
/* Creates a model element with the given model, color, position, size and animation frame.
   Returns 1 only if creation and every setting succeeded. */
s32 gui_model_create(s32 id, s32 model, s32 color, f32 x, f32 y, f32 width, f32 height, f32 frame) {
    s32 created = gui_create_model(id);
    s32 success = gui_model_set_model(id, func_00392DF8(), model) != 0;
    s32 step;
    if (!created) success = 0;
    step = gui_element_set_colour_by_id(id, color) != 0;
    success = success & step;
    step = gui_element_set_size_by_id(id, width, height) != 0;
    success = success & step;
    step = gui_element_set_position_by_id(id, x, y) != 0;
    success = success & step;
    step = gui_model_set_frame_by_id(id, frame) != 0;
    return success & step;
}
/* localdecomp:end func_003E92A8 */

/* localdecomp:start func_003E93A0 */
extern s32 gui_create_text();
extern s32 gui_element_set_text_by_id(s32, s32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_position_by_id(s32, f32, f32);
/* Creates a text element with the given string, color, position and scale. Returns 1 only if
   everything succeeded. */
s32 gui_text_create(s32 id, s32 text, s32 color, f32 x, f32 y, f32 width, f32 height) {
    s32 created = gui_create_text(id);
    s32 success = gui_element_set_text_by_id(id, text) != 0;
    s32 step;
    if (!created) success = 0;
    step = gui_element_set_colour_by_id(id, color) != 0;
    success = success & step;
    step = gui_element_set_size_by_id(id, width, height) != 0;
    success = success & step;
    step = gui_element_set_position_by_id(id, x, y) != 0;
    return success & step;
}
/* localdecomp:end func_003E93A0 */

/* localdecomp:start func_003E9470 */
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_shadow_offset_by_id(s32, f32, f32);
/* Creates a text element as `gui_text_create` does, then sets its drop shadow offset (shadow_x,
   shadow_y) and turns the shadow on. The result covers the offset and shadow flag but only
   forces 0 when the text itself failed. */
s32 gui_text_create_shadowed(s32 id, s32 text, s32 color, f32 x, f32 y, f32 width, f32 height, f32 shadow_x, f32 shadow_y) {
    s32 success;
    s32 step;
    s32 created;
    created = gui_text_create(id, text, color, x, y, width, height);
    success = gui_element_set_shadow_offset_by_id(id, shadow_x, shadow_y) != 0;
    if (created == 0) success = 0;
    step = ((s32 (*)(s32, s32, s32))gui_element_set_flags_by_id)(id, 0x40, 1) != 0;
    return success & step;
}
/* localdecomp:end func_003E9470 */

/* localdecomp:start func_003E94F0 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E3BD0;
extern S_003E3BD0 gui_manager_003E94F0[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_page_find_element();
extern s32 gui_create_sprite(s32);
extern s32 gui_sprite_type_id;
/* Creates a sprite element with the given color, image, position and size and clears its
   halfword at +0x4A. Returns 1 only if everything succeeded. */
s32 gui_sprite_create(s32 id, s32 color, s32 image, f32 x, f32 y, f32 width, f32 height) {
    S_003E3BD0 *manager;
    S_003E3BD0 *gui;
    void *found;
    void *element;
    s32 success;
    s32 step;
    success = gui_create_sprite(id);
    step = gui_element_set_position_by_id(id, x, y) != 0;
    if (!success) step = 0;
    success = step;
    step = gui_element_set_colour_by_id(id, color) != 0;
    success = success & step;
    step = gui_element_set_size_by_id(id, width, height) != 0;
    success = success & step;
    step = gui_sprite_set_sprite_by_id(id, image) != 0;
    success = success & step;
    manager = gui_manager_003E94F0;
    if (manager->x4) gui = manager;
    else gui = gui_manager_init(manager);
    found = (void *)gui_page_find_element(gui_manager_current_page(gui), id);
    element = (found != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)found + 8)) + 0x10))(found, gui_sprite_type_id) != 0) ? found : 0;
    *(s16 *)((u8 *)element + 0x4A) = 0;
    return success;
}
/* localdecomp:end func_003E94F0 */

/* localdecomp:start func_003E9628 */
extern s32 gui_outline_add();
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_outline_set_thickness(s32, f32, f32);
/* Creates a frame element with the given color, position, size and bar thickness. Returns 1 only
   if everything succeeded. */
s32 gui_outline_create(s32 id, s32 color, f32 x, f32 y, f32 width, f32 height, f32 bar_width, f32 bar_height) {
    s32 created = gui_outline_add(id);
    s32 success = gui_element_set_position_by_id(id, x, y) != 0;
    s32 step;
    if (!created) success = 0;
    step = gui_element_set_colour_by_id(id, color) != 0;
    success = success & step;
    step = gui_element_set_size_by_id(id, width, height) != 0;
    success = success & step;
    step = gui_outline_set_thickness(id, bar_width, bar_height) != 0;
    return success & step;
}
/* localdecomp:end func_003E9628 */

/* localdecomp:start func_003E9710 */
extern s32 gui_text_box_add();
extern s32 gui_element_set_position_by_id(s32, f32, f32);
extern s32 gui_element_set_colour_by_id(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern s32 gui_element_set_text_by_id(s32, s32);
extern s32 gui_text_box_set_scale_by_id(s32, f32);
/* Creates a text box element with the given string, color, position, size and +0x28 value.
   Returns 1 only if everything succeeded. */
s32 gui_text_box_create(s32 id, s32 text, s32 color, f32 x, f32 y, f32 width, f32 height, f32 value) {
    s32 created = gui_text_box_add(id);
    s32 success = gui_element_set_position_by_id(id, x, y) != 0;
    s32 step;
    if (!created) success = 0;
    step = gui_element_set_colour_by_id(id, color) != 0;
    success = success & step;
    step = gui_element_set_size_by_id(id, width, height) != 0;
    success = success & step;
    step = gui_element_set_text_by_id(id, text) != 0;
    success = success & step;
    step = gui_text_box_set_scale_by_id(id, value) != 0;
    return success & step;
}
/* localdecomp:end func_003E9710 */

/* localdecomp:start func_003E9808 */
extern void gui_container_create();
 
/* Creates a container element; the id passes straight through in the argument register. */
void gui_container_create_by_id(void) {
    gui_container_create();
}
/* localdecomp:end func_003E9808 */

extern u8 gui_handlers_registered;
extern s32 gui_container_type_id;
extern s32 gui_outline_type_id;
extern s32 gui_sprite_type_id;
extern s32 gui_text_type_id;
extern s32 gui_text_box_type_id;
extern s32 gui_model_type_id;
extern s32 gui_scroll_handlers[2];
extern s32 gui_text_scale_handlers_003E9828[2];
extern s32 gui_line_height_handlers[2];
extern s32 gui_scroll_restart_handlers[2];
extern s32 gui_thickness_handlers[2];
extern s32 gui_font_handlers_003E9828[2];
extern u8 gui_position_handlers[];
extern u8 gui_get_position_handlers[];
extern u8 gui_size_handlers[];
extern u8 gui_text_handlers[];
extern u8 gui_cursor_text_handlers[];
extern u8 gui_color_handlers[];
extern u8 gui_shadow_offset_handlers[];
extern u8 gui_get_line_height_handlers[];
extern u8 gui_get_cursor_position_handlers[];
extern u8 gui_image_handlers[];
extern u8 gui_add_child_handlers[];
extern u8 gui_remove_all_handlers[];
extern u8 gui_child_area_handlers[];
extern u8 gui_model_handlers[];
extern u8 gui_model_frame_handlers[];
extern u8 gui_flags_handlers[];
extern u8 gui_get_flag_handlers[];
extern u8 gui_alignment_handlers[];
extern u8 gui_get_alignment_handlers[];
extern u8 gui_get_bounds_handlers[];
extern u8 gui_corner_color_handlers[];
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
/* localdecomp:start func_003E9828 */
/* declarations are above the marker in 3E7758.c; the assembler reaches these through lui (not $gp) */
__asm__(".extern D_001D9700, 32");
__asm__(".extern D_001D9730, 32");
__asm__(".extern D_001D9760, 32");
__asm__(".extern D_001D9790, 32");
__asm__(".extern D_001D97C0, 32");
__asm__(".extern D_001D97F0, 32");
__asm__(".extern D_001DA948, 32");
__asm__(".extern D_001DA968_003E9828, 32");
__asm__(".extern D_001DA988, 32");
__asm__(".extern D_001DA9A8, 32");
__asm__(".extern D_001DA9C8, 32");
__asm__(".extern D_001DA9E8_003E9828, 32");

/* On the first call registers, for each property setter, the handler of every element type that
   supports it. Always returns 1. */
s32 gui_handlers_register(void) {
    if (gui_handlers_registered == 0) {
        gui_handlers_registered = 1;
        gui_handlers_add_f32x2(gui_position_handlers, gui_text_type_id, gui_text_set_position_front);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_text_type_id, gui_text_get_position_front);
        gui_handlers_add_set_text_front(gui_text_handlers, gui_text_type_id, gui_text_set_text);
        gui_handlers_add_f32x2(gui_size_handlers, gui_text_type_id, gui_text_set_size_front);
        gui_handlers_add_value_front(gui_color_handlers, gui_text_type_id, gui_text_set_colour);
        gui_handlers_add_s32x2_front(gui_flags_handlers, gui_text_type_id, gui_text_set_flags_front);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_text_type_id, gui_text_get_flag_front);
        gui_handlers_add_s32x2_front(gui_alignment_handlers, gui_text_type_id, gui_text_set_alignment_front);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_text_type_id, gui_text_get_alignment_front);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_text_type_id, gui_text_set_shadow_offset_front);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_text_type_id, front_gui_text_get_edges_handler);
        gui_small_handlers_add_value_front(gui_font_handlers_003E9828, gui_text_type_id, gui_text_set_font);
        gui_handlers_add_f32x2(gui_position_handlers, gui_text_box_type_id, gui_text_box_set_position);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_text_box_type_id, gui_text_box_get_position);
        gui_handlers_add_set_text_front(gui_text_handlers, gui_text_box_type_id, gui_text_box_set_text);
        gui_handlers_add_s32_s16_s16_s32(gui_cursor_text_handlers, gui_text_box_type_id, gui_text_box_set_cursor_text_handler);
        gui_handlers_add_f32x2(gui_size_handlers, gui_text_box_type_id, gui_text_box_set_size);
        gui_handlers_add_value_front(gui_color_handlers, gui_text_box_type_id, gui_text_box_set_colour);
        gui_handlers_add_s32x2_front(gui_flags_handlers, gui_text_box_type_id, gui_text_box_set_flags);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_text_box_type_id, gui_text_box_get_flag);
        gui_handlers_add_s32x2_front(gui_alignment_handlers, gui_text_box_type_id, gui_text_box_set_element_alignment);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_text_box_type_id, gui_text_box_get_element_alignment);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_text_box_type_id, gui_text_box_set_shadow_offset);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_text_box_type_id, gui_text_box_get_bounds);
        gui_small_handlers_add_set_scroll_offset(gui_scroll_handlers, gui_text_box_type_id, gui_textbox_set_scroll_offset_handler);
        gui_small_handlers_add_set_float(gui_text_scale_handlers_003E9828, gui_text_box_type_id, gui_textbox_set_text_scale_handler);
        gui_small_handlers_add_set_float(gui_line_height_handlers, gui_text_box_type_id, gui_textbox_set_line_spacing_handler);
        gui_small_handlers_add_set_scroll_offset(gui_scroll_restart_handlers, gui_text_box_type_id, gui_textbox_set_scroll_offset_2_handler);
        gui_handlers_add_get_line_spacing(gui_get_line_height_handlers, gui_text_box_type_id, gui_textbox_get_line_spacing_handler);
        gui_handlers_add_get_pair_front(gui_get_cursor_position_handlers, gui_text_box_type_id, gui_textbox_get_end_position_handler);
        gui_small_handlers_add_value_front(gui_font_handlers_003E9828, gui_text_box_type_id, gui_text_box_set_font);
        gui_handlers_add_f32x2(gui_position_handlers, gui_sprite_type_id, gui_sprite_set_position_handler);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_sprite_type_id, gui_sprite_get_position_handler);
        gui_handlers_add_f32x2(gui_size_handlers, gui_sprite_type_id, gui_sprite_set_size_handler);
        gui_handlers_add_value_front(gui_color_handlers, gui_sprite_type_id, gui_sprite_set_colour);
        gui_handlers_add_value_front(gui_image_handlers, gui_sprite_type_id, gui_sprite_set_sprite);
        gui_handlers_add_s32x2_front(gui_flags_handlers, gui_sprite_type_id, gui_sprite_set_flags_handler);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_sprite_type_id, gui_sprite_get_flag_handler);
        gui_handlers_add_s32x2_front(gui_alignment_handlers, gui_sprite_type_id, gui_sprite_set_alignment_handler);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_sprite_type_id, gui_sprite_get_alignment_handler);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_sprite_type_id, gui_sprite_set_shadow_offset_handler);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_sprite_type_id, front_gui_sprite_get_edges_handler);
        gui_handlers_add_corner_colors_front(gui_corner_color_handlers, gui_sprite_type_id, gui_sprite_set_corner_colors_handler);
        gui_handlers_add_f32_front(gui_rotation_handlers, gui_sprite_type_id, gui_sprite_set_rotation);
        gui_handlers_add_f32x2(gui_position_handlers, gui_outline_type_id, gui_outline_set_position);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_outline_type_id, gui_outline_get_position);
        gui_handlers_add_f32x2(gui_size_handlers, gui_outline_type_id, gui_outline_set_size);
        gui_handlers_add_value_front(gui_color_handlers, gui_outline_type_id, gui_outline_set_color);
        gui_handlers_add_s32x2_front(gui_flags_handlers, gui_outline_type_id, gui_outline_set_flags);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_outline_type_id, gui_outline_get_flag);
        gui_handlers_add_s32x2_front(gui_alignment_handlers, gui_outline_type_id, gui_outline_set_alignment);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_outline_type_id, gui_outline_get_alignment);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_outline_type_id, gui_outline_set_shadow_offset);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_outline_type_id, gui_outline_get_bounds);
        gui_small_handlers_add_set_scroll_offset(gui_thickness_handlers, gui_outline_type_id, gui_frame_set_thickness_front);
        gui_handlers_add_f32x2(gui_position_handlers, gui_model_type_id, gui_model_set_position);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_model_type_id, gui_model_get_position);
        gui_handlers_add_f32x2(gui_size_handlers, gui_model_type_id, gui_model_set_size);
        gui_handlers_add_value_front(gui_color_handlers, gui_model_type_id, gui_model_set_colour);
        gui_handlers_add_model_front(gui_model_handlers, gui_model_type_id, gui_model_set_source);
        gui_handlers_add_s32x2_front(gui_flags_handlers, gui_model_type_id, gui_model_set_flags);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_model_type_id, gui_model_get_flag);
        gui_handlers_add_s32x2_front(gui_alignment_handlers, gui_model_type_id, gui_model_set_alignment);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_model_type_id, gui_model_get_alignment);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_model_type_id, gui_model_set_shadow_offset);
        gui_handlers_add_f32_front(gui_model_frame_handlers, gui_model_type_id, gui_model_set_anim_frame);
        gui_handlers_add_get_bounds_front(gui_get_bounds_handlers, gui_model_type_id, gui_model_get_bounds);
        gui_handlers_add_set_child_area(gui_child_area_handlers, gui_container_type_id, gui_container_set_child_area);
        gui_handlers_add_value_front(gui_add_child_handlers, gui_container_type_id, gui_container_add_child);
        gui_handlers_add_release_children(gui_remove_all_handlers, gui_container_type_id, gui_container_release_children_handler);
        gui_handlers_add_s32x2_front(gui_flags_handlers, gui_container_type_id, gui_container_set_flags_handler);
        gui_handlers_add_get_flag_front(gui_get_flag_handlers, gui_container_type_id, gui_container_get_flag_handler);
        gui_handlers_add_s32x2_front(gui_alignment_handlers, gui_container_type_id, gui_container_set_alignment_handler);
        gui_handlers_add_get_alignment_front(gui_get_alignment_handlers, gui_container_type_id, gui_container_get_alignment_handler);
        gui_handlers_add_f32x2(gui_shadow_offset_handlers, gui_container_type_id, gui_container_set_shadow_offset_handler);
        gui_handlers_add_f32x2(gui_position_handlers, gui_container_type_id, gui_container_set_position);
        gui_handlers_add_get_pair_front(gui_get_position_handlers, gui_container_type_id, gui_container_get_position_handler);
        gui_handlers_add_f32x2(gui_size_handlers, gui_container_type_id, gui_container_set_size_handler);
    }
    return 1;
}
/* localdecomp:end func_003E9828 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EA0A8);

/* localdecomp:start func_003EA0B0 */
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
extern u8 gui_handlers_removed_f32x2;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA0B0 */

/* localdecomp:start func_003EA130 */
extern u8 gui_handlers_removed_get_pair;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA130 */

/* localdecomp:start func_003EA1B0 */
typedef struct { u32 key; void *val; } GuiSmallHandlerEntry;
typedef struct { s32 f0; s32 n; GuiSmallHandlerEntry e[3]; } GuiSmallHandlerTable;
extern u8 gui_handlers_removed_small_f32x2;
/* Returns the handler stored for element type id key in a 3-entry open-addressed table, or 0 if
   there is none. */
void *gui_small_handlers_find_f32x2(GuiSmallHandlerTable *table, u32 type_id) {
    s32 probe_offset;
    s32 size;
    void *removed;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    size = 3;
    removed = &gui_handlers_removed_small_f32x2;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % size) + probe_offset) % size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != removed) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003EA1B0 */

/* localdecomp:start func_003EA238 */
typedef struct { u32 key; void *val; } HE_003E4918;
typedef struct { s32 f0; s32 n; HE_003E4918 e[3]; } HT_003E4918;
extern u8 gui_handlers_removed_small_f32;
/* Returns the handler stored for element type id key in a 3-entry open-addressed table, or 0 if
   there is none. */
void *gui_small_handlers_find_f32(HT_003E4918 *table, u32 type_id) {
    s32 probe_offset;
    s32 size;
    void *removed;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    size = 3;
    removed = &gui_handlers_removed_small_f32;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % size) + probe_offset) % size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != removed) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003EA238 */

/* localdecomp:start func_003EA2C0 */
extern u8 gui_handlers_removed_f32;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA2C0 */

/* localdecomp:start func_003EA340 */
extern u8 gui_handlers_removed_s32x2;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA340 */

/* localdecomp:start func_003EA3C0 */
extern u8 gui_handlers_removed_get_flag;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA3C0 */

/* localdecomp:start func_003EA440 */
extern u8 gui_handlers_removed_get_alignment;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA440 */

/* localdecomp:start func_003EA4C0 */
extern u8 gui_handlers_removed_get_bounds;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA4C0 */

/* localdecomp:start func_003EA540 */
extern u8 gui_handlers_removed_set_text;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA540 */

/* localdecomp:start func_003EA5C0 */
extern u8 gui_handlers_removed_s32_s16_s16_s32;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA5C0 */

/* localdecomp:start func_003EA640 */
extern u8 gui_handlers_removed_value;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA640 */

/* localdecomp:start func_003EA6C0 */
typedef struct { u32 key; void *val; } HE_003E4DA0;
typedef struct { s32 f0; s32 n; HE_003E4DA0 e[3]; } HT_003E4DA0;
extern u8 gui_handlers_removed_small_value;
/* Returns the handler stored for element type id key in a 3-entry open-addressed table, or 0 if
   there is none. */
void *gui_small_handlers_find_value(HT_003E4DA0 *table, u32 type_id) {
    s32 probe_offset;
    s32 size;
    void *removed;
    s32 i;
    s32 slot;
    void * handler;
    s32 next_offset;
    i = 0;
    size = 3;
    removed = &gui_handlers_removed_small_value;
    probe_offset = 0;
    for (; i < 3; i++) {
        slot = ((type_id % size) + probe_offset) % size;
        handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != removed) return handler;
        next_offset = probe_offset + 1;
        probe_offset = (type_id & 1) + next_offset;
    }
    return 0;
}
/* localdecomp:end func_003EA6C0 */

/* localdecomp:start func_003EA748 */
extern u8 gui_handlers_removed_corner_colors;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA748 */

/* localdecomp:start func_003EA7C8 */
extern u8 gui_handlers_removed_model;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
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
/* localdecomp:end func_003EA7C8 */

/* localdecomp:start func_003EA848 */
extern u8 gui_handlers_removed_f32x4;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *gui_handlers_find_child_area(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_f32x4) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA848 */

/* localdecomp:start func_003EA8C8 */
extern u8 gui_handlers_removed_get_value;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *gui_handlers_find_get_value(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_get_value) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA8C8 */

/* localdecomp:start func_003EA948 */
extern u8 gui_handlers_removed_no_args;
/* Returns the handler stored for element type id key in a 8-entry open-addressed table, or 0 if
   there is none. */
void *gui_handlers_find_no_args(HT_8 *table, u32 type_id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *handler = table->e[slot].val;
        if (handler == 0) return 0;
        if (table->e[slot].key == type_id && handler != &gui_handlers_removed_no_args) return handler;
    }
    return 0;
}
/* localdecomp:end func_003EA948 */

/* localdecomp:start func_003EA9C8 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E50A8;
extern S_003E50A8 gui_manager_003EA9C8[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern s32 gui_page_add_element();
extern void *frame_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
/* Creates a frame element (0x3C bytes, from GUI heap 1) and adds it to the current context under
   the given id. Does nothing if the id is taken; frees the element again if it cannot be added.
   Returns 1 on success. */
s32 gui_outline_add(s32 id) {
    S_003E50A8 *p;
    S_003E50A8 *q;
    s32 created = 0;
    s32 context;
    s32 memory;
    s32 element;
    s32 bytes;
    s32 heap;
    s32 heap_for_alloc;
    q = gui_manager_003EA9C8;
    if (!q->x4) q = gui_manager_init();
    context = gui_manager_current_page(q);
    gui_heap_alloc_size_set(0x3C);
    bytes = gui_heap_alloc_size_get();
    if (context != 0) {
        if (gui_page_has_element(context, id) == 0) {
            p = gui_manager_003EA9C8;
            if (p->x4) q = p;
            else q = gui_manager_init(p);
            heap_for_alloc = gui_manager_pool(q, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap_for_alloc + 8))(heap_for_alloc, bytes);
            if (memory != 0) {
                element = (s32)frame_widget_construct(operator_new_placement(0x3C, memory));
                created = gui_page_add_element(context, element, id) != 0;
                if (created == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = gui_manager_003EA9C8;
                    if (p->x4) q = p;
                    else q = gui_manager_init(p);
                    heap = gui_manager_pool(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)heap + 0xC))(heap, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003EA9C8 */

/* localdecomp:start func_003EAB30 */
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E5210;
extern S_003E5210 gui_manager_003EAB30[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern s32 gui_page_add_element();
extern void *text_box_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
/* Creates a text box element (0x38 bytes, from GUI heap 1) and adds it to the current context
   under the given id. Does nothing if the id is taken; frees the element again if it cannot be
   added. Returns 1 on success. */
s32 gui_text_box_add(s32 id) {
    S_003E5210 *p;
    S_003E5210 *q;
    s32 created = 0;
    s32 context;
    s32 memory;
    s32 element;
    s32 bytes;
    s32 heap;
    s32 heap_for_alloc;
    q = gui_manager_003EAB30;
    if (!q->x4) q = gui_manager_init();
    context = gui_manager_current_page(q);
    gui_heap_alloc_size_set(0x38);
    bytes = gui_heap_alloc_size_get();
    if (context != 0) {
        if (gui_page_has_element(context, id) == 0) {
            p = gui_manager_003EAB30;
            if (p->x4) q = p;
            else q = gui_manager_init(p);
            heap_for_alloc = gui_manager_pool(q, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap_for_alloc + 8))(heap_for_alloc, bytes);
            if (memory != 0) {
                element = (s32)text_box_widget_construct(operator_new_placement(0x38, memory));
                created = gui_page_add_element(context, element, id) != 0;
                if (created == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = gui_manager_003EAB30;
                    if (p->x4) q = p;
                    else q = gui_manager_init(p);
                    heap = gui_manager_pool(q, 1);
                    (*(s32 (**)(s32, s32))(*(s32 *)heap + 0xC))(heap, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003EAB30 */
