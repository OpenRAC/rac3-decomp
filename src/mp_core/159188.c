#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00159188(XmlSession *);
extern s32 func_00159208(XmlSession *, const char *, u32, s32);
/* --- end of declarations from other files --- */

extern const char D_001B8690[];
extern const char D_001B86C8[];
extern const char D_001B87D0[];
extern const char D_001B87E0[];
extern s32 func_0011E718(const char *, ...);
extern s32 func_001521C0(void *);
extern s32 func_0015B0A8(void *);

extern const char D_001B8690[];
extern const char D_001B86C8[];
extern const char D_001B87D0[];
extern s32 func_0011E718(const char *, ...);
extern s32 func_00159698(void *, const char *, u32);
extern s32 func_0015AD10(void *);

/* localdecomp:start func_00159188 */
s32 func_00159188(XmlSession *session) {
    if (session == 0) {
        func_0011E718(D_001B8690, D_001B86C8, 278, D_001B87D0);
        return 3;
    }
    if (func_0015B0A8(session) != 0) {
        func_0011E718(D_001B8690, D_001B86C8, 282, D_001B87E0);
    }
    func_001521C0(&session);
    return 0;
}
/* localdecomp:end func_00159188 */

/* localdecomp:start func_00159208 */
s32 func_00159208(XmlSession *session, const char *data, u32 length, s32 finalChunk) {
    s32 ret = 0;

    if (session == 0) {
        func_0011E718(D_001B8690, D_001B86C8, 300, D_001B87D0);
        return 3;
    }
    if (data != 0 && length != 0) {
        ret = func_00159698(session, data, length);
    }
    if (finalChunk != 0) {
        ret = func_0015AD10(session);
    }
    return ret;
}
/* localdecomp:end func_00159208 */
