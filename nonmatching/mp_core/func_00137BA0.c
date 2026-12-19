/* Near miss of func_00137BA0 (src/mp_core/137BA0.c, the only function of that file).
   Committed flags of 137BA0.c (-O2 -G8 -fopt-stack -mno-check-zero-division): 151 diff
   (tools/check.py --target mp_core). The retail code is ee-gcc 2.96's (daddu moves, `b; nop`,
   no $gp, $ra saved last): with @ee296 @newas -O2 -G0 on 137BA0.c's line it gives 3 diff.
   The flags line was not changed, as the function does not match either way.
   What differs (@ee296): in the found-entry arm retail loads entry->value once and stores it
   to work+0 and work+4 (`b` with the second store in its slot, then a `nop`); this C reloads
   it for the second store, as the store to work+0 may alias it. Writing the stores as one
   chain (w[1] = w[0] = v) drops the reload but gives work $s3 and rec $s4 (retail the
   reverse): 18 diff, also with the memset on `data`, or `work` declared first. The two
   identical kind == 3 / else arms are what leaves retail's dead `lw 0x28(rec)` and the hoisted
   constant 3 in $s7. Earlier tries (draft notes): a temp, w[1] = w[0], a struct type for
   work, const entries, memset on the parameter. */
#include "common.h"

typedef struct { u8 data[0x38]; } Record;

typedef struct {
    u8 pad00[0x28];
    s32 kind;
    s32 code;
    s32 type;
    u8 pad34[0x04];
} Record_137BA0;

typedef struct {
    const char *name;
    s32 value;
    s32 code;
} ErrorName_137BA0;

extern ErrorName_137BA0 D_001B5940[];
extern const char D_001B5A10[], D_001B5A18[], D_001B5A20[], D_001B5A30[], D_001B5A40[];
extern const char D_001B5A50[], D_001B5A60[], D_001B5A70[], D_001B5A78[], D_001B5A88[];
extern void func_0011D534(void *, s32, s32);
extern u32 func_00120884(const char *);
extern char *func_00120420(const char *, s32);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_00120B70(const char *, const char *, u32);
extern s32 func_001205B0(const char *, const char *);

void func_00137BA0(void *buffer, Record *record, void *data) {
    char *text = buffer;
    Record_137BA0 *rec = (Record_137BA0 *)record;
    u8 *work = data;
    char *word;
    ErrorName_137BA0 *entry;

    func_0011D534(work, 0, 0x1FC);
    if (func_00120884(text) == 0)
        return;
    word = func_00120420(text, ' ');
    word = word ? word + 1 : 0;
    if (rec->kind == 3) {
        func_00120D28((char *)work + 0x10C, text, 0x50);
        func_00120D28((char *)work + 0xC, text + 0x50, 0x20);
        func_00120D28((char *)work + 0x15C, text + 0x50, 0x20);
        func_00120D28((char *)work + 0x17C, text + 0x80, 0x80);
    } else if (rec->kind == 4) {
        func_00120D28((char *)work + 0x8, text + 0x80, 0x80);
    }
    if (func_00120B70(text, D_001B5A10, 5) == 0) {
        if (func_001205B0(word, D_001B5A18) == 0)
            rec->code = -0x194;
        else if (func_001205B0(word, D_001B5A20) == 0)
            rec->code = -0x191;
        else if (func_001205B0(word, D_001B5A30) == 0)
            rec->code = -0x191;
        else if (func_001205B0(word, D_001B5A40) == 0)
            rec->code = -0x191;
        else if (func_001205B0(word, D_001B5A50) == 0)
            rec->code = -0x192;
        else
            rec->code = -0x1F3;
        ((s32 *)work)[0] = 0x12D;
        return;
    }
    if (func_001205B0(text, D_001B5A60) == 0) {
        rec->code = -0x12E;
        return;
    }
    for (entry = D_001B5940; entry->name != 0; entry++) {
        if (func_001205B0(word, entry->name) == 0) {
            if (func_00120B70(text, D_001B5A70, 5) == 0) {
                if (rec->kind == 3)
                    ((s32 *)work)[0] = entry->value;
                else
                    ((s32 *)work)[0] = entry->value;
                ((s32 *)work)[1] = entry->value;
                return;
            }
            if (func_00120B70(text, D_001B5A78, 10) == 0 || func_00120B70(text, D_001B5A88, 7) == 0)
                rec->code = entry->code;
            return;
        }
    }
}
