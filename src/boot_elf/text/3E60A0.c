#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* declarations of 3E5C60.c's earlier functions */
extern s32 func_003E6730();
extern s32 func_003E74D0();

extern s32 D_001D96D0[];
extern s32 func_003E74D0();
extern void func_003E74C0();
/* localdecomp:start func_003E60A0 */
typedef struct { u8 pad[0x10]; s32 (*isA)(void *, s32); } VT_003E60A0;
typedef struct { u8 pad[8]; VT_003E60A0 *vt; } O_003E60A0;
/* Puts the element with the given id into empty root slot number slot (under 35) of the context
   and takes a reference on it. Returns 0 if the slot is taken or there is no such element of the
   base element type. */
s32 func_003E60A0(s32 *context_ref, u32 slot, s32 id) {
    s32 *entry;
    O_003E60A0 *found;
    O_003E60A0 *element;
    if (slot < 0x23) {
        if (*(s32 *)(slot * 4 + *context_ref + 0x50) == 0) {
            found = (O_003E60A0 *)func_003E6730(context_ref, id);
            if (found != 0 && found->vt->isA(found, D_001D96D0[0]) != 0) element = found; else element = 0;
            if (element != 0) {
                entry = (s32 *)(slot * 4 + *context_ref); entry += 0x14;
                if (*entry != 0) func_003E74D0(*entry);
                *entry = (s32)element;
                func_003E74C0(element);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_003E60A0 */
