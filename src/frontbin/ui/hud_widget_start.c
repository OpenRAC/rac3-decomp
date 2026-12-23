#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00393450();
/* --- end of declarations from other files --- */

/* declarations of 392F68.c's earlier functions */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);

/* localdecomp:start func_00393450 */
typedef struct S_38EC18 {
    s32 pad0;
    s32 v4, v8, vC;
    void (*f10)(struct S_38EC18 *);
    s32 v14, v18, pad1C;
    s32 a20, a24, a28, a2C;
    void (*a30)(struct S_38EC18 *);
    s32 a34, a38;
    s32 pad3C[11];
    s32 x68;
} S_38EC18;
extern void func_00393538();
/* Applies a widget's pending settings: sets its animation, copies the pending flags, maximum,
   value pointer and callbacks into the live fields, runs the init callback and clears the
   pending mark. */
void func_00393450(S_38EC18 *widget) {
    func_00393538(widget, widget->a20);
    widget->v4 = widget->a24;
    widget->v14 = widget->a34;
    widget->v18 = widget->a38;
    widget->vC = widget->a2C;
    widget->v8 = widget->a28;
    widget->f10 = widget->a30;
    if (widget->f10) widget->f10(widget);
    widget->x68 = 0;
}
/* localdecomp:end func_00393450 */
