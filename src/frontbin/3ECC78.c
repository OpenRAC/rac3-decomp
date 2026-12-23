#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003ECC78(u8 *p, f32 a, f32 b);
extern s32 func_003ECCE0(u8 *p, f32 a, f32 b);
extern s32 func_003ECD48(u8 *p, s32 a, s32 b);
extern s32 func_003ECDB0(u8 *p, f32 a, f32 b);
extern s32 func_003ECE18(u8 *p, s32 a);
extern s32 func_003ECE68();
extern s32 func_003ECF98(u8 *p, s32 a, s32 b);
extern s32 func_003ED000(u8 *p, s32 a, u8 *out);
extern s32 func_003ED068(u8 *p, s32 a, s32 b);
extern s32 func_003ED0D0(u8 *p, s32 a, s32 b);
extern s32 func_003ED138(u8 *p, f32 a, f32 b);
extern s32 func_003ED1A0(u8 *p, f32 a);
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
/* --- end of declarations from other files --- */

/* declarations of 3EA8E0.c's earlier functions */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
extern void func_003EDB78();
extern void func_003EDAD0(void *, s32, s32);
extern s32 func_003EDAF8();
extern void func_003EDB08(void *, s32, s32);
extern void func_003EDB40();
extern s32 D_001D9730[];

/* localdecomp:start func_003ECC78 */
extern s32 D_001D9730[];
/* If the element is an outline, sets the thickness of its bars and returns 1; otherwise returns
   0. */
s32 func_003ECC78(u8 *element, f32 bar_width, f32 bar_height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730[0])) {
        *(f32 *)(element + 0x34) = bar_width;
        *(f32 *)(element + 0x38) = bar_height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECC78 */

/* localdecomp:start func_003ECCE0 */
extern s32 D_001D97F0[];
/* If the element is a model, sets its position and returns 1; otherwise returns 0. */
s32 func_003ECCE0(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECCE0 */

/* localdecomp:start func_003ECD48 */
extern s32 D_001D97F0_g;
extern void func_003EDB78();
/* If the element is a model, returns its position and returns 1; otherwise returns 0. */
s32 func_003ECD48(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        func_003EDB78(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECD48 */

/* localdecomp:start func_003ECDB0 */
extern s32 D_001D97F0[];
/* If the element is a model, sets its width and height and returns 1; otherwise returns 0. */
s32 func_003ECDB0(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECDB0 */

/* localdecomp:start func_003ECE18 */
extern s32 D_001D97F0_g;
/* If the element is a model, sets its color and returns 1; otherwise returns 0. */
s32 func_003ECE18(u8 *element, s32 colour) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        *(s32 *)(element + 0x38) = colour;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE18 */

/* localdecomp:start func_003ECE68 */
typedef struct { s32 pad[4]; s32 (*fn)(void *, s32); } V_3E7900;
typedef struct { s32 a, b; V_3E7900 *vt; u8 pad[0x34]; s32 c; s32 d; } S_3E7900;
extern s32 D_001D97F0_003ECE68;
/* If the element is a model, sets its model table and the model's index in it and returns 1;
   otherwise returns 0. */
s32 func_003ECE68(S_3E7900 *element, s32 model_table, s32 model_index) {
    if (element->vt->fn(element, D_001D97F0_003ECE68) != 0) {
        element->d = model_table;
        element->c = model_index;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECE68 */

/* localdecomp:start func_003ECEC8 */
extern u8 D_001DAA17;
extern void *func_003EA410(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 func_003ECEC8(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003EA410(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &D_001DAA17) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ECEC8 */

/* localdecomp:start func_003ECF98 */
extern s32 D_001D97F0_g;
extern void func_003EDAD0(void *, s32, s32);
/* If the element is a model, sets (b nonzero) or clears the mask a in its flags and returns 1;
   otherwise returns 0. */
s32 func_003ECF98(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        func_003EDAD0(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECF98 */

/* localdecomp:start func_003ED000 */
extern s32 D_001D97F0_g;
extern s32 func_003EDAF8();
/* If the element is a model, writes whether any of the given flag bits is set to the output byte
   and returns 1; otherwise returns 0. */
s32 func_003ED000(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        *out_set = func_003EDAF8(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED000 */

/* localdecomp:start func_003ED068 */
extern s32 D_001D97F0_g;
extern void func_003EDB08(void *, s32, s32);
/* If the element is a model, sets its horizontal and vertical alignment and returns 1; otherwise
   returns 0. */
s32 func_003ED068(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        func_003EDB08(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED068 */

/* localdecomp:start func_003ED0D0 */
extern s32 D_001D97F0_g;
extern void func_003EDB40();
/* If the element is a model, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 func_003ED0D0(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0_g)) {
        func_003EDB40(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED0D0 */

/* localdecomp:start func_003ED138 */
extern s32 D_001D97F0[];
/* If the element is a model, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 func_003ED138(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED138 */

/* localdecomp:start func_003ED1A0 */
extern s32 D_001D97F0[];
/* If the element is a model, sets its animation frame and returns 1; otherwise returns 0. */
s32 func_003ED1A0(u8 *element, f32 frame) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97F0[0])) {
        *(f32 *)(element + 0x3C) = frame;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED1A0 */
