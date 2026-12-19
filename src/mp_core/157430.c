#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const char *D_001A2824;
extern const char D_001B80C8[];
extern const char D_001B80D0[];
extern const char D_001B80D8[];
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_00157430 */
/* Check the device namespace and track the current element. */
void func_00157430(const char *name, const char **attrs, XmlParser *parser) {
    u32 i;

    if (parser->failed) {
        return;
    }
    if (!func_001572B0(parser->stack, &parser->used, name)) {
        parser->failed = 1;
    }
    if (!func_00120B70(D_001B80C8, name, 256)) {
        for (i = 0; attrs[i]; i++) {
            switch (i) {
            case 0:
                if (func_00120B70(D_001B80D0, attrs[0], 256)) {
                    parser->failed = 1;
                }
                break;
            case 1:
                if (func_00120B70(D_001A2824, attrs[1], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    } else if (!func_00120B70(D_001B80D8, name, 256)) {
        func_00120D28(parser->element, name, 256);
    }
}
/* localdecomp:end func_00157430 */
