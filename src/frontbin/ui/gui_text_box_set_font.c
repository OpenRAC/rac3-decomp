#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern s32 func_003EBD20(void *, s32, void *);
extern s32 func_003EBB78(u8 *p, f32 a, f32 b);
extern s32 func_003EBCC0(u8 *p, f32 a);
extern s32 func_003EBDF8(u8 *p, f32 a);
extern s32 func_003EBE58(u8 *p, f32 a, f32 b);
extern s32 func_003EBEC8(u8 *p, s32 a);
extern s32 func_003EBFF0(u8 *p, s32 a, s32 b);
extern s32 func_003EC058(u8 *p, s32 a);
extern s32 func_003EC0B0(u8 *p, f32 a, f32 b);
extern s32 func_003EC118(u8 *p, s32 a, s32 b);
extern s32 func_003EC180(u8 *p, f32 a, f32 b);
extern s32 func_003EC1E8();
extern s32 func_003EC250();
extern s32 func_003EC2B0(u8 *p, s32 a, s32 b);
extern s32 func_003EC318(u8 *p, s32 a, u8 *out);
extern s32 func_003EC380(u8 *p, s32 a, s32 b);
extern s32 func_003EC3E8(u8 *p, s32 a, s32 b);
extern s32 func_003EC450(u8 *p, f32 a, f32 b);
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
extern s32 D_001D97C0[];
extern s32 D_001D97C0_g;

/* localdecomp:start func_003EBB78 */
extern s32 D_001D97C0[];
extern void func_003F0AC0(u8 *, s32, f32, f32);
/* If the element is a text box, sets its text scroll offset and restarts the automatic scrolling
   and returns 1; otherwise returns 0. */
