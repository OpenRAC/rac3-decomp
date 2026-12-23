#include "common.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E_0051B1A0;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_0051B2D8;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E_0051B8F8;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_0051B960;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_0051BA20;

/* localdecomp:start func_L01_0051B480 */
extern s32 func_L01_0051B480(u8 *p, f32 a, f32 b);
extern s32 D_L01_001DC210_0051B480[];
extern void func_003F0AC0(u8 *, s32, f32, f32);

/* Stores x and y at +0x3C and +0x40 of the element's block and resets its progress if it is a
   text block element. Returns 1 then, else 0. */
s32 func_L01_0051B480(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC210_0051B480[0])) {
        func_003F0AC0(element, 1, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B480 */

/* localdecomp:start func_L01_0051B4F0 */
extern s32 func_L01_0051B4F0(void *, s32, void *);

extern s32 D_L01_001E244B_0051B4F0;
extern s32 func_L01_00519700_0051B4F0();
/* Adds a handler under a key to the 3-entry table that func_L01_00519700 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051B4F0(void *table_ptr, s32 key, void *handler) {
    T *table = table_ptr;
    if (table->n < 3) {
        if (func_L01_00519700_0051B4F0() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&D_L01_001E244B_0051B4F0) {
                    table->e[slot].val = (s32)handler;
                    table->e[slot].key = key;
                    table->n++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B4F0 */

/* localdecomp:start func_L01_0051B5C8 */
extern s32 func_L01_0051B5C8(u8 *p, f32 a);
extern s32 D_L01_001DC210_0051B5C8[];

extern void func_003F0A30(void *, f32);
/* Stores a value at +0x28 of the element's block and resets its progress if it is a text block
   element. Returns 1 then, else 0. */
s32 func_L01_0051B5C8(u8 *element, f32 value) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC210_0051B5C8[0])) {
        func_003F0A30(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B5C8 */

/* localdecomp:start func_L01_0051B628 */
extern s32 func_L01_0051B628(void *, s32, void *);

extern s32 D_L01_001E244C;
extern s32 func_L01_00519788();
/* Adds a handler under a key to the 3-entry table that func_L01_00519788 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051B628(void *table_ptr, s32 key, void *handler) {
    T *table = table_ptr;
    if (table->n < 3) {
        if (func_L01_00519788() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&D_L01_001E244C) {
                    table->e[slot].val = (s32)handler;
                    table->e[slot].key = key;
                    table->n++;
                    return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B628 */

/* localdecomp:start func_L01_0051B700 */
extern s32 func_L01_0051B700(u8 *p, f32 a);
extern s32 D_L01_001DC210_0051B700[];

extern void func_003F0A70(void *, f32);
/* Stores a value at +0x44 of the element's block and resets its progress if it is a text block
   element. Returns 1 then, else 0. */
s32 func_L01_0051B700(u8 *element, f32 value) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC210_0051B700[0])) {
        func_003F0A70(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B700 */

/* localdecomp:start func_L01_0051B760 */
extern s32 func_L01_0051B760(u8 *p, f32 a, f32 b);
extern s32 D_L01_001DC210_0051B760[];
extern void func_003F0AC0(u8 *, s32, f32, f32);

/* Stores x and y at +0x3C and +0x40 of the element's block and resets its progress if it is a
   text block element. Returns 1 then, else 0. */
s32 func_L01_0051B760(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC210_0051B760[0])) {
        func_003F0AC0(element, 1, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B760 */

/* localdecomp:start func_L01_0051B7D0 */
extern s32 D_L01_001DC210_0051B7D0;
extern s32 func_003F0A88(void *, f32 *);

/* Reads the float at +0x44 of the element's block into value_out if it is a text block element.
   Returns 1 then, else 0. */
s32 func_L01_0051B7D0(u8 *element, f32 *value_out) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC210_0051B7D0)) {
        func_003F0A88(element, value_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B7D0 */

/* localdecomp:start func_L01_0051B828 */

extern u8 D_L01_001E2459;
extern void *func_L01_00519E18(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that func_L01_00519E18 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051B828(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || func_L01_00519E18(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_L01_001E2459) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051B828 */

/* localdecomp:start func_L01_0051B8F8 */
extern void func_003F0AA0(u8 *, s32, s32);
extern s32 D_L01_001DC210_0051B8F8;

/* Reads the floats at +0x2C and +0x30 of the element's block into the two outputs if it is a
   text block element. Returns 1 then, else 0. */
s32 func_L01_0051B8F8(u8 *element, s32 first_out, s32 second_out) {
    if ((*(VT_E_0051B8F8 **)(element + 8))->isA(element, D_L01_001DC210_0051B8F8)) {
        func_003F0AA0(element, first_out, second_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B8F8 */

/* localdecomp:start func_L01_0051B960 */
extern s32 D_L01_001DC210_0051B960;
extern void func_003F0CD8(void *, s32);
extern s32 func_L01_0051B960(u8 *p, s32 x);

/* Stores a byte at +0x58 of the element's block and resets its progress if it is a text block
   element. Returns 1 then, else 0. */
s32 func_L01_0051B960(u8 *element, s32 value) {
    if ((*(VT_0051B960 **)(element + 8))->isA(element, D_L01_001DC210_0051B960)) {
        func_003F0CD8(element, value);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B960 */

/* localdecomp:start func_L01_0051B9B8 */
extern s32 func_L01_0051B9B8(u8 *p, f32 a, f32 b);

extern s32 D_L01_001DC1B0_0051B9B8[];
/* Sets the element's position (+0x10, +0x14) if it is a sprite element. Returns 1 then, else 0. */
s32 func_L01_0051B9B8(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC1B0_0051B9B8[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051B9B8 */

/* localdecomp:start func_L01_0051BA20 */
/* Read through $gp (-0x700($gp)): sized scalar. */
extern s32 D_L01_001DC1B0;
extern void func_003EDB78();

/* Reads the element's position into the two outputs if it is a sprite element. Returns 1 then,
   else 0. */
s32 func_L01_0051BA20(u8 *element, s32 x_out, s32 y_out) {
    if ((*(VT_0051BA20 **)(element + 8))->isA(element, D_L01_001DC1B0)) {
        func_003EDB78(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BA20 */

/* localdecomp:start func_L01_0051BA88 */
extern s32 func_L01_0051BA88(u8 *p, f32 a, f32 b);
extern s32 D_L01_001DC1B0_0051BA88[];

/* Sets the element's width and height if it is a sprite element. Returns 1 then, else 0. */
s32 func_L01_0051BA88(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC1B0_0051BA88[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051BA88 */
