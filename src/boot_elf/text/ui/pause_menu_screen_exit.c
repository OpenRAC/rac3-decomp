#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/pause_menu_screen_exit.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *main_menu_screen();
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern s32 options_screen(void);
extern s32 gui_container_create(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B5350 */
extern s32 gui_slot_release_current_page();
 
/* Exit callback of the screen made by `main_menu_screen`: releases GUI slots 16 and 17. */
void main_menu_exit(void) {
    gui_slot_release_current_page(0x10);
    gui_slot_release_current_page(0x11);
}
/* localdecomp:end func_003B5350 */

/* localdecomp:start func_003B5378 */
/* Empty draw callback of the screen made by `main_menu_screen`. */
s32 main_menu_screen_pre_draw(void) {
}
/* localdecomp:end func_003B5378 */

/* localdecomp:start func_003B5380 */
/* Second empty draw callback of the screen made by `main_menu_screen`. */
s32 main_menu_screen_post_draw(void) {
}
/* localdecomp:end func_003B5380 */

/* localdecomp:start func_003B5388 */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 pause_menu_screen_built;
extern s32 pause_menu_screen_object[2];
extern void main_menu_build();
extern void main_menu_exit(void);
extern void main_menu_update();
extern s32 main_menu_screen_pre_draw(void);
extern s32 main_menu_screen_post_draw(void);
/* Returns the screen object with the callbacks `main_menu_build`, `main_menu_exit`, `main_menu_update` and
   two empty ones, constructing it on first use. It is probably the pause menu. */
void *main_menu_screen() {
    if (pause_menu_screen_built == 0) {
        gui_screen_init(pause_menu_screen_object, (s32)main_menu_build, (s32)main_menu_exit, (s32)main_menu_update, (s32)main_menu_screen_pre_draw, (s32)main_menu_screen_post_draw);
        pause_menu_screen_built = 1;
    }
    return pause_menu_screen_object;
}
/* localdecomp:end func_003B5388 */

/* localdecomp:start func_003B53E0 */
/* Calls `main_menu_screen`, so it returns that screen; the argument is not used by it. */
void main_menu_screen_get_with_arg(s32 unused) {
    main_menu_screen(unused);
}
/* localdecomp:end func_003B53E0 */

/* localdecomp:start func_003B5400 */
extern u8 menu_screen_buffers[];
 
/* Returns the address of the i-th 0x9000-byte buffer in `menu_screen_buffers`. */
void *menu_buffer(s32 i) {
    return menu_screen_buffers + i * 0x9000;
}
/* localdecomp:end func_003B5400 */

/* localdecomp:start func_003B5418 */
typedef struct { void *f0; void *f4; void *(*f8)(void *, void *); void (*fC)(void *, void *); } VT_3AFAA8;
typedef struct { VT_3AFAA8 *vt; } O_3AFAA8;
typedef struct { void *f0; void *f4; void (*f8)(void *, s32); } VT2_3AFAA8;
typedef struct { s32 f0; s32 f4; VT2_3AFAA8 *vt; } P_3AFAA8;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_3AFAA8;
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
/* Creates the GUI element with id a0 on the current page unless one is already there, using
   memory from the manager's pool. Returns 1 when a new element was registered, else 0; if
   registering fails the element is destroyed and freed again. */
s32 gui_container_create(s32 id) {
    S_3AFAA8 *manager;
    void *manager_ptr;
    void *page;
    void *pool_arg;
    void *memory;
    P_3AFAA8 *element;
    O_3AFAA8 *pool;
    s32 created = 0;
    manager_ptr = gui_manager;
    if (((S_3AFAA8 *)manager_ptr)->f4 == 0) manager_ptr = gui_manager_init();
    page = (void *)gui_manager_current_page(manager_ptr);
    gui_heap_alloc_size_set(0x30);
    pool_arg = (void *)gui_heap_alloc_size_get();
    if (page != 0) {
        if (gui_page_has_element(page, id) == 0) {
            manager = (S_3AFAA8 *)gui_manager;
            if (manager->f4 != 0) manager_ptr = manager; else manager_ptr = gui_manager_init(manager);
            pool = (O_3AFAA8 *)gui_manager_pool(manager_ptr, 1);
            memory = pool->vt->f8(pool, pool_arg);
            if (memory != 0) {
                element = (P_3AFAA8 *)gui_container_construct_front(operator_new_placement(0x30, (s32)memory));
                created = ((s32 (*)())gui_page_add_element)(page, element, id) != 0;
                if (created == 0) {
                    element->vt->f8(element, 2);
                    manager = (S_3AFAA8 *)gui_manager;
                    if (manager->f4 != 0) manager_ptr = manager; else manager_ptr = gui_manager_init(manager);
                    pool = (O_3AFAA8 *)gui_manager_pool(manager_ptr, 1);
                    pool->vt->fC(pool, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003B5418 */

/* localdecomp:start func_003B5580 */
extern s32 gui_screen_init(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 options_screen_built;
extern s32 options_screen_object[2];
extern void options_screen_build();
extern void options_screen_exit(void);
extern void front_options_screen_update();
extern void options_screen_empty_callback(void);
extern void options_screen_overlay_draw(void);
/* Returns the address of the options screen object (`options_screen_build` enters it, `front_options_screen_update`
   updates it), constructing it on first use. */
s32 options_screen(void) {
    if (options_screen_built == 0) {
        gui_screen_init(options_screen_object, (s32)options_screen_build, (s32)options_screen_exit, (s32)front_options_screen_update, (s32)options_screen_empty_callback, (s32)options_screen_overlay_draw);
        options_screen_built = 1;
    }
    return (s32)options_screen_object;
}
/* localdecomp:end func_003B5580 */
