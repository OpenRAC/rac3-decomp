#include "structs/mp_voice_rpc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern VoiceRpc *D_001A348C;
extern s32 D_001A3494;
extern u8 D_001E8040[];
extern s32 func_001262A0(s32);
extern s32 func_0011E718(const char *, ...);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 D_001A3484;
extern VoiceEvent D_001E81F0;
extern s32 func_0012A018(void *);
extern void func_0018FAE8(VoiceEvent *);
extern const char D_001C2448[];
extern const char D_001C2470[];
extern const char D_001C24A0[];
extern const char D_001C24E0[];

/* localdecomp:start func_0018EF30 */
s32 func_0018EF30(s32 handle, s32 direction, void *data, s32 *size)
{
    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011E718(D_001C2448);
        return 0x80000004;
    }
    if (!size || *size > D_001A3484) {
        func_0011E718(D_001C2470);
        return 0x80000004;
    }
    if (func_0012A018(D_001E8040)) {
        func_0011E718(D_001C24A0);
        return 0x80000008;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    D_001A348C->payload.size = *size;
    D_001A348C->direction = direction;
    D_001E81F0.data = data;
    D_001E81F0.out = size;
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    if (func_00129E18(D_001E8040, 8, 1, D_001A348C, 48,
                      D_001A348C, ((*size + 63) >> 4) << 4, func_0018FAE8, &D_001E81F0)) {
        *size = 0;
        func_0011E718(D_001C24E0);
        return 0x80000000;
    }
    return 0;
}
/* localdecomp:end func_0018EF30 */

extern void func_0018FB50(VoiceEvent *);
extern void *func_0011D380(void *, const void *, u32);
extern const char D_001C2500[];
extern const char D_001C2528[];
extern const char D_001C2558[];
extern const char D_001C2598[];

/* localdecomp:start func_0018F0A8 */
s32 func_0018F0A8(s32 handle, s32 direction, void *data, s32 *size)
{
    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    if (!data) {
        func_0011E718(D_001C2500);
        return 0x80000004;
    }
    if (!size || *size > D_001A3484) {
        func_0011E718(D_001C2528);
        return 0x80000004;
    }
    if (func_0012A018(D_001E8040)) {
        func_0011E718(D_001C2558);
        return 0x80000008;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    D_001A348C->payload.size = *size;
    D_001A348C->direction = direction;
    D_001E81F0.data = data;
    D_001E81F0.out = size;
    func_0011D380((u8 *)D_001A348C + 48, data, D_001A348C->payload.size);
    /* Include the 48-byte header and round the transfer up to 16 bytes. */
    if (func_00129E18(D_001E8040, 9, 1, D_001A348C, ((*size + 63) >> 4) << 4,
                      D_001A348C, 48, func_0018FB50, &D_001E81F0)) {
        *size = 0;
        func_0011E718(D_001C2598);
        return 0x80000000;
    }
    return 0;
}
/* localdecomp:end func_0018F0A8 */
