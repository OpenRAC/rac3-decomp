#include "common.h"

typedef struct { u32 key; void *val; } HE_8;
typedef struct { s32 f0; s32 n; HE_8 e[8]; } HT_8;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;
typedef struct { u8 b[16]; } V16_003E6F50;


/* localdecomp:start func_L01_0051AB78 */
extern s32 func_L01_0051AB78(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4);

extern s32 D_L01_001DC1E0_0051AB78;
extern V16_003E6F50 D_L01_001DC110;
/* Computes the element's bounds with D_L01_001DC110 as the parent rectangle and writes left,
   top, right and bottom to the four outputs if it is a text element. Returns 1 then, else 0. */
s32 func_L01_0051AB78(void *element, f32 *left_out, f32 *top_out, f32 *right_out, f32 *bottom_out) {
    V16_003E6F50 parent_rect;
    f32 rect[4];
    if ((*(s32 (**)(void *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x10))(element, D_L01_001DC1E0_0051AB78) != 0) {
        parent_rect = D_L01_001DC110;
        (*(s32 (**)(void *, void *, f32 *, s32))((u8 *)(*(void **)((u8 *)element + 8)) + 0x20))(element, &parent_rect, rect, 1);
        *left_out = rect[0];
        *top_out = rect[1];
        *right_out = rect[2];
        *bottom_out = rect[3];
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AB78 */

/* localdecomp:start func_L01_0051AC50 */

extern u8 D_L01_001E2451;
extern void *func_L01_00519A10(HT_8 *, u32);
/* Adds a handler under a key to the 8-entry table that func_L01_00519A10 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051AC50(HT_8 *table, u32 key, void *handler) {
    s32 probe;
    if (table->n >= 8 || func_L01_00519A10(table, key) != 0) return 0;
    for (probe = 0; probe < 8; probe++) {
        s32 slot = ((key & 7) + ((key % 7) * probe + probe)) & 7;
        void *occupant = table->e[slot].val;
        if (occupant == 0 || occupant == &D_L01_001E2451) {
            table->e[slot].val = handler;
            table->e[slot].key = key;
            table->n++;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0051AC50 */
