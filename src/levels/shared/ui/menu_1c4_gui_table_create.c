#include "common.h"

/* localdecomp:start func_L01_0049DB30 */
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
} E_0049DB30;
extern s32 func_L01_00518D40_0049DB30(s32);
extern void func_L01_00518590(s32, s32, s32);
extern void func_L01_00516470_0049DB30(s32, f32, f32);
extern void func_L01_00517538_0049DB30(s32, f32, f32);
extern void func_003E8EF0(s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_003E9138(s32, s32, f32, f32, f32, f32, s32);
extern void func_003E9270(s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_003E90B8(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_003E9358(s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_00516818(s32, f32);
extern void func_L01_00516728(s32, f32, f32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern void func_L01_00518670(s32, s32, s32);
extern void func_L01_00516B90_0049DB30(s32, s32, s32);
extern void func_003E8630(s32, s32);
extern s32 func_00381FF0_0049DB30(s32);

/* Builds or adjusts GUI elements from a table that ends at a zero id. Each entry gives an
   element type (0 existing element, 1 model, 2 sprite, 3 outline, 4 text with drop shadow, 5
   text box), position, size, color and contents, optional alignment and flags, and the container
   to add it to. */
void func_L01_0049DB30(E_0049DB30 *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    E_0049DB30 *entry;

    while (table[i].id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            func_L01_00518D40_0049DB30(entry->id);
            if (entry->flags & 1) {
                func_L01_00518590(entry->id, 1, 1);
                func_L01_00516470_0049DB30(entry->id, entry->x, entry->y);
                func_L01_00517538_0049DB30(entry->id, entry->width, entry->height);
            }
            break;
        case 1:
            func_003E8EF0(entry->id, entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            func_003E9138(entry->id, entry->color, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            func_003E9270(entry->id, entry->color, entry->x, entry->y, entry->width, entry->height, entry->f28, entry->f28);
            break;
        case 4:
            func_003E90B8(entry->id, (entry->flags & 4) ? func_00381FF0_0049DB30(entry->content) : entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            func_003E9358(entry->id, (entry->flags & 4) ? func_00381FF0_0049DB30(entry->content) : entry->content, entry->color, entry->x, entry->y, entry->width, entry->height, 1.0f);
            func_L01_00516818(entry->id, entry->f28);
            func_L01_00516728(entry->id, entry->f28 * 0.005f, entry->f28 * 0.005f);
            func_L01_00516AA0(entry->id, 0x40, 1);
            if (entry->flags & 8) func_L01_00518670(entry->id, 1, 1);
            break;
        }
        /* An axis without a bit set keeps the alignment of an earlier entry (3 at the start). */
        if (entry->align_bits != 0) {
            if (entry->align_bits & 1) align_x = 1;
            else if (entry->align_bits & 2) align_x = 2;
            if (entry->align_bits & 8) align_y = 1;
            else if (entry->align_bits & 0x10) align_y = 2;
            func_L01_00516B90_0049DB30(entry->id, align_x, align_y);
        }
        if (entry->flags & 2) func_L01_00516AA0(entry->id, 1, 0);
        if (entry->parent_id != 0) func_003E8630(entry->parent_id, entry->id);
        i++;
    }
}
/* localdecomp:end func_L01_0049DB30 */
