#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const char *D_001A2860;
extern const char *D_001A2864;
extern const char *D_001A2868;
extern const char D_001B80D0[];
extern const char D_001B8608[];
extern const char D_001B8618[];
extern const char D_001B8650[];
extern u32 func_00120884(const char *);
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);
extern char *func_00120EE8(const char *, const char *);

/* localdecomp:start func_00158848 */
/* Check the action response namespace before collecting the fields. */
void func_00158848(const char *name, const char **attrs, XmlParser *parser) {
    u32 i;
    const char *local;

    if (parser->failed) {
        return;
    }
    if (!func_001572B0(parser->stack, &parser->used, name)) {
        parser->failed = 1;
    }
    local = name;
    while (*local != ':') {
        local++;
    }
    local++;
    if (!func_00120B70(D_001B8608, local, 256)) {
        for (i = 0; attrs[i]; i++) {
            switch (i) {
            case 0:
                if (func_00120B70(D_001B80D0, attrs[i], 5)) {
                    parser->failed = 1;
                }
                break;
            case 1:
                if (func_00120B70(D_001A2860, attrs[1], 256)) {
                    parser->failed = 1;
                }
                break;
            case 2:
                local = attrs[2];
                while (*local != ':') {
                    local++;
                }
                local++;
                if (func_00120B70(D_001B8618, local, 256)) {
                    parser->failed = 1;
                }
                break;
            case 3:
                if (func_00120B70(D_001A2864, attrs[3], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    } else if (func_00120EE8(D_001B8650, name)) {
        s32 idx;

        func_00120D28(parser->element, name, 256);
        for (idx = 0; attrs[idx]; idx++) {
            switch (idx) {
            case 1:
                if (func_00120B70(D_001B80D0, attrs[1], 5)) {
                    parser->failed = 1;
                }
                break;
            case 2:
                if (func_00120B70(D_001A2868, attrs[2], func_00120884(D_001A2868))) {
                    parser->failed = 1;
                }
                break;
            }
        }
    }
}
/* localdecomp:end func_00158848 */
