#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/ui/main_menu_exit.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 gui_container_create(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
extern s32 text_get();
extern void libc_sprintf();
extern void *main_menu_screen();
extern s32 options_screen(void);
extern s32 gui_text_create(s32, s32, s32, f32, f32, f32, f32);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
extern s32 gui_container_add(s32, s32);
extern s32 gui_slot_assign(s32, s32);
extern s32 gui_element_set_size_by_id(s32, f32, f32);
extern void *image_loader_get(s32 arg0);

/* localdecomp:start func_003B4F98 */
extern s32 gui_slot_release_current_page();
 
/* Releases GUI slots 0x10 and 0x11 when the main menu closes. */
void main_menu_exit(void) {
    gui_slot_release_current_page(0x10);
    gui_slot_release_current_page(0x11);
}
/* localdecomp:end func_003B4F98 */

/* localdecomp:start func_003B4FC0 */
/* Empty main menu screen callback. */
s32 main_menu_screen_pre_draw(void) {
}
/* localdecomp:end func_003B4FC0 */

/* localdecomp:start func_003B4FC8 */
/* Empty main menu screen callback. */
s32 main_menu_screen_post_draw(void) {
}
/* localdecomp:end func_003B4FC8 */

/* localdecomp:start func_003B4FD0 */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 main_menu_screen_built;
extern s32 main_menu_screen_object[2];
extern void main_menu_build();
extern void main_menu_exit(void);
extern void main_menu_update();
extern s32 main_menu_screen_pre_draw(void);
extern s32 main_menu_screen_post_draw(void);
/* Returns the main menu screen object, setting it up with its callbacks on first use. */
void *main_menu_screen() {
    if (main_menu_screen_built == 0) {
        gui_screen_init(main_menu_screen_object, (s32)main_menu_build, (s32)main_menu_exit, (s32)main_menu_update, (s32)main_menu_screen_pre_draw, (s32)main_menu_screen_post_draw);
        main_menu_screen_built = 1;
    }
    return main_menu_screen_object;
}
/* localdecomp:end func_003B4FD0 */

/* localdecomp:start func_003B5028 */
/* Returns the main menu screen; the argument is passed on but not used. */
void main_menu_screen_get_with_arg(s32 unused) {
    main_menu_screen(unused);
}
/* localdecomp:end func_003B5028 */

/* localdecomp:start func_003B5048 */
extern u8 menu_screen_buffers[];
 
/* Returns buffer i of the 0x9000-byte buffers at `menu_screen_buffers`. */
void *menu_buffer(s32 i) {
    return menu_screen_buffers + i * 0x9000;
}
/* localdecomp:end func_003B5048 */

/* localdecomp:start func_003B5060 */
typedef struct { void *f0; void *f4; void *(*f8)(void *, void *); void (*fC)(void *, void *); } GuiPoolVtable;
typedef struct { GuiPoolVtable *vt; } GuiPool;
typedef struct { void *f0; void *f4; void (*f8)(void *, s32); } GuiElementVtable;
typedef struct { s32 f0; s32 f4; GuiElementVtable *vt; } GuiContainerElement;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } GuiManager;
extern u8 gui_manager[];
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
extern s32 gui_page_has_element();
extern s32 gui_manager_pool();
extern s32 operator_new_placement(s32, s32);
extern s32 gui_container_construct_front();
extern void gui_page_add_element();
/* Creates a GUI container element with the given id in the current context. Returns 1 on
   success. */
s32 gui_container_create(s32 element_id) {
    GuiManager *q;
    void *gui;
    void *context;
    void *pool;
    void *memory;
    GuiContainerElement *container;
    GuiPool *allocator;
    s32 created = 0;
    gui = gui_manager;
    if (((GuiManager *)gui)->f4 == 0) gui = gui_manager_init();
    context = (void *)gui_manager_current_page(gui);
    gui_heap_alloc_size_set(0x30);
    pool = (void *)gui_heap_alloc_size_get();
    if (context != 0) {
        if (gui_page_has_element(context, element_id) == 0) {
            q = (GuiManager *)gui_manager;
            if (q->f4 != 0) gui = q; else gui = gui_manager_init(q);
            allocator = (GuiPool *)gui_manager_pool(gui, 1);
            memory = allocator->vt->f8(allocator, pool);
            if (memory != 0) {
                container = (GuiContainerElement *)gui_container_construct_front(operator_new_placement(0x30, (s32)memory));
                created = ((s32 (*)())gui_page_add_element)(context, container, element_id) != 0;
                if (created == 0) {
                    container->vt->f8(container, 2);
                    q = (GuiManager *)gui_manager;
                    if (q->f4 != 0) gui = q; else gui = gui_manager_init(q);
                    allocator = (GuiPool *)gui_manager_pool(gui, 1);
                    allocator->vt->fC(allocator, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003B5060 */

/* localdecomp:start func_003B51C8 */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 options_screen_built;
extern s32 options_screen_object[2];
extern void options_screen_build();
extern void options_screen_exit(void);
extern void front_options_screen_update();
extern void options_screen_empty_callback(void);
extern void options_screen_overlay_draw(void);
/* Returns the options screen object, setting it up with its callbacks on first use. */
s32 options_screen(void) {
    if (options_screen_built == 0) {
        gui_screen_init(options_screen_object, (s32)options_screen_build, (s32)options_screen_exit, (s32)front_options_screen_update, (s32)options_screen_empty_callback, (s32)options_screen_overlay_draw);
        options_screen_built = 1;
    }
    return (s32)options_screen_object;
}
/* localdecomp:end func_003B51C8 */
