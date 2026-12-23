#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B5C10();
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B5C10 */
/* the copy of func_L01_00491AF0 */
typedef struct {
    s32 id;
    s32 parent_id;
    s32 type;
    s32 colour;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    s32 align_bits;
    s32 content;
    f32 f28;
    s32 flags;
} E_003B5C10;
extern s32 func_003E9808_a003B5C10(s32) __asm__("func_003E9808");
extern void func_003E9110_a003B5C10(s32, s32, s32) __asm__("func_003E9110");
extern void func_003E7770_a003B5C10(s32, f32, f32) __asm__("func_003E7770");
extern void func_003E85A8_a003B5C10(s32, f32, f32) __asm__("func_003E85A8");
extern void func_003E92A8_a003B5C10(s32, s32, s32, f32, f32, f32, f32, f32) __asm__("func_003E92A8");
extern void func_003E94F0_a003B5C10(s32, s32, f32, f32, f32, f32, s32) __asm__("func_003E94F0");
extern void func_003E9628_a003B5C10(s32, s32, f32, f32, f32, f32, f32, f32) __asm__("func_003E9628");
extern void func_003E9470_a003B5C10(s32, s32, s32, f32, f32, f32, f32, f32, f32) __asm__("func_003E9470");
extern void func_003E9710_a003B5C10(s32, s32, s32, f32, f32, f32, f32, f32) __asm__("func_003E9710");
extern void func_003E7A38_a003B5C10(s32, f32) __asm__("func_003E7A38");
extern void func_003E7948_a003B5C10(s32, f32, f32) __asm__("func_003E7948");
extern s32 func_003E7BF0(s32, s32, s32);
extern void func_003E91F0_a003B5C10(s32, s32, s32) __asm__("func_003E91F0");
extern void func_003E7CE0_a003B5C10(s32, s32, s32) __asm__("func_003E7CE0");
extern void func_003E89E8_a003B5C10(s32, s32) __asm__("func_003E89E8");
extern s32 func_003823D0_003B5C10(s32);

/* Builds GUI elements from a table that ends at a zero id. Each entry gives the element's type,
   position, size, color and contents, optional alignment and flags, and the container to add it
   to. */
void func_003B5C10(E_003B5C10 *table) {
    s32 align_x = 3;
    s32 align_y = 3;
    s32 i = 0;
    E_003B5C10 *entry;

    while (table[i].id != 0) {
        entry = &table[i];
        switch (entry->type) {
        case 0:
            func_003E9808_a003B5C10(entry->id);
            if (entry->flags & 1) {
                func_003E9110_a003B5C10(entry->id, 1, 1);
                func_003E7770_a003B5C10(entry->id, entry->x, entry->y);
                func_003E85A8_a003B5C10(entry->id, entry->width, entry->height);
            }
            break;
        case 1:
            func_003E92A8_a003B5C10(entry->id, entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.0f);
            break;
        case 2:
            func_003E94F0_a003B5C10(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->content);
            break;
        case 3:
            func_003E9628_a003B5C10(entry->id, entry->colour, entry->x, entry->y, entry->width, entry->height, entry->f28, entry->f28);
            break;
        case 4:
            func_003E9470_a003B5C10(entry->id, (entry->flags & 4) ? func_003823D0_003B5C10(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 0.005f, 0.005f);
            break;
        case 5:
            func_003E9710_a003B5C10(entry->id, (entry->flags & 4) ? func_003823D0_003B5C10(entry->content) : entry->content, entry->colour, entry->x, entry->y, entry->width, entry->height, 1.0f);
            func_003E7A38_a003B5C10(entry->id, entry->f28);
            func_003E7948_a003B5C10(entry->id, entry->f28 * 0.005f, entry->f28 * 0.005f);
            func_003E7BF0(entry->id, 0x40, 1);
            if (entry->flags & 8) func_003E91F0_a003B5C10(entry->id, 1, 1);
            break;
        }
        /* An axis without a bit set keeps the alignment of an earlier entry (3 at the start). */
        if (entry->align_bits != 0) {
            if (entry->align_bits & 1) align_x = 1;
            else if (entry->align_bits & 2) align_x = 2;
            if (entry->align_bits & 8) align_y = 1;
            else if (entry->align_bits & 0x10) align_y = 2;
            func_003E7CE0_a003B5C10(entry->id, align_x, align_y);
        }
        if (entry->flags & 2) func_003E7BF0(entry->id, 1, 0);
        if (entry->parent_id != 0) func_003E89E8_a003B5C10(entry->parent_id, entry->id);
        i++;
    }
}
/* localdecomp:end func_003B5C10 */

typedef struct {
    s32 f0; s32 f4; s32 f8; s32 fC; f32 f10; f32 f14; f32 f18; f32 f1C;
    u32 f20; s32 f24; f32 f28; u32 f2C;
} E_3B02A0;
extern void func_003E9808();
extern s32 func_003E9110(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_003E7770(s32, f32, f32);
extern s32 func_003E85A8(s32, f32, f32);
extern s32 func_003E92A8(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E94F0(s32, s32, s32, f32, f32, f32, f32);
extern s32 func_003E9628(s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9470(s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_003E9710(s32, s32, s32, f32, f32, f32, f32, f32);
extern s32 func_003E7A38(s32, f32);
extern s32 func_003E7948(s32, f32, f32);
extern s32 func_003E7BF0(s32, s32, s32);
extern s32 func_003E91F0(s32, s32, s32);
extern s32 func_003E7CE0(s32, s32, s32);
extern s32 func_003E89E8(s32, s32);
