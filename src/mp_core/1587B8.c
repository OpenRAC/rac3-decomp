#include "structs/mp_upnp.h"
#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern const char D_001B8648[];
extern s32 func_00120B70(const char *, const char *, u32);
extern char *func_00120D28(char *, const char *, u32);

/* localdecomp:start func_001587B8 */
void func_001587B8(const char *text, u32 length, XmlParser *parser) {
    void *ctx = parser->buffer;

    if (parser->failed != 0) {
        return;
    }
    if (length == 0) {
        return;
    }
    if (*text == ' ') {
        return;
    }
    if (func_00120B70(func_001573C8(parser->stack, parser->used), D_001B8648, 0x100) == 0) {
        func_00120D28(ctx, text, length);
    }
}
/* localdecomp:end func_001587B8 */
