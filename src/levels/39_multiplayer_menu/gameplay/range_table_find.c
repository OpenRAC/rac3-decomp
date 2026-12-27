#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"


/* localdecomp:start func_L39_0067BC58 */
typedef struct RangeRecord {
    s16 lo;
    s16 hi;
    u8 pad[12];
} RangeRecord;

/*
 * Returns the first range that holds `key`, or 0. Searches the first n entries of a table of
 * 16-byte records for the one whose range [lo, hi] (two s16 at its start) contains key.
 */
RangeRecord *range_table_find(s32 key, RangeRecord *table, u32 n) {
    u32 index;
    RangeRecord *found = 0;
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
 * Three texts come from the record's three text numbers (`text_get`, or an empty string for -1):
 * the first is formatted with the key into 0x50 bytes, the others are copied into 0xA0 bytes.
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

extern RangeRecord mp_dnas_error_ranges_type6[];
extern RangeRecord mp_dnas_error_ranges_type7[];
extern char mp_dnas_missing_text[];
extern char *text_get(s32);
extern s32 mp_snprintf(struct MpDnasErrorRecord *, s32, const char *, ...);
extern void mp_strncpy(char *, char *, s32);
extern s32 mp_strcpy(void *, char *);


/*
 * Writes the text for a DNAS error into `out`. Fills the 0x190-byte text record out for the item a
 * (type 6 or 7, with a key). The type picks the range table (`mp_dnas_error_ranges_type6`, 8
 * entries, or `mp_dnas_error_ranges_type7`, 11 entries); range_table_find gives the record for the
 * key.
 */
void mp_dnas_error_text(S_0067BCA8_A *item, struct MpDnasErrorRecord *out) {
    S_0067BCA8_E *range = 0;
    ASSERT(item->type == 6 || item->type == 7);

    if (item->type == 6) {
        range = (S_0067BCA8_E *)range_table_find(item->key, mp_dnas_error_ranges_type6, 8);
    } else if (item->type == 7) {
        range = (S_0067BCA8_E *)range_table_find(item->key, mp_dnas_error_ranges_type7, 11);
    }
    if (range != 0) {
        mp_snprintf(out, 0x50, range->text_0 != -1 ? text_get(range->text_0) : mp_dnas_missing_text, item->key);
        out->unk_4F = 0;
        mp_strncpy(out->unk_50, range->text_1 != -1 ? text_get(range->text_1) : mp_dnas_missing_text, 0xA0);
        out->unk_EF = 0;
        mp_strncpy(out->unk_F0, range->text_2 != -1 ? text_get(range->text_2) : mp_dnas_missing_text, 0xA0);
        out->unk_18F = 0;
    } else {
        mp_strcpy(out, text_get(0x11B1));
    }
}
/* localdecomp:end func_L39_0067BCA8 */
