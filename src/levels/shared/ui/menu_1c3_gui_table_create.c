#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/menu_1c3_gui_table_create.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x7058 - 0x4958];
    u8 fX[1];
} S_func_00498868;
typedef struct ImageLoader ImageLoader;
typedef struct { u8 p0[0xC]; void (*fn)(ImageLoader *); } ImageLoaderVtable;
struct ImageLoader { s32 w0; ImageLoaderVtable *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    u8 x14;
    u8 pad[3];
} UnlockEntry;
typedef struct { u8 pad0[0x1C4]; s32 w1C4; } MenuPadButtons;
extern MenuPadButtons *hero_pad[] __attribute__((section(".sdata")));

/* declared by functions of L01_0049BE80.c, which this file was cut from */
extern void menu_1c3_stop();
extern void menu_1c3_update();

/* localdecomp:start func_L01_0049CA28 */
typedef struct {
    s32 id;
    s32 parent_id;
    s32 type;
    s32 color;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align_bits;
    s32 content;
    f32 f28;
    s32 flags;
} Menu1c3GuiElementSpec;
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

/* Builds or adjusts GUI elements from a table that ends at a zero id. Each entry gives an
   element type (0 existing element, 1 model, 2 sprite, 3 outline, 4 text with drop shadow, 5
   text box), position, size, color and contents, optional alignment and flags, and the container
   to add it to. */
void menu_1c3_gui_table_create(Menu1c3GuiElementSpec *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    Menu1c3GuiElementSpec *entry;

    while (table[i].id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            gui_l01_container_create(entry->id);
            if (entry->flags & 1) {
                gui_container_set_flags(entry->id, 1, 1);
                gui_element_set_position(entry->id, entry->x, entry->y);
                gui_element_set_size(entry->id, entry->width, entry->height);
            }
            break;
        case 1:
            gui_model_create(entry->id, entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            gui_sprite_create(entry->id, entry->color, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            gui_outline_create(entry->id, entry->color, entry->x, entry->y, entry->width, entry->height, entry->f28, entry->f28);
            break;
        case 4:
            gui_text_create_shadowed(entry->id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            gui_text_box_create(entry->id, (entry->flags & 4) ? text_get(entry->content) : entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 1.0f);
            gui_element_set_text_scale(entry->id, entry->f28);
            gui_element_set_shadow_offset(entry->id, entry->f28 * 0.005f, entry->f28 * 0.005f);
            gui_element_set_flags(entry->id, 0x40, 1);
            if (entry->flags & 8) func_L01_00518670(entry->id, 1, 1);
            break;
        }
        /* An axis without a bit set keeps the alignment of an earlier entry (3 at the start). */
        if (entry->align_bits != 0) {
            if (entry->align_bits & 1) align_x = 1;
            else if (entry->align_bits & 2) align_x = 2;
            if (entry->align_bits & 8) align_y = 1;
            else if (entry->align_bits & 0x10) align_y = 2;
            func_L01_00516B90(entry->id, align_x, align_y);
        }
        if (entry->flags & 2) gui_element_set_flags(entry->id, 1, 0);
        if (entry->parent_id != 0) gui_container_add(entry->parent_id, entry->id);
        i++;
    }
}
/* localdecomp:end func_L01_0049CA28 */
