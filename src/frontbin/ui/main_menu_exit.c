#include "common.h"
#include "names/frontbin.h"
#include "structs/gui.h"
#include "structs/ui_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 gui_container_create(s32);
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void *main_menu_screen();
extern s32 options_screen(void);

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
typedef struct {
    /* 0x00 */ void *unk_00;
    /* 0x04 */ void *unk_04;
    /* 0x08 */ void *(*unk_08)(void *, void *);
    /* 0x0C */ void (*unk_0C)(void *, void *);
} GuiPoolVtable;
typedef struct {
    /* 0x00 */ GuiPoolVtable *vt;
} GuiPool;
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
    CardScreenRecheckGuiManager *q;
    CardScreenRecheckGuiManager *gui;
    void *context;
    void *pool;
    void *memory;
    struct GuiContainerElement *container;
    GuiPool *allocator;
    s32 created = 0;
    gui = gui_manager;
    if (gui->unk_04 == 0) gui = gui_manager_init();
    context = (void *)gui_manager_current_page(gui);
    gui_heap_alloc_size_set(0x30);
    pool = (void *)gui_heap_alloc_size_get();
    if (context != 0) {
        if (gui_page_has_element(context, element_id) == 0) {
            q = (CardScreenRecheckGuiManager *)gui_manager;
            if (q->unk_04 != 0) gui = q; else gui = gui_manager_init(q);
            allocator = (GuiPool *)gui_manager_pool(gui, 1);
            memory = allocator->vt->unk_08(allocator, pool);
            if (memory != 0) {
                container = (struct GuiContainerElement *)gui_container_construct_front(operator_new_placement(0x30, (s32)memory));
                created = ((s32 (*)())gui_page_add_element)(context, container, element_id) != 0;
                if (created == 0) {
                    container->methods->destroy(container, 2);
                    q = (CardScreenRecheckGuiManager *)gui_manager;
                    if (q->unk_04 != 0) gui = q; else gui = gui_manager_init(q);
                    allocator = (GuiPool *)gui_manager_pool(gui, 1);
                    allocator->vt->unk_0C(allocator, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003B5060 */

/* localdecomp:start func_003B51C8 */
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
