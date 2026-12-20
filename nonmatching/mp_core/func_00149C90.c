/* PAL mp_core near miss for src/mp_core/149C90.c, flags `@ee296 @newas -O2 -G0` (the profile of every
 * matched range around it; the file's row still has the untested default). 49 differing words
 * (tools/check.py). The thread that drains the record ring: types 1 and 3 are handled and released,
 * 6-8 and 13 are kept (the record notes where it sits in the ring) and handed on, the rest are
 * released (func_00148460). Retail's jump table covers types 0-13, hence `case 0`. The function
 * returns the ring call's result (retail moves it to $v0), so a match needs the callers' externs
 * (161108.c, 149F88.c, 149840.c) changed from void to s32.
 * What differs: retail keeps the record pointer in $a1 from its load to the end of the iteration:
 * the type read, the stores into the kept records and the argument moves of func_0014A1E8 and
 * func_0014A230 (in their delay slots) all use it, and only the calls after the stores reload it
 * from the stack. Here gcse copies it into $a0 at the null test (`move $a0, $a1` in the beqz slot),
 * the stores through `data` reload it after each store, and the out-of-range branch becomes a beql.
 * A local pointer for the stores (before the switch or per case), the type held as RingRecord or
 * u8, -fno-gcse and either aliasing flag were tried: 59 to 80 words. */
#include "common.h"

typedef struct {
    u32 type;
} RingRecord_149C90;

typedef struct {
    u32 type;
    u8 pad04[0x14];
    void *record;
    void *wrap;
    s32 length;
    s32 wrapLength;
} PendingRecord_149C90;

typedef struct {
    u32 type;
    u8 pad04[0x10];
    void *record;
    void *wrap;
    s32 length;
    s32 wrapLength;
} StateRecord_149C90;

extern void *D_001A1B28;
extern void *D_001A1B2C;
extern void func_001481C8(void *);
extern s32 func_001483A0(void *, void *, void *, void *, void *);
extern s32 func_00148460(void *, void *, s32);
extern s32 func_0014A1E8(void *);
extern s32 func_0014A230(void *);
extern s32 func_0014A280(void *);
extern s32 func_0014A338(void *);

s32 func_00149C90(void *arg) {
    RingRecord_149C90 *data;
    s32 length;
    void *wrap;
    s32 wrapLength;
    s32 result;

    data = 0;
    wrap = 0;
    length = 0;
    wrapLength = 0;
    func_001481C8(D_001A1B2C);
    for (;;) {
        result = func_001483A0(D_001A1B28, &data, &length, &wrap, &wrapLength);
        if (data == 0 || length <= 0) {
            return result;
        }
        switch (data->type) {
        case 0:
            break;
        case 1:
            func_0014A1E8(data);
            break;
        case 3:
            func_0014A230(data);
            break;
        case 6:
        case 7:
        case 8:
            ((PendingRecord_149C90 *)data)->record = data;
            ((PendingRecord_149C90 *)data)->wrap = wrap;
            ((PendingRecord_149C90 *)data)->length = length;
            ((PendingRecord_149C90 *)data)->wrapLength = wrapLength;
            func_0014A280(data);
            continue;
        case 13:
            ((StateRecord_149C90 *)data)->record = data;
            ((StateRecord_149C90 *)data)->wrap = wrap;
            ((StateRecord_149C90 *)data)->length = length;
            ((StateRecord_149C90 *)data)->wrapLength = wrapLength;
            func_0014A338(data);
            continue;
        }
        func_00148460(D_001A1B28, data, (s32)wrap);
    }
}
