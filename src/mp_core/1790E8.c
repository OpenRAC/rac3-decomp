#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_001790E8(char *, const char *);
/* --- end of declarations from other files --- */

extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_001790E8 */
void func_001790E8(char *record, const char *name) {
    func_00120D28(record + 0x10, name, 0x40);
    record[0x4F] = 0;
}
/* localdecomp:end func_001790E8 */
