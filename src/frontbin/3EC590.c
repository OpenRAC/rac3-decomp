#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003EC590(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_003EC6E8(u8 *p, f32 a);
extern s32 func_003EC810(u8 *p, f32 a, f32 b);
extern s32 func_003EC878(u8 *p, s32 a, s32 b);
extern s32 func_003EC8E0(u8 *p, f32 a, f32 b);
extern s32 func_003EC948(u8 *p, s32 a);
extern s32 func_003EC998(u8 *p, s32 a, s32 b);
extern s32 func_003ECA00(u8 *p, s32 a, u8 *out);
extern s32 func_003ECA68(u8 *p, s32 a, s32 b);
extern s32 func_003ECAD0(u8 *p, s32 a, s32 b);
extern s32 func_003ECB38(u8 *p, f32 a, f32 b);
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
extern s32 D_001D9760[];
extern void func_003EF288();

/* localdecomp:start func_003EC590 */
extern void func_003EF288(void *, s32, s32, s32, s32);
extern s32 D_001D9760_003EC590;
/* If the element is a sprite, sets its four corner colors and returns 1; otherwise returns 0. */
s32 func_003EC590(void *element, s32 colour0, s32 colour1, s32 colour2, s32 colour3) {
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9760_003EC590) != 0) {
        func_003EF288(element, colour0, colour1, colour2, colour3);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC590 */

/* localdecomp:start func_003EC618 */
extern u8 D_001DAA16;
extern void *func_003EA390(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 func_003EC618(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003EA390(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &D_001DAA16) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC618 */

/* localdecomp:start func_003EC6E8 */
extern s32 D_001D9760[];
/* If the element is a sprite, stores its rotation angle at +0x2C and returns 1; otherwise
   returns 0. */
s32 func_003EC6E8(u8 *element, f32 angle) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760[0])) {
        *(f32 *)(element + 0x2C) = angle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC6E8 */

/* localdecomp:start func_003EC740 */
extern u8 D_001DAA0D;
extern void *func_003E9F08(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 func_003EC740(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003E9F08(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &D_001DAA0D) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EC740 */

/* localdecomp:start func_003EC810 */
extern s32 D_001D9730[];
/* If the element is an outline, sets its position and returns 1; otherwise returns 0. */
s32 func_003EC810(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC810 */

/* localdecomp:start func_003EC878 */
extern s32 D_001D9730_g;
extern void func_003EDB78();
/* If the element is an outline, returns its position and returns 1; otherwise returns 0. */
s32 func_003EC878(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730_g)) {
        func_003EDB78(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC878 */

/* localdecomp:start func_003EC8E0 */
extern s32 D_001D9730[];
/* If the element is an outline, sets its width and height and returns 1; otherwise returns 0. */
s32 func_003EC8E0(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC8E0 */

/* localdecomp:start func_003EC948 */
extern s32 D_001D9730_g;
/* If the element is an outline, sets its color and returns 1; otherwise returns 0. */
s32 func_003EC948(u8 *element, s32 colour) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730_g)) {
        *(s32 *)(element + 0x30) = colour;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC948 */

/* localdecomp:start func_003EC998 */
extern s32 D_001D9730_g;
extern void func_003EDAD0(void *, s32, s32);
/* If the element is an outline, sets (b nonzero) or clears the mask a in its flags and returns
   1; otherwise returns 0. */
s32 func_003EC998(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730_g)) {
        func_003EDAD0(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC998 */

/* localdecomp:start func_003ECA00 */
extern s32 D_001D9730_g;
extern s32 func_003EDAF8();
/* If the element is an outline, writes whether any of the given flag bits is set to the output
   byte and returns 1; otherwise returns 0. */
s32 func_003ECA00(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730_g)) {
        *out_set = func_003EDAF8(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECA00 */

/* localdecomp:start func_003ECA68 */
extern s32 D_001D9730_g;
extern void func_003EDB08(void *, s32, s32);
/* If the element is an outline, sets its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 func_003ECA68(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730_g)) {
        func_003EDB08(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECA68 */

/* localdecomp:start func_003ECAD0 */
extern s32 D_001D9730_g;
extern void func_003EDB40();
/* If the element is an outline, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 func_003ECAD0(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730_g)) {
        func_003EDB40(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECAD0 */

/* localdecomp:start func_003ECB38 */
extern s32 D_001D9730[];
/* If the element is an outline, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 func_003ECB38(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9730[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ECB38 */
