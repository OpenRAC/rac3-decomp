#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3AA9D8.c's earlier functions */
extern void func_003AB168();
extern s32 D_001D81D0[];
extern void func_003AB168(u8 *p, s32 f);

extern s32 D_001D81D0[];
/* localdecomp:start func_003ABA58 */
extern s32 D_001D81D0[];

/* Destructor of the text widget: restores its vtable and runs the base widget destructor. */
void func_003ABA58(void *widget) {
    *(s32 **)((u8 *)widget + 0x24) = &D_001D81D0[0];
    ((void (*)(void *))func_003AB168)(widget);
}
/* localdecomp:end func_003ABA58 */

/* localdecomp:start func_003ABA80 */
/* Sets the text widget's alignment: 0 left, 1 centered, 2 right. */
void func_003ABA80(void *widget, s32 alignment) {
    *(s32 *)((u8 *)widget + 0x3C) = alignment;
}
/* localdecomp:end func_003ABA80 */

/* localdecomp:start func_003ABA88 */
/* Sets the string a text widget shows. */
void func_003ABA88(void *widget, s32 text) {
    *(s32 *)((u8 *)widget + 0x38) = text;
}
/* localdecomp:end func_003ABA88 */

/* localdecomp:start func_003ABA90 */
extern void func_00390D70(s32, s32, s32, f32);
/* Measures the text widget's string with its font and horizontal scale (func_00390D70); the
   result is the text width. */
void func_003ABA90(u8 *widget) {
    func_00390D70(*(s32 *)(widget + 0x38), -1, *(s32 *)(widget + 0x28), **(f32 **)(widget + 4));
}
/* localdecomp:end func_003ABA90 */

LINKER_REMNANT("asm/remnants", func_003ABAC0);

/* localdecomp:start func_003ABAC8 */
typedef struct { f32 x, y; } V2_A6520;
typedef struct { V2_A6520 *position; V2_A6520 *size; u8 p8[4]; s32 *color; f32 *visibility; u8 p14[0x14]; s32 font; u8 p2C[4]; s32 f30; u8 p34[4]; s32 text; s32 alignment; } O_A6520;
extern s32 func_003ABA90_A6520();
extern long func_00389598(s32);

extern void func_00391078_A6520(f32, f32, f32, s32, s32, s32, s32, s32);
/* Draws a visible text widget that has a string, shifting it left by half or all of its width
   for centered or right alignment. */
void func_003ABAC8(O_A6520 *widget) {
    s32 width;
    f32 x;
    V2_A6520 *position;
    V2_A6520 *size;
    s32 color;
    if (*widget->visibility != 0.0f && widget->text != 0) {
        width = func_003ABA90_A6520(widget);
        x = widget->position->x;
        switch (widget->alignment) {
        case 0:
            break;
        case 1:
            x -= (f32)(width >> 1);
            break;
        case 2:
            x -= (f32)width;
            break;
        }
        color = *widget->color;
        position = widget->position;
        size = widget->size;
        func_00391078_A6520(x, position->y, size->x, color, widget->text, width, ((s32 (*)(s32))func_00389598)(widget->f30), widget->font);
    }
}
/* localdecomp:end func_003ABAC8 */

/* localdecomp:start func_003ABBE0 */
/* Sets the value a bar widget treats as full. */
void func_003ABBE0(void *widget, s32 max_value) {
    *(s32 *)((u8 *)widget + 0x34) = max_value;
}
/* localdecomp:end func_003ABBE0 */
