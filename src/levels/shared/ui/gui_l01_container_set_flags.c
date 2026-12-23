#include "common.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;

/* localdecomp:start func_L01_0051CDE0 */

extern u8 D_L01_001E245A;
extern void *func_L01_00519E98(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that func_L01_00519E98 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051CDE0(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || func_L01_00519E98(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_L01_001E245A) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051CDE0 */

/* localdecomp:start func_L01_0051CEB0 */
extern s32 func_L01_0051CEB0(u8 *p, s32 a, s32 b);
extern void func_003EDAD0(void *, s32, s32);
extern s32 D_L01_001DC150;

/* Sets or clears mask bits in the element's flags word (+0xC) if it is a container element.
   Returns 1 then, else 0. */
s32 func_L01_0051CEB0(u8 *element, s32 mask, s32 set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC150)) {
        func_003EDAD0(element, mask, set != 0);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051CEB0 */

/* localdecomp:start func_L01_0051CF18 */
extern s32 func_L01_0051CF18(u8 *p, s32 a, u8 *out);
extern s32 func_003EDAF8();
extern s32 D_L01_001DC150;

/* Writes to is_set whether any of the mask bits are set in the element's flags word (+0xC) if it
   is a container element. Returns 1 then, else 0. */
s32 func_L01_0051CF18(u8 *element, s32 mask, u8 *is_set) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC150)) {
        *is_set = func_003EDAF8(element, mask);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051CF18 */

/* localdecomp:start func_L01_0051CF80 */
extern s32 func_L01_0051CF80(u8 *p, s32 a, s32 b);
extern void func_003EDB08_0051CF80();
extern s32 D_L01_001DC150;

/* Sets the element's horizontal and vertical alignment (two 2-bit fields of its flags) if it is
   a container element. Returns 1 then, else 0. */
s32 func_L01_0051CF80(u8 *element, s32 align_x, s32 align_y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC150)) {
        func_003EDB08_0051CF80(element, align_x, align_y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051CF80 */

/* localdecomp:start func_L01_0051CFE8 */
extern s32 func_L01_0051CFE8(u8 *p, s32 a, s32 b);
extern void func_003EDB40_0051CFE8();
extern s32 D_L01_001DC150;

/* Reads the element's horizontal and vertical alignment into the two outputs if it is a
   container element. Returns 1 then, else 0. */
s32 func_L01_0051CFE8(u8 *element, s32 align_x_out, s32 align_y_out) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC150)) {
        func_003EDB40_0051CFE8(element, align_x_out, align_y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051CFE8 */

/* localdecomp:start func_L01_0051D050 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E_0051D050;

extern s32 D_L01_001DC150_0051D050[];

/* Sets the element's drop shadow offset (+0x20, +0x24) if it is a container element. Returns 1
   then, else 0. */
s32 func_L01_0051D050(u8 *element, f32 x, f32 y) {
    if ((*(VT_E_0051D050 **)(element + 8))->isA(element, D_L01_001DC150_0051D050[0])) {
        *(f32 *)(element + 0x20) = x;
        *(f32 *)(element + 0x24) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051D050 */

/* localdecomp:start func_L01_0051D0B8 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E_0051D0B8;

extern s32 D_L01_001DC150_0051D0B8[];
extern void func_L01_0051D470(u8 *, f32, f32);

/* Sets the container's position through func_L01_0051D470 if it is a container element. Returns
   1 then, else 0. */
s32 func_L01_0051D0B8(u8 *element, f32 x, f32 y) {
    if ((*(VT_E_0051D0B8 **)(element + 8))->isA(element, D_L01_001DC150_0051D0B8[0])) {
        func_L01_0051D470(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051D0B8 */

/* localdecomp:start func_L01_0051D128 */
extern s32 func_L01_0051D128(u8 *p, s32 a, s32 b);
extern void func_003EDB78();
extern s32 D_L01_001DC150;

/* Reads the element's position into the two outputs if it is a container element. Returns 1
   then, else 0. */
s32 func_L01_0051D128(u8 *element, s32 x_out, s32 y_out) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC150)) {
        func_003EDB78(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051D128 */

/* localdecomp:start func_L01_0051D190 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E_0051D190;

extern s32 D_L01_001DC150_0051D190[];
extern void func_L01_0051D498(u8 *, f32, f32);

/* Sets the element's width and height if it is a container element. Returns 1 then, else 0. */
s32 func_L01_0051D190(u8 *element, f32 width, f32 height) {
    if ((*(VT_E_0051D190 **)(element + 8))->isA(element, D_L01_001DC150_0051D190[0])) {
        func_L01_0051D498(element, width, height);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051D190 */
