#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003ED2D0(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern s32 func_003ED430();
extern s32 func_003ED488();
extern s32 func_003ED5A8(u8 *p, s32 a, s32 b);
extern s32 func_003ED610(u8 *p, s32 a, u8 *out);
extern s32 func_003ED678(u8 *p, s32 a, s32 b);
extern s32 func_003ED6E0(u8 *p, s32 a, s32 b);
extern s32 func_003ED748(u8 *p, f32 a, f32 b);
extern s32 func_003ED7B0(u8 *p, f32 a, f32 b);
extern s32 func_003ED820(u8 *p, s32 a, s32 b);
extern s32 func_003ED888(u8 *p, f32 a, f32 b);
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
extern void func_003EDB68(void *, f32, f32);
extern void func_003EDB90(void *, f32, f32);

/* localdecomp:start func_003ED2D0 */
extern void func_003EE408(u8 *, f32, f32, f32, f32);
extern s32 D_001D9700[];
/* If the element is a container, sets the part of its rectangle the children are laid out in
   (left, right, top and bottom as fractions) and returns 1; otherwise returns 0. */
s32 func_003ED2D0(void *element, f32 left, f32 right, f32 top, f32 bottom) {
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9700[0]) != 0) {
        func_003EE408((u8 *)element, left, right, top, bottom);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED2D0 */

/* localdecomp:start func_003ED360 */
extern u8 D_001DAA18;
extern void *func_003EA490(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 func_003ED360(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003EA490(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &D_001DAA18) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED360 */

/* localdecomp:start func_003ED430 */
typedef struct S_3E7EC8 S_3E7EC8;
typedef struct { u8 pad[0x10]; s32 (*f10)(S_3E7EC8 *, s32); } V_3E7EC8;
struct S_3E7EC8 { u8 pad[8]; V_3E7EC8 *vt; };
extern s32 D_001D9700_003ED430;
extern s32 func_003EDDA0(S_3E7EC8 *a, s32 b);
/* If the element is a container, adds the element with the given id to its children and returns
   1 when that worked; otherwise returns 0. */
s32 func_003ED430(S_3E7EC8 *element, s32 child_id) {
    if (element->vt->f10(element, D_001D9700_003ED430)) return func_003EDDA0(element, child_id);
    return 0;
}
/* localdecomp:end func_003ED430 */

/* localdecomp:start func_003ED488 */
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } V_3E7F20;
typedef struct { s32 a, b; V_3E7F20 *vt; } S_3E7F20;
extern void *D_001D9700_003ED488[];
extern void func_003EDED8();
/* If the element is a container, releases all its children and returns 1; otherwise returns 0. */
s32 func_003ED488(S_3E7F20 *element) {
    if (element->vt->fn(element, D_001D9700_003ED488[0]) == 0) return 0;
    func_003EDED8(element);
    return 1;
}
/* localdecomp:end func_003ED488 */

/* localdecomp:start func_003ED4D8 */
extern u8 D_001DAA1A;
extern void *func_003EA590(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 func_003ED4D8(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003EA590(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &D_001DAA1A) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED4D8 */

/* localdecomp:start func_003ED5A8 */
extern s32 D_001D9700_g;
extern void func_003EDAD0(void *, s32, s32);
/* If the element is a container, sets (b nonzero) or clears the mask a in its flags and returns
   1; otherwise returns 0. */
s32 func_003ED5A8(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        func_003EDAD0(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED5A8 */

/* localdecomp:start func_003ED610 */
extern s32 D_001D9700_g;
extern s32 func_003EDAF8();
/* If the element is a container, writes whether any of the given flag bits is set to the output
   byte and returns 1; otherwise returns 0. */
s32 func_003ED610(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        *out_set = func_003EDAF8(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED610 */

/* localdecomp:start func_003ED678 */
extern s32 D_001D9700_g;
extern void func_003EDB08(void *, s32, s32);
/* If the element is a container, sets its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 func_003ED678(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        func_003EDB08(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED678 */

/* localdecomp:start func_003ED6E0 */
extern s32 D_001D9700_g;
extern void func_003EDB40();
/* If the element is a container, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 func_003ED6E0(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        func_003EDB40(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED6E0 */

/* localdecomp:start func_003ED748 */
extern s32 D_001D9700[];
/* If the element is a container, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 func_003ED748(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED748 */

/* localdecomp:start func_003ED7B0 */
extern s32 D_001D9700[];
extern void func_003EDB68(void *, f32, f32);
/* If the element is a container, sets its position and returns 1; otherwise returns 0. */
s32 func_003ED7B0(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700[0])) {
        func_003EDB68(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED7B0 */

/* localdecomp:start func_003ED820 */
extern s32 D_001D9700_g;
extern void func_003EDB78();
/* If the element is a container, returns its position and returns 1; otherwise returns 0. */
s32 func_003ED820(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        func_003EDB78(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED820 */

/* localdecomp:start func_003ED888 */
extern s32 D_001D9700[];
extern void func_003EDB90(void *, f32, f32);
/* If the element is a container, sets its width and height and returns 1; otherwise returns 0. */
s32 func_003ED888(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700[0])) {
        func_003EDB90(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED888 */

LINKER_REMNANT("asm/remnants", func_003ED8F8);
