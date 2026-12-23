#include "common.h"

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_0051A320;

/* localdecomp:start func_L01_0051A1E8 */
extern s32 func_L01_0051A1E8(u8 *p, f32 a, f32 b);

extern s32 D_L01_001DC1E0_0051A1E8[];
/* Sets the element's position (+0x10, +0x14) if it is a text element. Returns 1 then, else 0. */
s32 func_L01_0051A1E8(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC1E0_0051A1E8[0])) {
        *(f32 *)(element + 0x10) = x;
        *(f32 *)(element + 0x14) = y;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A1E8 */

/* localdecomp:start func_L01_0051A250 */

extern u8 D_L01_001E2449;
extern void *func_L01_00519600(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that func_L01_00519600 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051A250(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || func_L01_00519600(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_L01_001E2449) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A250 */

/* localdecomp:start func_L01_0051A320 */
extern s32 D_L01_001DC1E0_0051A320;
extern void func_003EDB78();

/* Reads the element's position into the two outputs if it is a text element. Returns 1 then,
   else 0. */
s32 func_L01_0051A320(u8 *element, u32 x_out, void *y_out) {
    if ((*(VT_0051A320 **)(element + 8))->isA(element, D_L01_001DC1E0_0051A320)) {
        func_003EDB78(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A320 */

/* localdecomp:start func_L01_0051A388 */

extern u8 D_L01_001E244A;
extern void *func_L01_00519680(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that func_L01_00519680 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051A388(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || func_L01_00519680(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_L01_001E244A) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A388 */
