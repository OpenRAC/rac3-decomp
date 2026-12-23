#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/unlock_menu_create_elements.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} S_func_00496AB0;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} E_496DC0;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } ModelViewerEntry;

/* declared by functions of L01_00499C80.c, which this file was cut from */
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } UnlockMenuPadView;
extern UnlockMenuPadView *hero_pad[] __attribute__((section(".sdata")));
extern u8 D_L01_001D672C[] __attribute__((section(".sdata")));
extern s32 func_L01_00498610(s32);
extern void func_L01_004990A8(s32 a, s32 b);
extern u8 pause_menu_close_requested(void);
extern void pause_menu_clear_close_request(void);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(int);
extern void gui_slot_release(s32);
extern void disc_read_update(s32);
extern void disc_read_update(s32 a0);
extern void unlock_menu_update();

/* localdecomp:start func_L01_0049B8F8 */
typedef struct {
    s32 element_id;
    s32 parent_id;
    s32 type;
    s32 colour;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align;
    s32 content;
    f32 f28;
    s32 flags;
} UnlockMenuElementDef;
extern s32 gui_l01_container_create(s32);
extern void gui_container_set_flags(s32, s32, s32);
extern void gui_element_set_position(s32, f32, f32);
extern void gui_element_set_size(s32, f32, f32);
extern void gui_model_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_sprite_create(s32, s32, f32, f32, f32, f32, s32);
extern void gui_outline_create(s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_text_create_shadowed(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void gui_text_box_create(s32, s32, s32, f32, f32, f32, f32, f32);
extern void gui_element_set_text_scale(s32, f32);
extern void gui_element_set_shadow_offset(s32, f32, f32);
extern s32 gui_element_set_flags(s32, s32, s32);
extern void func_L01_00518670(s32, s32, s32);
extern void func_L01_00516B90(s32, s32, s32);
extern void gui_container_add(s32, s32);
extern s32 text_get(s32);

/* Creates the GUI elements described by a table ending in id 0: containers, models, sprites,
   outlines, shadowed texts and text boxes, with optional alignment, hiding and parent for each. */
void unlock_menu_create_elements(UnlockMenuElementDef *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    UnlockMenuElementDef *entry;

    while (table[i].element_id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            gui_l01_container_create(entry->element_id);
            if (entry->flags & 1) {
                gui_container_set_flags(entry->element_id, 1, 1);
                gui_element_set_position(entry->element_id, entry->x, entry->y);
                gui_element_set_size(entry->element_id, entry->width, entry->height);
            }
            break;
        case 1:
            gui_model_create(entry->element_id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            gui_sprite_create(entry->element_id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            gui_outline_create(entry->element_id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->f28, entry->f28);
            break;
        case 4:
            gui_text_create_shadowed(entry->element_id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            gui_text_box_create(entry->element_id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            gui_element_set_text_scale(entry->element_id, entry->f28);
            gui_element_set_shadow_offset(entry->element_id, entry->f28 * 0.005f, entry->f28 * 0.005f);
            gui_element_set_flags(entry->element_id, 0x40, 1);
            if (entry->flags & 8) func_L01_00518670(entry->element_id, 1, 1);
            break;
        }
        /* The alignments carry over to later entries that set only one of them. */
        if (entry->align != 0) {
            if (entry->align & 1) align_x = 1;
            else if (entry->align & 2) align_x = 2;
            if (entry->align & 8) align_y = 1;
            else if (entry->align & 0x10) align_y = 2;
            func_L01_00516B90(entry->element_id, align_x, align_y);
        }
        if (entry->flags & 2) gui_element_set_flags(entry->element_id, 1, 0);
        if (entry->parent_id != 0) gui_container_add(entry->parent_id, entry->element_id);
        i++;
    }
}
/* localdecomp:end func_L01_0049B8F8 */
