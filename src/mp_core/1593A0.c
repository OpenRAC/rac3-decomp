#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start func_001593A0 */
typedef struct { u8 pad0[0x8C1C]; void *onStart; u8 pad1[0xC]; void *onEnd; } XmlCallbacks_1593A0;
extern const char D_001B8690[], D_001B86C8[], D_001B87D0[];
extern s32 func_0011E718(const char *format, ...);

/* Sets the parser's start and end callbacks; 3 for a null session. */
s32 func_001593A0(XmlCallbacks_1593A0 *session, void *onStart, void *onEnd)
{
    /* FAKEMATCH: register pins: retail copies session to $v1 and onEnd to $v0 at entry and sets
       the return value only after the stores; every plain form keeps session in $a0 or hoists
       the 0 into $v0 (10 to 25 diffs). */
    register XmlCallbacks_1593A0 *s __asm__("$3") = session;
    /* FAKEMATCH: see above. */
    register void *end __asm__("$2") = onEnd;

    if (!session) {
        func_0011E718(D_001B8690, D_001B86C8, 374, D_001B87D0);
        return 3;
    }
    s->onStart = onStart;
    s->onEnd = end;
    return 0;
}
/* localdecomp:end func_001593A0 */
