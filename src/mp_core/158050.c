#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct { const char *names[4]; } ServiceNames;
typedef struct { const char *names[26]; } ActionNames;

extern const char *D_001A2860;
extern const char *D_001A2864;
extern const char *D_001A286C;
extern const char D_001B80D0[];
extern const char D_001B80D8[];
extern const char D_001B82A8[];
extern const ServiceNames D_001B82C8;
extern const ActionNames D_001B8538;
extern const char D_001B8608[];
extern const char D_001B8618[];
extern const char D_001B8628[];
extern s32 func_00120B70(const char *, const char *, u32);
extern void func_001581E0(XmlParser *, const char *, u32);

/* localdecomp:start func_00158050 */
/* Validate the service version and process advertised action names. */
void func_00158050(const char *text, u32 length, XmlParser *parser) {
    ServiceNames fields;
    u32 i = 0;
    char *name;

    fields = D_001B82C8;
    if (parser->failed || !length || *text == ' ') {
        return;
    }
    name = func_001573C8(parser->stack, parser->used);
    for (; fields.names[i]; i++) {
        if (!func_00120B70(fields.names[i], name, 256)) {
            break;
        }
    }
    switch (i) {
    case 0:
        if (func_00120B70(D_001B80D8, parser->element, 256) || *text != '1') {
            parser->failed = 1;
        }
        break;
    case 1:
        if (func_00120B70(D_001B80D8, parser->element, 256) || *text != '0') {
            parser->failed = 1;
        }
        break;
    case 2:
        if (!func_00120B70(D_001B82A8, parser->element, 256)) {
            func_001581E0(parser, text, length);
            parser->element[0] = 0;
        }
        break;
    }
}
/* localdecomp:end func_00158050 */

/* localdecomp:start func_001581E0 */
/* Map the action name to the bit used by the selected WAN service. */
void func_001581E0(XmlParser *parser, const char *text, u32 length) {
    ActionNames actions;
    u32 *flags = 0;
    u32 i = 0;

    actions = D_001B8538;
    if (parser->mode == 8) {
        flags = parser->buffer;
    } else if (parser->mode == 7) {
        flags = parser->buffer;
    }
    for (; actions.names[i]; i++) {
        if (!func_00120B70(actions.names[i], text, length)) {
            break;
        }
    }
    switch (i) {
    case 0:
        *flags |= 1U << 0;
        break;
    case 1:
        *flags |= 1U << 1;
        break;
    case 2:
        *flags |= 1U << 2;
        break;
    case 3:
        *flags |= 1U << 3;
        break;
    case 4:
        *flags |= 1U << 4;
        break;
    case 5:
        *flags |= 1U << 5;
        break;
    case 6:
        *flags |= 1U << 6;
        break;
    case 7:
        *flags |= 1U << 7;
        break;
    case 8:
        *flags |= 1U << 8;
        break;
    case 9:
        *flags |= 1U << 9;
        break;
    case 10:
        *flags |= 1U << 10;
        break;
    case 11:
        *flags |= 1U << 11;
        break;
    case 12:
        *flags |= 1U << 12;
        break;
    case 13:
        *flags |= 1U << 13;
        break;
    case 14:
        *flags |= 1U << 14;
        break;
    case 15:
        *flags |= 1U << 15;
        break;
    case 16:
        *flags |= 1U << 16;
        break;
    case 17:
        *flags |= 1U << 17;
        break;
    case 18:
        *flags |= 1U << 18;
        break;
    case 19:
        *flags |= 1U << 19;
        break;
    case 20:
        *flags |= 1U << 20;
        break;
    case 21:
        *flags |= 1U << 21;
        break;
    case 22:
        *flags |= 1U << 22;
        break;
    case 23:
        *flags |= 1U << 23;
        break;
    case 24:
        *flags |= 1U << 24;
        break;
    }
}
/* localdecomp:end func_001581E0 */

/* localdecomp:start func_001584F8 */
/* Check the envelope and namespace of a state variable response. */
void func_001584F8(const char *name, const char **attrs, XmlParser *parser) {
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
    } else if (!func_00120B70(D_001B8628, name, 256)) {
        s32 idx;

        for (idx = 0; attrs[idx]; idx++) {
            switch (idx) {
            case 1:
                if (func_00120B70(D_001B80D0, attrs[1], 5)) {
                    parser->failed = 1;
                }
                break;
            case 2:
                if (func_00120B70(D_001A286C, attrs[2], 256)) {
                    parser->failed = 1;
                }
                break;
            }
        }
    }
}
/* localdecomp:end func_001584F8 */
