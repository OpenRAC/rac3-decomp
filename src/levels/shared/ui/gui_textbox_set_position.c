#include "common.h"

typedef struct { s32 key; s32 val; } E;
typedef struct { s32 pad; s32 n; E e[3]; } T;
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_E;

typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_3E6108;

/* localdecomp:start func_L01_0051AD70 */
extern s32 func_L01_0051AD70(void *, s32, void *);

extern s32 D_L01_001E2455;
extern s32 func_L01_00519C10();
/* Adds a handler under a key to the 3-entry table that func_L01_00519C10 searches, in the first
   empty or removed slot of the probe sequence. Returns 0 if the table is full or already has the
   key. */
s32 func_L01_0051AD70(void *table_ptr, s32 key, void *handler) {
    T *table = table_ptr;
    if (table->n < 3) {
        if (func_L01_00519C10() == 0) {
            s32 i;
            for (i = 0; i < 3; i++) {
                s32 home = (u32)key % 3; s32 step = key & 1;
                s32 slot = (u32)(home + i * (step + 1)) % 3;
                if (table->e[slot].val == 0 || table->e[slot].val == (s32)&D_L01_001E2455) {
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
/* localdecomp:end func_L01_0051AD70 */

/* localdecomp:start func_L01_0051AE48 */
extern s32 func_L01_0051AE48(u8 *p, f32 a, f32 b);

extern s32 D_L01_001DC210_0051AE48[];
extern void func_003EDB68(void *, f32, f32);
/* Sets the element's position (+0x10, +0x14) if it is a text block element. Returns 1 then, else
   0. */
s32 func_L01_0051AE48(u8 *element, f32 x, f32 y) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC210_0051AE48[0])) {
        func_003EDB68(element, x, y);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AE48 */

/* localdecomp:start func_L01_0051AEB8 */
extern s32 func_L01_0051AEB8(u8 *p, s32 a, s32 b);
extern void func_003EDB78_0051AEB8();
extern s32 D_L01_001DC210;

/* Reads the element's position into the two outputs if it is a text block element. Returns 1
   then, else 0. */
s32 func_L01_0051AEB8(u8 *element, s32 x_out, s32 y_out) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC210)) {
        func_003EDB78_0051AEB8(element, x_out, y_out);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AEB8 */

/* localdecomp:start func_L01_0051AF20 */
extern s32 func_L01_0051AF20(u8 *p, s32 a);
extern s32 D_L01_001DC210;

extern void func_003F09C8(void *, s32);
/* Sets the element's string (kept by pointer), restarting the block if it needs to if it is a
   text block element. Returns 1 then, else 0. */
s32 func_L01_0051AF20(u8 *element, s32 text) {
    if ((*(VT_E **)(element + 8))->isA(element, D_L01_001DC210)) {
        func_003F09C8(element, text);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_0051AF20 */
