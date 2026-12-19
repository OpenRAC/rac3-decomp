#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x24];
    s32 server;
    u8 pad28[0x04];
} RpcClient_136D58;

extern const char D_001B5260[], D_001B5270[], D_001B5278[], D_001B5288[], D_001B52A0[];
extern RpcClient_136D58 D_001CA9C0;
extern s32 D_001CA9E8;
extern s32 D_001CA9EC;
extern s32 func_0012C220(const char *);
extern void func_00128BF0(const char *, ...);
extern s32 func_00129C38(void *, s32, s32);
extern s32 func_00127108(s32);
extern s32 func_0012BF88(s32, s32, const char *, s32 *);
extern s32 func_0012C190(s32);

/* localdecomp:start func_00136D58 */
s32 func_00136D58(void) {
    s32 id;

    D_001CA9E8 = id = func_0012C220(D_001B5260);
    if (id < 0) {
        func_00128BF0(D_001B5270, D_001B5278);
        func_00128BF0(D_001B5288, D_001B5260);
        D_001CA9EC = 0;
    } else {
        while (1) {
            if (func_00129C38(&D_001CA9C0, 0x75499128, 0) < 0) {
                func_00128BF0(D_001B5270, D_001B5278);
                func_00128BF0(D_001B52A0);
            }
            if (D_001CA9C0.server != 0)
                break;
            func_00127108(10000);
        }
        D_001CA9EC = 1;
    }
    return id > 0 ? 0 : id;
}
/* localdecomp:end func_00136D58 */
/* localdecomp:start func_00136E48 */
s32 func_00136E48(void) {
    s32 result;

    if (D_001CA9EC) {
        if (func_0012BF88(D_001CA9E8, 0, 0, &result) < 0)
            return result;
        result = func_0012C190(D_001CA9E8);
        if (result >= 0) {
            D_001CA9EC = 0;
            result = 0;
        }
        return result;
    }
    return result;
}
/* localdecomp:end func_00136E48 */
LINKER_REMNANT("asm/mp_core/remnants", func_00136EC8);

/* localdecomp:start func_00136ED0 */
/* The request sent with RPC function 1: the buffer, its size and the name. */
typedef struct {
    u8 *buffer;
    s32 size;
    u8 pad08[8];
    char name[256];
    char options[112];
} RpcRequest_136ED0;
extern RpcRequest_136ED0 D_001CA840;
extern const char D_001B52D8[], D_001B5328[], D_001B5338[], D_001B5358[];
extern void func_00126C58(void *, void *);
extern char *func_00120D28(char *, const char *, u32);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);

s32 func_00136ED0(const char *name, s32 size, u8 *buffer) {
    RpcRequest_136ED0 *request = &D_001CA840;
    if (!D_001CA9EC) {
        func_00128BF0(D_001B5270, D_001B5338);
        func_00128BF0(D_001B52D8);
        return -1;
    }
    if ((u32)buffer & 0x3F) {
        func_00128BF0(D_001B5270, D_001B5338);
        func_00128BF0(D_001B5358, buffer, 64);
        return -22;
    }
    func_00126C58(buffer, buffer + 0x7FF);
    request->buffer = buffer;
    request->size = size;
    func_00120D28(request->name, name, 255);
    func_00129E18(&D_001CA9C0, 1, 0, request, sizeof(*request), request, 4, 0, 0);
    func_00128BF0(D_001B5270, D_001B5338);
    func_00128BF0(D_001B5328, request->buffer);
    return (s32)request->buffer;
}
/* localdecomp:end func_00136ED0 */
