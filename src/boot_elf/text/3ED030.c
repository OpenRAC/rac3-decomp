#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003ED030(u8 *p, f32 a, f32 b);
extern s32 func_003ED098(u8 *p, f32 a, f32 b);
extern s32 func_003ED100(u8 *p, s32 a, s32 b);
extern s32 func_003ED168(u8 *p, f32 a, f32 b);
extern s32 func_003ED1D0(u8 *p, s32 a);
extern s32 func_003ED220();
extern s32 func_003ED350(u8 *p, s32 a, s32 b);
extern s32 func_003ED3B8(u8 *p, s32 a, u8 *out);
extern s32 func_003ED420(u8 *p, s32 a, s32 b);
extern s32 func_003ED488(u8 *p, s32 a, s32 b);
extern s32 func_003ED4F0(u8 *p, f32 a, f32 b);
extern s32 func_003ED558(u8 *p, f32 a);
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
/* --- end of declarations from other files --- */

/* declarations of 3EAC98.c's earlier functions */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern void func_003EDF30();
extern void func_003EDE88(void *, s32, s32);
extern s32 func_003EDEB0();
extern void func_003EDEC0(void *, s32, s32);
extern void func_003EDEF8();
extern s32 D_001D9730[];

/* localdecomp:start func_003ED030 */
extern s32 D_001D9730[];
/* If the element is a frame, sets how thick its bars are: the side bars' width and the top and
   bottom bars' height. Returns 1 if it was, else 0. */
s32 func_003ED030(u8 *element, f32 thickness_x, f32 thickness_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730[0])) {
        *(f32 *)(element + 0x34) = thickness_x;
        *(f32 *)(element + 0x38) = thickness_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED030 */

/* localdecomp:start func_003ED098 */
extern s32 D_001D97F0[];
/* If the element is a model, sets its position to (x, y), in fractions of the parent rectangle.
   Returns 1 if it was, else 0. */
s32 func_003ED098(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED098 */

/* localdecomp:start func_003ED100 */
extern s32 D_001D97F0_g;
extern void func_003EDF30();
/* If the element is a model, writes its position through the two pointers. Returns 1 if it was,
   else 0. */
s32 func_003ED100(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        func_003EDF30(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED100 */

/* localdecomp:start func_003ED168 */
extern s32 D_001D97F0[];
/* If the element is a model, sets its width and height. Returns 1 if it was, else 0. */
s32 func_003ED168(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED168 */

/* localdecomp:start func_003ED1D0 */
extern s32 D_001D97F0_g;
/* If the element is a model, sets its color. Returns 1 if it was, else 0. */
s32 func_003ED1D0(u8 *element, s32 color) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        *(s32 *)(element + 0x38) = color;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED1D0 */

/* localdecomp:start func_003ED220 */
typedef struct { s32 pad[4]; s32 (*fn)(void *, s32); } V_3E7900;
typedef struct { s32 a, b; V_3E7900 *vt; u8 pad[0x34]; s32 c; s32 d; } S_3E7900;
extern s32 D_001D97F0_003ED220;
/* If the element is a model element, stores model at +0x44 and variant at +0x40, the pair its
   draw looks the model up with (func_003AC190). Returns 1 if it was, else 0. */
s32 func_003ED220(S_3E7900 *element, s32 model, s32 variant) {
    if (element->vt->fn(element, D_001D97F0_003ED220) != 0) {
        element->d = model;
        element->c = variant;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED220 */

/* localdecomp:start func_003ED280 */
extern u8 D_001DAA17;
extern void *func_003EA7C8(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of set-model
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 func_003ED280(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003EA7C8(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_001DAA17) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED280 */

/* localdecomp:start func_003ED350 */
extern s32 D_001D97F0_g;
extern void func_003EDE88(void *, s32, s32);
/* If the element is a model, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 func_003ED350(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        func_003EDE88(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED350 */

/* localdecomp:start func_003ED3B8 */
extern s32 D_001D97F0_g;
extern s32 func_003EDEB0();
/* If the element is a model, writes 1 or 0 to out: whether it has any of the flag bits in mask.
   Returns 1 if it was, else 0. */
s32 func_003ED3B8(u8 *element, s32 mask, u8 *out) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        *out = func_003EDEB0(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED3B8 */

/* localdecomp:start func_003ED420 */
extern s32 D_001D97F0_g;
extern void func_003EDEC0(void *, s32, s32);
/* If the element is a model, sets its horizontal and vertical alignment. Returns 1 if it was,
   else 0. */
s32 func_003ED420(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        func_003EDEC0(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED420 */

/* localdecomp:start func_003ED488 */
extern s32 D_001D97F0_g;
extern void func_003EDEF8();
/* If the element is a model, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 func_003ED488(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        func_003EDEF8(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED488 */

/* localdecomp:start func_003ED4F0 */
extern s32 D_001D97F0[];
/* If the element is a model, sets how far its drop shadow is offset. Returns 1 if it was, else
   0. */
s32 func_003ED4F0(u8 *element, f32 offset_x, f32 offset_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0[0])) {
        *(f32 *)(element + 0x20) = offset_x;
        *(f32 *)(element + 0x24) = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED4F0 */

/* localdecomp:start func_003ED558 */
extern s32 D_001D97F0[];
/* If the element is a model element, sets its animation frame. Returns 1 if it was, else 0. */
s32 func_003ED558(u8 *element, f32 frame) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0[0])) {
        *(f32 *)(element + 0x3C) = frame;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED558 */
