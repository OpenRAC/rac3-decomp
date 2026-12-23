#include "common.h"

/* localdecomp:start func_L01_00491AF0 */
typedef struct {
    s32 id;
    s32 parent_id;
    s32 type;
    s32 colour;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align;
    s32 content;
    f32 thickness;
    s32 flags;
} E_00491AF0;
extern s32 func_L01_00518D40_00491AF0(s32);
extern void func_L01_00518590(s32, s32, s32);
extern void func_L01_00516470_00491AF0(s32, f32, f32);
extern void func_L01_00517538_00491AF0(s32, f32, f32);
extern void func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern void func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_003E90B8(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_00516818(s32, f32);
extern void func_L01_00516728(s32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern void func_L01_00518670(s32, s32, s32);
extern void func_L01_00516B90_00491AF0(s32, s32, s32);
extern void func_003E8630(s32, s32);
extern s32 func_00381FF0_00491AF0(s32);

/* Creates the GUI elements listed in a table ended by a zero id: by type a container (0), model
   (1), sprite (2), outline (3), shadowed text (4) or text box (5). It then applies each entry's
   alignment, hides those with flag 2 and adds each to its parent container. Flag 4 means the
   content is a text number. */
void func_L01_00491AF0(E_00491AF0 *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    E_00491AF0 *entry;

    while (table[i].id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            func_L01_00518D40_00491AF0(entry->id);
            if (entry->flags & 1) {
                func_L01_00518590(entry->id, 1, 1);
                func_L01_00516470_00491AF0(entry->id, entry->x, entry->y);
                func_L01_00517538_00491AF0(entry->id, entry->width, entry->height);
            }
            break;
        case 1:
            func_003E8EF0(entry->id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            func_003E9138(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            func_003E9270(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->thickness, entry->thickness);
            break;
        case 4:
            func_003E90B8(entry->id, (entry->flags & 4) ? func_00381FF0_00491AF0(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            func_003E9358(entry->id, (entry->flags & 4) ? func_00381FF0_00491AF0(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            func_L01_00516818(entry->id, entry->thickness);
            func_L01_00516728(entry->id, entry->thickness * 0.005f, entry->thickness * 0.005f);
            func_L01_00516AA0(entry->id, 0x40, 1);
            if (entry->flags & 8) func_L01_00518670(entry->id, 1, 1);
            break;
        }
        /* The two alignments are not reset between entries, so an axis with no bit set keeps the
           previous value. */
        if (entry->align != 0) {
            if (entry->align & 1) align_x = 1;
            else if (entry->align & 2) align_x = 2;
            if (entry->align & 8) align_y = 1;
            else if (entry->align & 0x10) align_y = 2;
            func_L01_00516B90_00491AF0(entry->id, align_x, align_y);
        }
        if (entry->flags & 2) func_L01_00516AA0(entry->id, 1, 0);
        if (entry->parent_id != 0) func_003E8630(entry->parent_id, entry->id);
        i++;
    }
}
/* localdecomp:end func_L01_00491AF0 */
