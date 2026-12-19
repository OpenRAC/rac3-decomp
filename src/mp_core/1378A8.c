#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct { u8 data[0x38]; } Record;
extern void func_001378A8(void *, void *, Record *, void *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x28];
    s32 kind;
    s32 code;
    s32 type;
    u8 pad34[0x04];
} Record_1378A8;

typedef struct {
    s32 lower;
    s32 upper;
    const char *text;
    void (*format)(char *, s32, const char *, Record_1378A8 *, s32 *);
} RangeEntry_1378A8;

extern RangeEntry_1378A8 *D_0019FBE0;
extern RangeEntry_1378A8 *D_0019FBE4;
extern RangeEntry_1378A8 *D_0019FBE8;
extern RangeEntry_1378A8 *func_00137820(s32, RangeEntry_1378A8 *);
extern void func_0011D534(void *, s32, s32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_001378A8 */
void func_001378A8(void *buffer, void *length, Record *record, void *data) {
    char *dst = buffer;
    s32 size = (s32)length;
    Record_1378A8 *rec = (Record_1378A8 *)record;
    s32 *work = data;
    RangeEntry_1378A8 *entry = 0;
    s32 code = 0;

    if (dst == 0 || size == 0)
        return;
    switch (rec->kind) {
    case 2:
        code = work[0];
        break;
    case 3:
        code = work[0] == 0x12E ? work[1] : work[0];
        break;
    case 4:
        code = work[0] == 0x12E ? work[1] : work[0];
        break;
    }
    if (code != 0 && rec->type > 0 && rec->type < 4)
        entry = func_00137820(code, D_0019FBE4);
    if (rec->code != 0)
        entry = func_00137820(rec->code, D_0019FBE0);
    if (entry == 0)
        entry = func_00137820(rec->type, D_0019FBE8);
    func_0011D534(dst, 0, size);
    if (entry != 0) {
        if (entry->format != 0)
            entry->format(dst, size, entry->text, rec, work);
        else
            func_00120D28(dst, entry->text, size);
    }
}
/* localdecomp:end func_001378A8 */
