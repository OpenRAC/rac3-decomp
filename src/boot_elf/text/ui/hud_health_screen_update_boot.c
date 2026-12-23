#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/hud_health_screen_update_boot.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
extern void hud_bolts_show(s32);
extern void cap_f32_in_place(f32 *, f32);
extern s32 gui_create_model(s32);
extern s32 gui_create_sprite(s32);
extern s32 gui_create_text(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E50C8.c's earlier functions */
extern s32 hud_health_pulse_frames;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
typedef struct { s32 x0, x4, x8, xC; } S_3DF038;
extern u8 hud_health_active;
extern S_3DF038 gui_manager[];
extern void hud_health_draw(void);
extern u8 hud_health_disabled;
extern s32 hud_health_screen_get(s32);
extern void hud_health_update();

/* localdecomp:start func_003E5260 */
extern s32 hud_health_pulse_frames;
extern u8 hud_health_disabled;
extern void hud_health_refresh_layout(s32);
extern void hud_health_draw(void);
extern void hud_health_xp_bar(void);
extern void hud_health_item_meter_update(void);
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
/* Update callback of the health HUD screen: while its timer runs and it is not disabled, counts
   the timer down and refreshes the display; otherwise hides element 0x90000. */
void hud_health_update(void) {
    if (hud_health_pulse_frames != 0 && hud_health_disabled == 0) {
        hud_health_pulse_frames--;
        hud_health_refresh_layout(0x90000);
        hud_health_draw();
        hud_health_xp_bar();
        hud_health_item_meter_update();
    } else {
        gui_element_set_flags_by_id(0x90000, 1, 0);
    }
}
/* localdecomp:end func_003E5260 */

/* localdecomp:start func_003E52C8 */
extern u8 hud_health_active;
extern s32 gui_slot_release_current_page();
/* Leave callback of the health HUD screen: marks it as gone and releases GUI slot 7. */
void hud_health_close(void) {
    hud_health_active = 0;
    gui_slot_release_current_page(7);
}
/* localdecomp:end func_003E52C8 */

/* localdecomp:start func_003E52E8 */
typedef struct { u8 b[16]; } HudWeaponScreens;
extern void hud_health_create(s32);
extern void hud_health_close(void);
extern void hud_health_update(void);
extern s32 gui_screen_init(s32 *, s32, s32, s32, s32, s32);
extern s32 hud_health_screen_first_built;
extern s32 hud_health_screen_second_built;
extern s32 hud_health_screen_third_built;
extern s32 hud_health_screen_fourth_built;
extern s32 hud_health_screen_first[2];
extern s32 hud_health_screen_second[2];
extern s32 hud_health_screen_third[2];
extern s32 hud_health_screen_fourth[2];
extern HudWeaponScreens hud_health_screen_table[];
/* Sets up the four health HUD screen records on first use (`hud_health_create` on enter, then the
   leave and update callbacks above) and returns the screen at the given index of a four-entry
   table. */
s32 hud_health_screen_get(s32 index) {
    HudWeaponScreens screens;
    if (hud_health_screen_first_built == 0) {
        gui_screen_init(hud_health_screen_first, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_first_built = 1;
    }
    if (hud_health_screen_second_built == 0) {
        gui_screen_init(hud_health_screen_second, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_second_built = 1;
    }
    if (hud_health_screen_third_built == 0) {
        gui_screen_init(hud_health_screen_third, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_third_built = 1;
    }
    if (hud_health_screen_fourth_built == 0) {
        gui_screen_init(hud_health_screen_fourth, (s32)hud_health_create, (s32)hud_health_close, (s32)hud_health_update, 0, 0);
        hud_health_screen_fourth_built = 1;
    }
    screens = hud_health_screen_table[0];
    return *(s32 *)(screens.b + (index << 2));
}
/* localdecomp:end func_003E52E8 */

/* localdecomp:start func_003E5428 */
/* Lowers *p to the limit if it is above it. */
void cap_f32_in_place(f32 *value, f32 limit) {
    *value = (limit < *value) ? limit : *value;
}
/* localdecomp:end func_003E5428 */

/* localdecomp:start func_003E5448 */
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern void gui_page_add_element(void **, s32, s32);
extern void *model_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
/* Creates a model element (0x48 bytes, from GUI heap 1) and adds it to the current context under
   the given id. Does nothing if the id is taken; frees the element again if it cannot be added.
   Returns 1 on success. */
s32 gui_create_model(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 created = 0;
    s32 context;
    s32 memory;
    s32 element;
    s32 bytes;
    s32 heap;
    s32 heap_for_alloc;
    q = gui_manager;
    if (!q->x4) q = gui_manager_init();
    context = gui_manager_current_page(q);
    gui_heap_alloc_size_set(0x48);
    bytes = gui_heap_alloc_size_get();
    if (context != 0) {
        if (gui_page_has_element(context, id) == 0) {
            p = gui_manager;
            if (p->x4) q = p;
            else q = gui_manager_init(p);
            heap_for_alloc = gui_manager_pool(q, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap_for_alloc + 8))(heap_for_alloc, bytes);
            if (memory != 0) {
                element = (s32)model_widget_construct(operator_new_placement(0x48, memory));
                created = ((s32 (*)())gui_page_add_element)(context, element, id) != 0;
                if (created == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = gui_manager;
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
/* localdecomp:end func_003E5448 */

/* localdecomp:start func_003E55B0 */
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern s32 gui_manager_pool();
extern s32 gui_page_has_element();
extern void gui_page_add_element(void **, s32, s32);
extern void *image_widget_construct();
extern s32 operator_new_placement();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get();
/* Creates a sprite element (0x54 bytes, from GUI heap 1) and adds it to the current context
   under the given id. Does nothing if the id is taken; frees the element again if it cannot be
   added. Returns 1 on success. */
s32 gui_create_sprite(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 created = 0;
    s32 context;
    s32 memory;
    s32 element;
    s32 bytes;
    s32 heap;
    s32 heap_for_alloc;
    q = gui_manager;
    if (!q->x4) q = gui_manager_init();
    context = gui_manager_current_page(q);
    gui_heap_alloc_size_set(0x54);
    bytes = gui_heap_alloc_size_get();
    if (context != 0) {
        if (gui_page_has_element(context, id) == 0) {
            p = gui_manager;
            if (p->x4) q = p;
            else q = gui_manager_init(p);
            heap_for_alloc = gui_manager_pool(q, 1);
            memory = (*(s32 (**)(s32, s32))(*(s32 *)heap_for_alloc + 8))(heap_for_alloc, bytes);
            if (memory != 0) {
                element = (s32)image_widget_construct(operator_new_placement(0x54, memory));
                created = ((s32 (*)())gui_page_add_element)(context, element, id) != 0;
                if (created == 0) {
                    (*(void (**)(s32, s32))(*(s32 *)(element + 8) + 8))(element, 2);
                    p = gui_manager;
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
/* localdecomp:end func_003E55B0 */

/* localdecomp:start func_003E5718 */
typedef struct { u8 pad[8]; s32 (*f8)(); s32 (*fC)(); } VT_3DFE10;
typedef struct { VT_3DFE10 *vt; } O_3DFE10;
typedef struct { u8 pad[8]; VT_3DFE10 *vt; } D_3E5718;
extern void *gui_manager_init();
extern s32 gui_manager_current_page();
extern void gui_heap_alloc_size_set(s32);
extern s32 gui_heap_alloc_size_get(void);
extern s32 gui_page_has_element();
extern s32 gui_manager_pool();
extern s32 operator_new_placement(s32, s32);
extern void *gui_text_construct_front();
extern void gui_page_add_element(void **, s32, s32);
/* Creates a text element (0x64 bytes, from GUI heap 1) and adds it to the current context under
   the given id. Does nothing if the id is taken; frees the element again if it cannot be added.
   Returns 1 on success. */
s32 gui_create_text(s32 id) {
    S_3DF038 *p;
    S_3DF038 *q;
    s32 context, bytes, memory, created;
    D_3E5718 *element;
    O_3DFE10 *heap;
    created = 0;
    q = gui_manager;
    if (!q->x4) q = gui_manager_init();
    context = gui_manager_current_page(q);
    gui_heap_alloc_size_set(0x64);
    bytes = gui_heap_alloc_size_get();
    if (context != 0) {
        if (gui_page_has_element(context, id) == 0) {
            p = gui_manager;
            if (p->x4) q = p; else q = gui_manager_init(p);
            heap = (O_3DFE10 *)gui_manager_pool(q, 1);
            memory = heap->vt->f8(heap, bytes);
            if (memory != 0) {
                element = gui_text_construct_front(operator_new_placement(0x64, memory));
                created = ((s32 (*)())gui_page_add_element)(context, element, id) != 0;
                if (created == 0) {
                    ((void (*)())element->vt->f8)(element, 2);
                    p = gui_manager;
                    if (p->x4) q = p; else q = gui_manager_init(p);
                    heap = (O_3DFE10 *)gui_manager_pool(q, 1);
                    heap->vt->fC(heap, memory);
                }
            }
        }
    }
    return created;
}
/* localdecomp:end func_003E5718 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E5880);

/* localdecomp:start func_003E5898 */
extern u8 hud_bolts_available_boot;
extern s32 hud_bolts_stay_timer_boot;
extern s32 gui_element_set_flags_by_id(s32, s32, s32);
/* If the bolt HUD is available (`hud_bolts_available_boot`), sets its stay-on timer to the given number of
   frames and shows element 0x10000 when that is non-zero. */
void hud_bolts_show(s32 frames) {
    if (hud_bolts_available_boot != 0) {
        hud_bolts_stay_timer_boot = frames;
        gui_element_set_flags_by_id(0x10000, 1, frames != 0);
    }
}
/* localdecomp:end func_003E5898 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003E58C8);
