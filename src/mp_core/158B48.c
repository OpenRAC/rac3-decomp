#include "common.h"
#include "structs/mp_upnp.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00158C28(XmlParser **, s32, u32);
extern s32 func_00158ED0(XmlParser *);
/* --- end of declarations from other files --- */

extern const char D_001B8650[];
extern char *func_00120D28(char *, const char *, u32);
extern char *func_00120EE8(const char *, const char *);
extern s32 func_00152150(void *, unsigned long);
extern void func_00157430(const char *, const char **, XmlParser *);
extern void func_00157578(const char *, XmlParser *);
extern void func_001575F0(const char *, u32, XmlParser *);
extern void func_00157E70(const char *, const char **, XmlParser *);
extern void func_00158000(const char *, XmlParser *);
extern void func_00158050(const char *, u32, XmlParser *);
extern void func_001584F8(const char *, const char **, XmlParser *);
extern void func_00158768(const char *, XmlParser *);
extern void func_001587B8(const char *, u32, XmlParser *);
extern void func_00158848(const char *, const char **, XmlParser *);
extern void func_00158AD0(const char *, XmlParser *);

/* localdecomp:start func_00158B48 */
/* Append the name and value of a SOAP response field. */
void func_00158B48(const char *text, u32 length, XmlParser *parser) {
    SoapFields *fields = parser->buffer;
    char *name;

    if (parser->failed || !length || *text == ' ') {
        return;
    }
    name = func_001573C8(parser->stack, parser->used);
    if (func_00120EE8(D_001B8650, parser->element)) {
        func_00120D28(fields->names[fields->count], name, 256);
        func_00120D28(fields->values[fields->count], text, length);
        fields->values[fields->count][length] = 0;
        fields->count++;
    }
}
/* localdecomp:end func_00158B48 */

/* localdecomp:start func_00158C28 */
/* Choose the result layout and XML callbacks, sharing the failure cleanup. */
s32 func_00158C28(XmlParser **out, s32 mode, u32 capacity) {
    XmlParser *parser = 0;
    s32 status = 0;
    s32 result;

    if (!out) {
        return 5;
    }
    do {
        if (func_00152150(&parser, sizeof(XmlParser))) {
            status = 3;
            break;
        }
        result = func_00158FC0(&parser->session, 0, capacity);
        if (!parser->session || result) {
            status = 3;
            break;
        }
        parser->mode = mode;
        func_00159298(parser->session, (s32)parser);
        switch (mode) {
        case 0:
            if (func_00152150(&parser->buffer, sizeof(DeviceDescription))) {
                status = 3;
                break;
            }
            func_001592F0(parser->session, (s32)func_00157430);
            func_00159348(parser->session, (s32)func_00157578);
            func_001593A0(parser->session, 0, func_001575F0);
            break;
        case 8:
            if (func_00152150(&parser->buffer, sizeof(u32))) {
                status = 3;
                break;
            }
            func_001592F0(parser->session, (s32)func_00157E70);
            func_00159348(parser->session, (s32)func_00158000);
            func_001593A0(parser->session, 0, func_00158050);
            break;
        case 7:
            if (func_00152150(&parser->buffer, sizeof(u32))) {
                status = 3;
                break;
            }
            func_001592F0(parser->session, (s32)func_00157E70);
            func_00159348(parser->session, (s32)func_00158000);
            func_001593A0(parser->session, 0, func_00158050);
            break;
        case 10:
            if (func_00152150(&parser->buffer, 256)) {
                status = 3;
                break;
            }
            func_001592F0(parser->session, (s32)func_001584F8);
            func_00159348(parser->session, (s32)func_00158768);
            func_001593A0(parser->session, 0, func_001587B8);
            break;
        case 11:
            if (func_00152150(&parser->buffer, sizeof(SoapFields))) {
                status = 3;
                break;
            }
            func_001592F0(parser->session, (s32)func_00158848);
            func_00159348(parser->session, (s32)func_00158AD0);
            func_001593A0(parser->session, 0, func_00158B48);
            break;
        default:
            status = 6;
            break;
        }
        if (!status) {
            *out = parser;
            return 0;
        }
    } while (0);
    func_00158ED0(parser);
    return status;
}
/* localdecomp:end func_00158C28 */
