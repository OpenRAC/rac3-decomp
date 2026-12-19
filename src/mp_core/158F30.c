#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00158F30(XmlParser *parser, const char *data, u32 length, s32 finalChunk);
/* --- end of declarations from other files --- */

extern s32 func_00159208(XmlSession *, const char *, u32, s32);

/* localdecomp:start func_00158F30 */
s32 func_00158F30(XmlParser *parser, const char *data, u32 length, s32 finalChunk) {
    if (!parser) {
        return 5;
    }
    return func_00159208(parser->session, data, length, finalChunk) != 0;
}
/* localdecomp:end func_00158F30 */
