#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 mp_get_string(s32 id);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_find_string_index */
extern void *mp_string_directory;
extern struct MpStringTableInfo mp_string_table_info[];
__asm__(".extern mp_string_directory, 16");
typedef struct {
    /* 0x00 */ s32 text;
    /* 0x04 */ s32 key;
    /* 0x08 */ s32 reserved08;
    /* 0x0C */ s32 reserved0C;
} StringEntry;

/*
 * Return the first directory index matching key, or -1 when the language table has no such entry.
 */
s32 mp_find_string_index(s32 key)
{
    s32 found = -1;
    s32 index;
    for (index = 0; index < mp_string_table_info[0].count; index++) {
        if (((StringEntry *)mp_string_directory)[index].key == key) {
            found = index;
            break;
        }
    }
    return found;
}
/* localdecomp:end mp_find_string_index */

/* localdecomp:start mp_get_string */
extern s32 mp_find_string_index(s32);
__asm__(".extern mp_string_directory, 16");
extern char mp_fallback_string;
__asm__(".extern mp_fallback_string, 1");
/* Return the address of the localized text for id. Missing ids use the shared fallback string. */
s32 mp_get_string(s32 id) {
    s32 text;
    s32 entry = mp_find_string_index(id);
    text = (s32)&mp_fallback_string;
    if (entry >= 0) { entry <<= 4; entry += (s32)mp_string_directory; text = *(s32 *)entry; }
    return text;
}
/* localdecomp:end mp_get_string */
