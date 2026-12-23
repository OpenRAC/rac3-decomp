#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/gui_set_screen_size.h"

typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E23C0;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E2118;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003E21F8;
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } S_003E24B0;

/* localdecomp:start func_L01_00516438 */
extern f32 gui_screen_width_l01;
extern f32 gui_screen_height_l01;
extern void gui_screen_update_scale_front(void);
/* Stores two floats, probably the screen width and height, and recomputes the GUI's scale
   factors. */
void gui_set_screen_size(f32 width, f32 height) {
    gui_screen_width_l01 = width;
    gui_screen_height_l01 = height;
    gui_screen_update_scale_front();
}
/* localdecomp:end func_L01_00516438 */

/* localdecomp:start func_L01_00516458 */
extern s32 gui_alloc_size_l01_00516458;

/* Sets the word at `gui_alloc_size_l01`. */
void gui_alloc_size_set(s32 value) {
    gui_alloc_size_l01_00516458 = value;
}
/* localdecomp:end func_L01_00516458 */

/* localdecomp:start func_L01_00516460 */
extern s32 gui_alloc_size_l01_00516460;
/* Returns the word at `gui_alloc_size_l01`. */
s32 gui_alloc_size_get(void) {
    return gui_alloc_size_l01_00516460;
}
/* localdecomp:end func_L01_00516460 */

/* localdecomp:start func_L01_00516468 */
/* Does nothing. */
void func_L01_00516468(void) {

}
/* localdecomp:end func_L01_00516468 */

/* localdecomp:start func_L01_00516470 */
extern s32 gui_element_set_position(s32, f32, f32);

extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_l01_handlers_find_f32x2[];
extern s32 gui_element_type_id_l01;
extern GuiManager gui_manager_l01;
extern u8 gui_set_position_handlers[];
/* Sets a GUI element's position (screen fractions) through its type's handler. Returns the
   handler's result, 0 without element or handler. */
s32 gui_element_set_position(s32 element_id, f32 x, f32 y) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 element_type;
    void *element;
    GuiManager *manager;

    result = 0;
    manager = &gui_manager_l01;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_f32x2)(gui_set_position_handlers, element_type);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516470 */

