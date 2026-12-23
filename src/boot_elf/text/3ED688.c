#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003ED688(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3);
extern s32 func_003ED7E8();
extern s32 func_003ED840();
extern s32 func_003ED960(u8 *p, s32 a, s32 b);
extern s32 func_003ED9C8(u8 *p, s32 a, u8 *out);
extern s32 func_003EDA30(u8 *p, s32 a, s32 b);
extern s32 func_003EDA98(u8 *p, s32 a, s32 b);
extern s32 func_003EDB00(u8 *p, f32 a, f32 b);
extern s32 func_003EDB68(u8 *p, f32 a, f32 b);
extern s32 func_003EDBD8(u8 *p, s32 a, s32 b);
extern s32 func_003EDC40(u8 *p, f32 a, f32 b);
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
extern void func_003EDF20(void *, f32, f32);
extern void func_003EDF48(void *, f32, f32);

/* localdecomp:start func_003ED688 */
extern void func_003EE7C0(u8 *, f32, f32, f32, f32);
extern s32 D_001D9700[];
/* If the element is a container, sets the part of its rectangle that it lays its contents out in
   and clips to, as fractions: left, right, top, bottom. Returns 1 if it was, else 0. */
s32 func_003ED688(void *element, f32 left, f32 right, f32 top, f32 bottom) {
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_001D9700[0]) != 0) {
        func_003EE7C0((u8 *)element, left, right, top, bottom);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED688 */

/* localdecomp:start func_003ED718 */
extern u8 D_001DAA18;
extern void *func_003EA848(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of four-float
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 func_003ED718(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003EA848(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_001DAA18) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED718 */

/* localdecomp:start func_003ED7E8 */
typedef struct S_3E7EC8 S_3E7EC8;
typedef struct { u8 pad[0x10]; s32 (*f10)(S_3E7EC8 *, s32); } V_3E7EC8;
struct S_3E7EC8 { u8 pad[8]; V_3E7EC8 *vt; };
extern s32 D_001D9700_003ED7E8;
extern s32 func_003EE158(S_3E7EC8 *a, s32 b);
/* If the element is a container, adds the element with id child_id to it and returns the result
   of that; 0 if it is not a container. */
s32 func_003ED7E8(S_3E7EC8 *element, s32 child_id) {
    if (element->vt->f10(element, D_001D9700_003ED7E8)) return func_003EE158(element, child_id);
    return 0;
}
/* localdecomp:end func_003ED7E8 */

/* localdecomp:start func_003ED840 */
typedef struct { s32 pad[4]; s32 (*fn)(void *, void *); } V_3E7F20;
typedef struct { s32 a, b; V_3E7F20 *vt; } S_3E7F20;
extern void *D_001D9700_003ED840[];
extern void func_003EE290();
/* If the element is a container, releases all its children. Returns 1 if it was, else 0. */
s32 func_003ED840(S_3E7F20 *element) {
    if (element->vt->fn(element, D_001D9700_003ED840[0]) == 0) return 0;
    func_003EE290(element);
    return 1;
}
/* localdecomp:end func_003ED840 */

/* localdecomp:start func_003ED890 */
extern u8 D_001DAA1A;
extern void *func_003EA948(HT_8 *, u32);
/* Registers handler for an element type in an 8-slot open-addressed hash table of no-argument
   handlers. Fails (returns 0) when the table is full or already has the type; returns 1 once
   stored. */
s32 func_003ED890(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003EA948(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_001DAA1A) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003ED890 */

/* localdecomp:start func_003ED960 */
extern s32 D_001D9700_g;
extern void func_003EDE88(void *, s32, s32);
/* If the element is a container, sets the flag bits in mask when set is nonzero and clears them
   otherwise. Returns 1 if it was, else 0. */
s32 func_003ED960(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        func_003EDE88(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED960 */

/* localdecomp:start func_003ED9C8 */
extern s32 D_001D9700_g;
extern s32 func_003EDEB0();
/* If the element is a container, writes 1 or 0 to out: whether it has any of the flag bits in
   mask. Returns 1 if it was, else 0. */
s32 func_003ED9C8(u8 *element, s32 mask, u8 *out) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        *out = func_003EDEB0(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003ED9C8 */

/* localdecomp:start func_003EDA30 */
extern s32 D_001D9700_g;
extern void func_003EDEC0(void *, s32, s32);
/* If the element is a container, sets its horizontal and vertical alignment. Returns 1 if it
   was, else 0. */
s32 func_003EDA30(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        func_003EDEC0(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDA30 */

/* localdecomp:start func_003EDA98 */
extern s32 D_001D9700_g;
extern void func_003EDEF8();
/* If the element is a container, writes its horizontal and vertical alignment through the two
   pointers. Returns 1 if it was, else 0. */
s32 func_003EDA98(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        func_003EDEF8(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDA98 */

/* localdecomp:start func_003EDB00 */
extern s32 D_001D9700[];
/* If the element is a container, sets how far its drop shadow is offset. Returns 1 if it was,
   else 0. */
s32 func_003EDB00(u8 *element, f32 offset_x, f32 offset_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700[0])) {
        *(f32 *)(element + 0x20) = offset_x;
        *(f32 *)(element + 0x24) = offset_y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDB00 */

/* localdecomp:start func_003EDB68 */
extern s32 D_001D9700[];
extern void func_003EDF20(void *, f32, f32);
/* If the element is a container, sets its position to (x, y), in fractions of the parent
   rectangle. Returns 1 if it was, else 0. */
s32 func_003EDB68(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700[0])) {
        func_003EDF20(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDB68 */

/* localdecomp:start func_003EDBD8 */
extern s32 D_001D9700_g;
extern void func_003EDF30();
/* If the element is a container, writes its position through the two pointers. Returns 1 if it
   was, else 0. */
s32 func_003EDBD8(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700_g)) {
        func_003EDF30(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDBD8 */

/* localdecomp:start func_003EDC40 */
extern s32 D_001D9700[];
extern void func_003EDF48(void *, f32, f32);
/* If the element is a container, sets its width and height. Returns 1 if it was, else 0. */
s32 func_003EDC40(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9700[0])) {
        func_003EDF48(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EDC40 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003EDCB0);
