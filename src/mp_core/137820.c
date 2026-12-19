#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct RangeEntry {
    s32 lower;
    s32 upper;
    const char *name;
    u8 pad[4];
} RangeEntry;
extern char D_001B5908[];
extern char D_001B5910[];
extern char D_001B5920[];
extern void func_00128BF0(const char *, ...);

/* localdecomp:start func_00137820 */
RangeEntry *func_00137820(s32 value, RangeEntry *entry) {
    while (entry->name != 0) {
        if (value >= entry->lower && value <= entry->upper) {
            return entry;
        }
        entry++;
    }
    func_00128BF0(D_001B5908, D_001B5910);
    func_00128BF0(D_001B5920, value);
    return 0;
}
/* localdecomp:end func_00137820 */
