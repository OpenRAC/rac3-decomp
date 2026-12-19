#include "structs/mp_voice_rpc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 D_001A3494;
extern s32 *D_001A3490;
extern const char D_001C1F98[];
extern s32 func_0011E718(const char *, ...);

/* localdecomp:start func_0018F238 */
s32 func_0018F238(s32 *state)
{
    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    if (!state) {
        func_0011E718(D_001C1F98);
        return 0x80000004;
    }
    *state = *D_001A3490;
    *D_001A3490 = 0;
    return 0;
}
/* localdecomp:end func_0018F238 */

extern VoiceRpc *D_001A348C;

extern u8 D_001E8040[];
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);

extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern const char D_001C1FC8[];
extern const char D_001C2000[];

/* localdecomp:start func_0018F2A8 */
s32 func_0018F2A8(s32 device, void *info)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    if (!info) {
        func_0011E718(D_001C1FC8);
        return 0x80000004;
    }
    func_001262A0(D_001A3494);
    D_001A348C->device = device;
    if (func_00129E18(D_001E8040, 1, 0, D_001A348C, 32, D_001A348C, 0x170, 0, 0) == 0) {
        result = D_001A348C->result;
        *(VoiceDeviceInfo *)info = D_001A348C->payload.info;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C2000);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018F2A8 */

extern const char D_001C20D0[];

/* localdecomp:start func_0018F468 */
s32 func_0018F468(s32 handle)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    if (func_00129E18(D_001E8040, 3, 0, D_001A348C, 32, D_001A348C, 32, 0, 0) == 0) {
        result = D_001A348C->result;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C20D0);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018F468 */

extern const char D_001C2340[];

/* localdecomp:start func_0018F530 */
s32 func_0018F530(s32 handle)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    if (func_00129E18(D_001E8040, 4, 0, D_001A348C, 32, D_001A348C, 32, 0, 0) == 0) {
        result = D_001A348C->result;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C2340);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018F530 */

/* localdecomp:start func_0018F5F8 */
s32 func_0018F5F8(s32 handle)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    if (func_00129E18(D_001E8040, 5, 0, D_001A348C, 32, D_001A348C, 32, 0, 0) == 0) {
        result = D_001A348C->result;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C2340);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018F5F8 */

extern const char D_001C2368[];

/* localdecomp:start func_0018F6C0 */
s32 func_0018F6C0(s32 handle)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    if (func_00129E18(D_001E8040, 6, 0, D_001A348C, 32, D_001A348C, 32, 0, 0) == 0) {
        result = D_001A348C->result;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C2368);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018F6C0 */

extern const char D_001C2390[];

/* localdecomp:start func_0018F788 */
s32 func_0018F788(s32 handle)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    if (func_00129E18(D_001E8040, 7, 0, D_001A348C, 32, D_001A348C, 32, 0, 0) == 0) {
        result = D_001A348C->result;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C2390);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018F788 */