/* localdecomp:start func_L01_00516558 */
extern GuiManager gui_manager_l01;
extern s32 gui_element_get_position(s32, s32, s32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;

extern u8 gui_l01_handlers_find_get_pair[];
extern u8 gui_get_position_handlers_l01[];
/* Finds a GUI element by id and passes two words to its type's handler from the table
   `gui_get_position_handlers_l01`. Returns the handler's result, 0 without element or handler. */
s32 gui_element_get_position(s32 element_id, s32 value0, s32 value1) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_get_pair)(gui_get_position_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516558 */

/* localdecomp:start func_L01_00516640 */
extern s32 func_L01_00515E00(void *);
extern s32 func_L01_00515340();
extern void *func_L01_00515BD0();
extern void *gui_l01_handlers_find_small_f32x2();
extern s32 gui_element_type_id_l01_00516640;
extern GuiManager gui_manager_l01_00516640;
extern u8 gui_set_frame_thickness_handlers;
__asm__(".extern D_L01_001E1670, 64");

/* Finds a GUI element by id and passes two floats to its type's handler from the table
   `gui_set_frame_thickness_handlers`. Returns the handler's result, 0 without element or handler. */
s32 gui_frame_set_thickness(s32 element_id, f32 value0, f32 value1) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 element_type;
    void *element;
    GuiManager *manager;

    result = 0;
    manager = &gui_manager_l01_00516640;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)func_L01_00515BD0(manager);
    }
    element = (void *)func_L01_00515340(func_L01_00515E00(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01_00516640) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_small_f32x2)(&gui_set_frame_thickness_handlers, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516640 */

/* localdecomp:start func_L01_00516728 */
extern s32 gui_element_set_shadow_offset(s32, f32, f32);

extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern u8 gui_l01_handlers_find_f32x2[];
extern s32 gui_element_type_id_l01;
extern GuiManager gui_manager_l01;
extern u8 gui_set_shadow_offset_handlers[];
/* Sets the offset of a GUI element's drop shadow through its type's handler. Returns the
   handler's result, 0 without element or handler. */
s32 gui_element_set_shadow_offset(s32 element_id, f32 x, f32 y) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32, f32);
    s32 result;
    s32 element_type;
    void *element;
    GuiManager *manager;

    result = 0;
    manager = &gui_manager_l01;
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_f32x2)(gui_set_shadow_offset_handlers, element_type);
        if (handler != 0) {
            result = handler(element, x, y);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516728 */

LINKER_REMNANT("asm/levels", func_L01_00516810);

/* localdecomp:start func_L01_00516818 */
extern GuiManager gui_manager_l01;
extern s32 gui_element_set_text_scale(s32, f32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;

extern u8 gui_set_text_scale_handlers[];
/* Finds a GUI element by id and passes one float to its type's handler from the table
   `gui_set_text_scale_handlers`. Returns the handler's result, 0 without element or handler. */
s32 gui_element_set_text_scale(s32 element_id, f32 value)
{
  s32 *ready_manager;
  unsigned char missing;
  s32 (*handler)(void *, f32);
  s32 result;
  s32 element_type;
  void *element;
  S_003E2118 *manager;
  result = 0;
  manager = &(*(S_003E2118 *)&gui_manager_l01);
  if (manager->f4 != 0)
  {
    ready_manager = (s32 *) manager;
  }
  else
  {
    ready_manager = (s32 *) gui_manager_init(manager);
  }
  element = (void *) gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
  missing = element == 0;
  if (missing || ((*((s32 (**)(void *, s32)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0x10)))(element, gui_element_type_id_l01) == 0))
  {
    element = 0;
  }
  if (element != 0)
  {
    element_type = (*((s32 (**)(void *)) (((u8 *) (*((void **) (((u8 *) element) + 8)))) + 0xC)))(element);
 do { } while (0);
    handler = (void *) gui_l01_handlers_find_small_f32(gui_set_text_scale_handlers, element_type);
    if (handler != 0)
    {
      result = handler(element, value);
    }
  }
  return result;
}
/* localdecomp:end func_L01_00516818 */

/* localdecomp:start func_L01_005168F0 */
extern GuiManager gui_manager_l01;
extern s32 gui_element_set_rotation(s32, f32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;

extern u8 gui_l01_handlers_find_f32[];
extern u8 gui_set_rotation_handlers[];
/* Sets a GUI element's rotation angle through its type's handler. Returns the handler's result,
   0 without element or handler. */
s32 gui_element_set_rotation(s32 element_id, f32 angle) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E21F8 *manager;

    result = 0;
    manager = &(*(S_003E21F8 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_f32)(gui_set_rotation_handlers, element_type);
        if (handler != 0) {
            result = handler(element, angle);
        }
    }
    return result;
}
/* localdecomp:end func_L01_005168F0 */

/* localdecomp:start func_L01_005169C8 */
extern GuiManager gui_manager_l01;
extern s32 gui_model_set_frame(s32, f32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;

extern u8 gui_l01_handlers_find_f32[];
extern u8 gui_set_frame_handlers[];
/* Sets the animation frame of a model element through its type's handler. Returns the handler's
   result, 0 without element or handler. */
s32 gui_model_set_frame(s32 element_id, f32 frame) {
    s32 *ready_manager;
    s32 (*handler)(void *, f32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E21F8 *manager;

    result = 0;
    manager = &(*(S_003E21F8 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_f32)(gui_set_frame_handlers, element_type);
        if (handler != 0) {
            result = handler(element, frame);
        }
    }
    return result;
}
/* localdecomp:end func_L01_005169C8 */

/* localdecomp:start func_L01_00516AA0 */
extern GuiManager gui_manager_l01;
extern s32 gui_element_set_flags(s32, s32, s32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;

extern u8 gui_l01_handlers_find_s32x2[];
extern u8 gui_set_flags_handlers[];
/* Sets or clears bits of a GUI element's flags word through its type's handler. Returns the
   handler's result, 0 without element or handler. */
s32 gui_element_set_flags(s32 element_id, s32 mask, s32 set) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_s32x2)(gui_set_flags_handlers, element_type);
        if (handler != 0) {
            result = handler(element, mask, set);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516AA0 */

LINKER_REMNANT("asm/levels", func_L01_00516B88);

/* localdecomp:start func_L01_00516B90 */
extern GuiManager gui_manager_l01;
extern s32 func_L01_00516B90(s32, s32, s32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;

extern u8 gui_l01_handlers_find_s32x2_00516B90[];
extern u8 gui_set_alignment_handlers[];
/* Finds a GUI element by id and passes two words to its type's handler from the table
   `gui_set_alignment_handlers`. Returns the handler's result, 0 without element or handler. */
s32 func_L01_00516B90(s32 element_id, s32 value0, s32 value1) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_s32x2_00516B90)(gui_set_alignment_handlers, element_type);
        if (handler != 0) {
            result = handler(element, value0, value1);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516B90 */

/* localdecomp:start func_L01_00516C78 */
extern GuiManager gui_manager_l01;
extern s32 gui_l01_element_set_alignment(s32, s32, s32);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();
extern s32 gui_element_type_id_l01;

extern u8 gui_l01_handlers_find_alignment[];
extern u8 gui_get_alignment_handlers_l01[];
/* Sets a GUI element's horizontal and vertical alignment (1 start, 2 middle, 3 end, probably)
   through its type's handler. Returns the handler's result, 0 without element or handler. */
s32 gui_l01_element_set_alignment(s32 element_id, s32 horizontal, s32 vertical) {
    s32 *ready_manager;
    s32 (*handler)(void *, s32, s32);
    s32 result;
    s32 element_type;
    void *element;
    S_003E23C0 *manager;

    result = 0;
    manager = &(*(S_003E23C0 *)&gui_manager_l01);
    if (manager->f4 != 0) {
        ready_manager = (s32 *)manager;
    } else {
        ready_manager = (s32 *)gui_manager_init(manager);
    }
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    if ((element == 0) || ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, gui_element_type_id_l01) == 0)) {
        element = 0;
    }
    if (element != 0) {
        element_type = (*(s32 (**)(void *))((u8 *)(*(void **)((u8 *)element + 8)) + 0xC))(element);
        handler = (void *)((void *(*)(void *, s32))gui_l01_handlers_find_alignment)(gui_get_alignment_handlers_l01, element_type);
        if (handler != 0) {
            result = handler(element, horizontal, vertical);
        }
    }
    return result;
}
/* localdecomp:end func_L01_00516C78 */

/* localdecomp:start func_L01_00516D60 */
extern GuiManager gui_manager_l01;
extern s32 gui_element_set_visible(s32, s32);
extern s32 gui_element_set_visible(s32 arg0, s32 arg1);
extern s32 gui_manager_current_page(void *);
extern s32 gui_page_find_element();
extern void *gui_manager_init();

extern s32 gui_manager_current_page();
extern s32 D_L01_001DC120;
extern void gui_element_set_flags_front(void *p, s32, s32);
/* Shows or hides the GUI element with the given id. Returns 1 when it is found, else 0. */
s32 gui_element_set_visible(s32 element_id, s32 visible) {
    S_003E24B0 *ready_manager;
    S_003E24B0 *manager;
    void *element;
    void *checked;
    s32 result = 0;
    manager = ((S_003E24B0 *)&gui_manager_l01);
    if (manager->x4) ready_manager = manager;
    else ready_manager = gui_manager_init(manager);
    element = (void *)gui_page_find_element(gui_manager_current_page(ready_manager), element_id);
    checked = (element != 0 && (*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC120) != 0) ? element : 0;
    if (checked != 0) {
        result = 1;
        gui_element_set_flags_front(checked, 1, visible);
    }
    return result;
}
/* localdecomp:end func_L01_00516D60 */
