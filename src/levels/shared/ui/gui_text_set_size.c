#include "common.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;

/* localdecomp:start func_L01_0051A4A8 */

extern u8 D_L01_001E2452;
extern void *func_L01_00519A90(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that func_L01_00519A90 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051A4A8(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || func_L01_00519A90(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_L01_001E2452) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051A4A8 */

/* localdecomp:start func_L01_0051A578 */
extern s32 func_L01_0051A578(u8 *p, f32 a, f32 b);
extern s32 D_L01_001DC1E0_0051A578[];

/* Sets the element's width and height if it is a text element. Returns 1 then, else 0. */
s32 func_L01_0051A578(u8 *element, f32 width, f32 height) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC1E0_0051A578[0])) {
        *(f32 *)(element + 0x18) = width;
        *(f32 *)(element + 0x1C) = height;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051A578 */
