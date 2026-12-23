#include "common.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067BC58 */
/*
 * range_table_find: Searches the first n entries of a table of 16-byte records for the one
 * whose range [lo, hi] (two s16 at its start) contains key. Returns that record, or 0.
 */
typedef struct S_0067BC58 {
    s16 lo;
    s16 hi;
    u8 pad[12];
} S_0067BC58;

S_0067BC58 *func_L39_0067BC58(s32 key, S_0067BC58 *table, u32 n) {
    u32 index;
    S_0067BC58 *found = 0;
    for (index = 0; index < n; index++, table++) {
        if (table->lo <= key && key <= table->hi) {
            found = table;
            break;
        }
    }
    return found;
}
/* localdecomp:end func_L39_0067BC58 */

/* localdecomp:start func_L39_0067BCA8 */
/*
 * Fills the 0x190-byte text record out for the item a (type 6 or 7, with a key). The type picks
 * the range table (D_L39_004AD890, 8 entries, or D_L39_004AD910, 11 entries); range_table_find
 * gives the record for the key. Three texts come from the record's three text numbers
 * (func_00381FF0, or an empty string for -1): the first is formatted with the key into 0x50
 * bytes, the others are copied into 0xA0 bytes at +0x50 and +0xF0. With no record it copies
 * text 0x11B1 to out. The ASSERT requires type 6 or 7.
 */
#include "assert.h"

typedef struct S_0067BCA8_E {
    s16 lo;
    s16 hi;
    s32 text_0;
    s32 text_1;
    s32 text_2;
} S_0067BCA8_E;

typedef struct S_0067BCA8_A {
    s32 type;
    s32 key;
} S_0067BCA8_A;

extern S_0067BC58 D_L39_004AD890[];
extern S_0067BC58 D_L39_004AD910[];
extern char D_L39_00246780[];
extern char *func_00381FF0(s32);
extern s32 func_0011FFA8(char *, s32, const char *, ...);
extern void func_00120D28(char *, char *, s32);
extern s32 func_001206F4(void *, char *);


void func_L39_0067BCA8(S_0067BCA8_A *item, char *out) {
    S_0067BCA8_E *range = 0;
    ASSERT(item->type == 6 || item->type == 7);

    if (item->type == 6) {
        range = (S_0067BCA8_E *)func_L39_0067BC58(item->key, D_L39_004AD890, 8);
    } else if (item->type == 7) {
        range = (S_0067BCA8_E *)func_L39_0067BC58(item->key, D_L39_004AD910, 11);
    }
    if (range != 0) {
        func_0011FFA8(out, 0x50, range->text_0 != -1 ? func_00381FF0(range->text_0) : D_L39_00246780, item->key);
        out[0x4F] = 0;
        func_00120D28(out + 0x50, range->text_1 != -1 ? func_00381FF0(range->text_1) : D_L39_00246780, 0xA0);
        out[0xEF] = 0;
        func_00120D28(out + 0xF0, range->text_2 != -1 ? func_00381FF0(range->text_2) : D_L39_00246780, 0xA0);
        out[0x18F] = 0;
    } else {
        func_001206F4(out, func_00381FF0(0x11B1));
    }
}
/* localdecomp:end func_L39_0067BCA8 */
