#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
typedef struct { u8 data[0x38]; } Record;
extern void func_00137BA0(void *, Record *, void *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00137BA0 */
typedef struct {
    u8 pad00[0x28];
    s32 kind;
    s32 code;
    s32 type;
    u8 pad34[0x04];
} Record_137BA0;

typedef struct {
    const char *name;
    enum { REPLY_ERROR = 0x12D, REPLY_USE_DETAIL = 0x12E } value;
    s32 code;
} ErrorName_137BA0;

/* Both replies start with the status pair read by func_001378A8. Kind 3
   carries several strings, while kind 4 has one message at offset 8. */
typedef struct {
    s32 status;
    s32 detail;
    char message[0x80];
} Reply_137BA0;

typedef struct {
    s32 status;
    s32 detail;
    u8 pad08[4];
    char name[0x20];
    u8 pad2c[0xE0];
    char message[0x50];
    char extra[0x20];
    char description[0x80];
} Detail_137BA0;

extern ErrorName_137BA0 D_001B5940[];
extern const char D_001B5A10[], D_001B5A18[], D_001B5A20[], D_001B5A30[], D_001B5A40[];
extern const char D_001B5A50[], D_001B5A60[], D_001B5A70[], D_001B5A78[], D_001B5A88[];
extern void *func_0011D534(void *, s32, u32);
extern u32 func_00120884(const char *);
extern char *func_00120420(const char *, s32);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_00120B70(const char *, const char *, u32);
extern s32 func_001205B0(const char *, const char *);

void func_00137BA0(void *buffer, Record *record, void *data) {
    char *text = buffer;
    Record_137BA0 *rec = (Record_137BA0 *)record;
    Reply_137BA0 *reply = data;
    Detail_137BA0 *extended = data;
    char *word;
    ErrorName_137BA0 *entry;

    func_0011D534(data, 0, sizeof(Detail_137BA0));
    if (func_00120884(text) == 0)
        return;
    word = func_00120420(text, ' ');
    word = word ? word + 1 : 0;
    if (rec->kind == 3) {
        func_00120D28(extended->message, text, 0x50);
        func_00120D28(extended->name, text + 0x50, 0x20);
        func_00120D28(extended->extra, text + 0x50, 0x20);
        func_00120D28(extended->description, text + 0x80, 0x80);
    } else if (rec->kind == 4) {
        func_00120D28(reply->message, text + 0x80, 0x80);
    }
    if (func_00120B70(text, D_001B5A10, 5) == 0) {
        if (func_001205B0(word, D_001B5A18) == 0)
            rec->code = -0x194;
        else if (func_001205B0(word, D_001B5A20) == 0)
            rec->code = -0x191;
        else if (func_001205B0(word, D_001B5A30) == 0)
            rec->code = -0x191;
        else if (func_001205B0(word, D_001B5A40) == 0)
            rec->code = -0x191;
        else if (func_001205B0(word, D_001B5A50) == 0)
            rec->code = -0x192;
        else
            rec->code = -0x1F3;
        reply->status = REPLY_ERROR;
        return;
    }
    if (func_001205B0(text, D_001B5A60) == 0) {
        rec->code = -0x12E;
        return;
    }
    for (entry = D_001B5940; entry->name != 0; entry++) {
        if (func_001205B0(word, entry->name) == 0) {
            if (func_00120B70(text, D_001B5A70, 5) == 0) {
                if (rec->kind == 3)
                    extended->status = entry->value;
                else
                    reply->status = entry->value;
                reply->detail = entry->value;
                return;
            }
            if (func_00120B70(text, D_001B5A78, 10) == 0 || func_00120B70(text, D_001B5A88, 7) == 0)
                rec->code = entry->code;
            return;
        }
    }
}
/* localdecomp:end func_00137BA0 */
TEXT_FILL(1);
