#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const char D_001B8650[];
extern s32 func_00157330(char *, u32 *, const char *);
extern char *func_00120EE8(const char *, const char *);

/* localdecomp:start func_00158AD0 */
void func_00158AD0(const char *name, XmlParser *parser) {
    if (parser->failed != 0) {
        return;
    }
    if (func_00157330(parser->stack, &parser->used, name) == 0) {
        parser->failed = 1;
    }
    if (func_00120EE8(D_001B8650, name) != 0) {
        parser->element[0] = 10;
    }
}
/* localdecomp:end func_00158AD0 */
