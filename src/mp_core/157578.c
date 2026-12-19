#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const char D_001B80E8[];
extern s32 func_00157330(char *, u32 *, const char *);
extern s32 func_00120B70(const char *, const char *, u32);

/* localdecomp:start func_00157578 */
void func_00157578(const char *name, XmlParser *parser) {
    if (parser->failed == 0) {
        if (func_00157330(parser->stack, &parser->used, name) == 0) {
            parser->failed = 1;
        }
        if (func_00120B70(D_001B80E8, name, 0x100) == 0) {
            parser->element[0] = 0;
        }
    }
}
/* localdecomp:end func_00157578 */
