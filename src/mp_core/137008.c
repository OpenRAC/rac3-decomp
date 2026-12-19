#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 data[0xC8];
} Entry;
typedef struct {
    s32 count;
    u8 pad[0x2C];
} EntryTable;
extern const char D_001B5270[];
extern const char D_001B5380[];
extern const char D_001B5398[];
extern const char D_001B53A8[];
extern void func_00128BF0(const char *, ...);
typedef struct {
    u8 *buffer;
    u8 pad04[12];
    char name[256];
    char options[112];
} RpcRequest;
extern RpcRequest D_001CA840;
extern u8 D_001CA9C0[];
extern s32 D_001CA9EC;
extern const char D_001B52D8[], D_001B5328[], D_001B5358[], D_001B5418[];

extern void func_00126C58(void *, void *);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start func_00137008 */
Entry *func_00137008(EntryTable *table, s32 index) {
    if (table == 0 || table->count == 0) {
        func_00128BF0(D_001B5270, D_001B5380);
        func_00128BF0(D_001B5398);
        return 0;
    }
    if (index <= 0 || index > table->count) {
        func_00128BF0(D_001B5270, D_001B5380);
        func_00128BF0(D_001B53A8, index);
        return 0;
    }
    return &((Entry *)(table + 1))[index - 1];
}
/* localdecomp:end func_00137008 */

/* localdecomp:start func_001370B8 */
s32 func_001370B8(const char *name, const char *options, u8 *buffer) {
    RpcRequest *request = &D_001CA840;
    if (!D_001CA9EC) {
        func_00128BF0(D_001B5270, D_001B5418);
        func_00128BF0(D_001B52D8);
        return -1;
    }
    if ((u32)buffer & 0x3F) {
        func_00128BF0(D_001B5270, D_001B5418);
        func_00128BF0(D_001B5358, buffer, 64);
        return -22;
    }
    func_00126C58(buffer, buffer + 0x133F);
    request->buffer = buffer;
    func_00120D28(request->name, name, 255);
    func_00120D28(request->options, options, 111);
    func_00129E18(D_001CA9C0, 2, 0, request, sizeof(*request), request, 4, 0, 0);
    func_00128BF0(D_001B5270, D_001B5418);
    func_00128BF0(D_001B5328, request->buffer);
    return (s32)request->buffer;
}
/* localdecomp:end func_001370B8 */
