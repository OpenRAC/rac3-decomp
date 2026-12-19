/* Near miss of func_0015B640 (src/mp_core/159460.c), flags @ee296 @eeas -O2 -G0 (the file's
   line): 92 diff (tools/check.py --target mp_core).
   What differs: retail's two whitespace loops are rotated (`if (*s) do ... while (*s)`), test
   *start with lb and reload it with lbu + sll/sra (a (char) of a u8 load) inside an if-chain
   of beql to the increment, with the four constants loaded before each loop; the trailing
   loop is rotated the same way. This C keeps the loop tests at the top (a `b` to the test)
   and hoists the constants. Tried: while (*start) with an if/else-break body and a char
   local (118), for loops with a != chain and break (92), a static inline is-space helper
   (123), and (draft notes) || in the loop condition, a (u8 *) load. */
#include "structs/mp_dme_item.h"

typedef struct XmlHeap XmlHeap;

typedef struct XmlNode {
    s32 type;
    char *name;
    u32 length;
    char *attributes[64];
    char *text;
} XmlNode;

typedef struct XmlTextParser {
    u8 pad0000[0x8414];
    char text[0x800];
    u32 textLength;
} XmlTextParser;

extern char D_001B8690[];
extern char D_001B86C8[];
extern char D_001B8750[];
extern char D_001B8A60[];
extern const char D_001B87E0[];
extern s32 func_0011E718(const char *, ...);
extern s32 func_00159460(XmlHeap *heap, void **out, u32 size);
extern u32 func_00120884(const char *);
extern char *func_001206F4(char *, const char *);
s32 func_0015B640(XmlTextParser *parser, XmlNode *node)
{
    char *start = parser->text;
    char *end;
    u32 i;
    s32 status;

    if (!node) {
        func_0011E718(D_001B8690, D_001B86C8, 1262, D_001B8A60);
        return 3;
    }
    if (!parser) {
        func_0011E718(D_001B8690, D_001B86C8, 1263, D_001B8750);
        return 3;
    }
    parser->text[parser->textLength] = 0;
    while (*start && (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n')) {
        start++;
    }
    for (end = &parser->text[parser->textLength - 1];
         start < end && (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n'); end--) {
        *end = 0;
    }
    for (i = 0; i < 64; i++) {
        if (node->attributes[i] == 0) {
            status = func_00159460((XmlHeap *)parser, &node->attributes[i], func_00120884(start) + 1);
            if (status) {
                func_0011E718(D_001B8690, D_001B86C8, 1296, D_001B87E0);
                return status;
            }
            func_001206F4(node->attributes[i], start);
            break;
        }
    }
    parser->textLength = 0;
    parser->text[0] = 0;
    return 0;
}