s32 func_003EBB78(u8 *element, f32 scroll_x, f32 scroll_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97C0[0])) {
        func_003F0AC0(element, 1, scroll_x, scroll_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBB78 */

/* localdecomp:start func_003EBBE8 */
typedef struct {
    u8 pad0[4];
    s32 count;
    struct { u32 key; void *value; } entries[3];
} Table_003E6680;

extern u8 D_001DAA0B;
extern void *func_003E9DF8(void *, u32);

/* Registers a handler for an element type in a 3-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 func_003EBBE8(Table_003E6680 *input_table, u32 input_key, void *input_value) {
    register Table_003E6680 *table __asm__("$17") = input_table;
    register u32 key __asm__("$16") = input_key;
    register void *value __asm__("$18") = input_value;

    if (table->count < 3 && func_003E9DF8(table, key) == 0) {
        register s32 iteration __asm__("$8") = 0;
        register s32 divisor __asm__("$6") = 3;
        register s32 parity __asm__("$11") = key & 1;
        register u8 *value_base __asm__("$9") = (u8 *)table + 0xC;
        register void *sentinel __asm__("$12") = &D_001DAA0B;
        register u8 *key_base __asm__("$10") = (u8 *)table + 8;
        register s32 offset __asm__("$7") = 0;

        do {
            register s32 slot __asm__("$3") = ((key % divisor) + offset) % divisor;
            register s32 byte_offset __asm__("$2") = slot << 3;
            register void **selected __asm__("$5") = (void **)(value_base + byte_offset);
            register void *current __asm__("$4") = *selected;
            register s32 next_offset __asm__("$3");

            __asm__ volatile("" : "+r"(selected));
            if (current == 0) goto found;
            if (current != sentinel) goto next;
found:
            *selected = value;
            *(u32 *)(key_base + byte_offset) = key;
            table->count++;
            return 1;
next:
            iteration++;
            next_offset = offset + 1;
            offset = parity + next_offset;
        } while (iteration < 3);
    }
    return 0;
}
/* localdecomp:end func_003EBBE8 */

/* localdecomp:start func_003EBCC0 */
extern s32 D_001D97C0[];
extern void func_003F0A30(void *, f32);
/* If the element is a text box, stores a float at +0x28 of its text data (probably the text
   scale) and returns 1; otherwise returns 0. */
s32 func_003EBCC0(u8 *element, f32 value) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97C0[0])) {
        func_003F0A30(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBCC0 */

/* localdecomp:start func_003EBD20 */
extern s32 D_001DAA0C_003EBD20;
__asm__(".extern D_001DAA0C_003EBD20, 4");
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
extern s32 func_003E9E80();
/* Registers a handler for an element type in a 3-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 func_003EBD20(void *table_pointer, s32 type_id, void *handler) {
    T *table = table_pointer;
    if (table->n < 3) {
        if (func_003E9E80() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home_slot = (u32)type_id % 3; s32 odd = type_id & 1;
                s32 slot = (u32)(home_slot + i * (odd + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&D_001DAA0C_003EBD20) {
                    table->e[slot].val = (s32)handler;
                    table->e[slot].key = type_id;
                    table->n++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_003EBD20 */

/* localdecomp:start func_003EBDF8 */
extern s32 D_001D97C0[];
extern void func_003F0A70(void *, f32);
/* If the element is a text box, stores a float at +0x44 of its text data (probably the line
   height, in screen fractions) and returns 1; otherwise returns 0. */
s32 func_003EBDF8(u8 *element, f32 value) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97C0[0])) {
        func_003F0A70(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBDF8 */

/* localdecomp:start func_003EBE58 */
extern s32 D_001D97C0[];
extern void func_003F0AC0(u8 *, s32, f32, f32);
/* If the element is a text box, sets its text scroll offset and restarts the automatic scrolling
   and returns 1; otherwise returns 0. */
s32 func_003EBE58(u8 *element, f32 scroll_x, f32 scroll_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97C0[0])) {
        func_003F0AC0(element, 1, scroll_x, scroll_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBE58 */

/* localdecomp:start func_003EBEC8 */
extern s32 D_001D97C0_g;
extern s32 func_003F0A88();
/* If the element is a text box, returns the float at +0x44 of its text data through the pointer
   passed and returns 1; otherwise returns 0. */
s32 func_003EBEC8(u8 *element, s32 out_value) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97C0_g)) {
        func_003F0A88(element, out_value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBEC8 */

/* localdecomp:start func_003EBF20 */
extern u8 D_001DAA19;
extern void *func_003EA510(HT_8 *, u32);
/* Registers a handler for an element type in a 8-entry open-addressed hash table. Returns 1 when
   stored, 0 when the table is full or the type is already there. */
s32 func_003EBF20(HT_8 *table, u32 type_id, void *handler) {
    s32 i;
    if (table->n >= 8 || func_003EA510(table, type_id) != 0) return 0;
    for (i = 0; i < 8; i++) {
        s32 slot = ((type_id & 7) + ((type_id % 7) * i + i)) & 7;
        void *current = table->e[slot].val;
        if (current == 0 || current == &D_001DAA19) {
            table->e[slot].val = handler;
            table->e[slot].key = type_id;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_003EBF20 */

/* localdecomp:start func_003EBFF0 */
extern s32 D_001D97C0_g;
extern s32 func_003F0AA0();
/* If the element is a text box, returns the floats at +0x2C and +0x30 of its text data (probably
   the size of the drawn text) and returns 1; otherwise returns 0. */
s32 func_003EBFF0(u8 *element, s32 out_first, s32 out_second) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97C0_g)) {
        func_003F0AA0(element, out_first, out_second);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EBFF0 */

/* localdecomp:start func_003EC058 */
extern s32 D_001D97C0_g;
extern void func_003F0CD8(void *, s32);
/* If the element is a text box, sets its font and restarts its drawing state and returns 1;
   otherwise returns 0. */
s32 func_003EC058(u8 *element, s32 font) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D97C0_g)) {
        func_003F0CD8(element, font);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC058 */

/* localdecomp:start func_003EC0B0 */
extern s32 D_001D9760[];
/* If the element is a sprite, sets its position and returns 1; otherwise returns 0. */
s32 func_003EC0B0(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC0B0 */

/* localdecomp:start func_003EC118 */
extern s32 D_001D9760_g;
extern void func_003EDB78();
/* If the element is a sprite, returns its position and returns 1; otherwise returns 0. */
s32 func_003EC118(u8 *element, s32 out_x, s32 out_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760_g)) {
        func_003EDB78(element, out_x, out_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC118 */

/* localdecomp:start func_003EC180 */
extern s32 D_001D9760[];
/* If the element is a sprite, sets its width and height and returns 1; otherwise returns 0. */
s32 func_003EC180(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC180 */

/* localdecomp:start func_003EC1E8 */
typedef struct V_3E6C80 { u8 pad[0x10]; s32 (*fn)(void *, s32); } V_3E6C80;
typedef struct { u8 pad[8]; V_3E6C80 *vt; } O_3E6C80;
extern s32 D_001D9760_003EC1E8;
extern void func_003EF288();
/* If the element is a sprite, sets all four corner colors to the same color and returns 1;
   otherwise returns 0. */
s32 func_003EC1E8(O_3E6C80 *element, s32 colour) {
    if (element->vt->fn(element, D_001D9760_003EC1E8) != 0) {
        func_003EF288(element, colour, colour, colour, colour);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC1E8 */

/* localdecomp:start func_003EC250 */
typedef struct S_3E6CE8 S_3E6CE8;
typedef struct { u8 pad[0x10]; s32 (*fn)(S_3E6CE8 *, s32); } V_3E6CE8;
struct S_3E6CE8 { u8 pad[8]; V_3E6CE8 *vt; u8 p2[0x4A-0xC]; s16 h4A; };
extern s32 D_001D9760_003EC250;
extern void func_003EF1B8();
/* If the element is a sprite, sets its sprite and clears the halfword at +0x4A and returns 1;
   otherwise returns 0. */
s32 func_003EC250(S_3E6CE8 *element, s32 sprite) {
    s32 result;
    if (!element->vt->fn(element, D_001D9760_003EC250)) result = 0; else {
        func_003EF1B8(element, sprite);
        element->h4A = 0;
        result = 1;
    }
    return result;
}
/* localdecomp:end func_003EC250 */

/* localdecomp:start func_003EC2B0 */
extern s32 D_001D9760_g;
extern void func_003EDAD0(void *, s32, s32);
/* If the element is a sprite, sets (b nonzero) or clears the mask a in its flags and returns 1;
   otherwise returns 0. */
s32 func_003EC2B0(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760_g)) {
        func_003EDAD0(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC2B0 */

/* localdecomp:start func_003EC318 */
extern s32 D_001D9760_g;
extern s32 func_003EDAF8();
/* If the element is a sprite, writes whether any of the given flag bits is set to the output
   byte and returns 1; otherwise returns 0. */
s32 func_003EC318(u8 *element, s32 mask, u8 *out_set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760_g)) {
        *out_set = func_003EDAF8(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC318 */

/* localdecomp:start func_003EC380 */
extern s32 D_001D9760_g;
extern void func_003EDB08(void *, s32, s32);
/* If the element is a sprite, sets its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 func_003EC380(u8 *element, s32 horizontal, s32 vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760_g)) {
        func_003EDB08(element, horizontal, vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC380 */

/* localdecomp:start func_003EC3E8 */
extern s32 D_001D9760_g;
extern void func_003EDB40();
/* If the element is a sprite, returns its horizontal and vertical alignment and returns 1;
   otherwise returns 0. */
s32 func_003EC3E8(u8 *element, s32 out_horizontal, s32 out_vertical) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760_g)) {
        func_003EDB40(element, out_horizontal, out_vertical);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC3E8 */

/* localdecomp:start func_003EC450 */
extern s32 D_001D9760[];
/* If the element is a sprite, sets its drop shadow offset and returns 1; otherwise returns 0. */
s32 func_003EC450(u8 *element, f32 x_offset, f32 y_offset) {
    if ((*(VT_E **)(element + 8))->isA(element, D_001D9760[0])) {
        *(f32 *)(element + 0x20) = x_offset;
        *(f32 *)(element + 0x24) = y_offset;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_003EC450 */
