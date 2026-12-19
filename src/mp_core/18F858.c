#include "structs/mp_voice_rpc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0018FAE8(VoiceEvent *);
/* --- end of declarations from other files --- */

extern VoiceRpc *D_001A348C;
extern s32 D_001A3494;
extern u8 D_001E8040[];
extern s32 func_001262A0(s32);
extern s32 func_00126280(s32);
extern s32 func_0011E718(const char *, ...);
extern s32 func_00129E18(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern const char D_001C2390[];

/* localdecomp:start func_0018F858 */
s32 func_0018F858(s32 handle, u8 channel, u8 level)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    D_001A348C->channel = channel;
    D_001A348C->level = level;
    if (func_00129E18(D_001E8040, 13, 0, D_001A348C, 32, D_001A348C, 32, 0, 0) == 0) {
        result = D_001A348C->result;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C2390);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018F858 */

/* localdecomp:start func_0018F950 */
s32 func_0018F950(s32 handle, u8 channel, u8 level)
{
    s32 result;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    func_001262A0(D_001A3494);
    D_001A348C->handle = handle;
    D_001A348C->channel = channel;
    D_001A348C->level = level;
    if (func_00129E18(D_001E8040, 14, 0, D_001A348C, 32, D_001A348C, 32, 0, 0) == 0) {
        result = D_001A348C->result;
        func_00126280(D_001A3494);
        return result;
    }
    func_0011E718(D_001C2390);
    func_00126280(D_001A3494);
    return 0x80000000;
}
/* localdecomp:end func_0018F950 */

extern s32 D_001E81F8;
extern s32 func_0012A018(void *);

/* localdecomp:start func_0018FA48 */
s32 func_0018FA48(s32 mode, s32 *result)
{
    s32 busy;

    if (D_001A3494 == -1) {
        return 0x8000000A;
    }
    /* Zero waits for completion. A nonzero mode polls once. */
    if (!mode) {
        while (func_0012A018(D_001E8040)) {
        }
        if (result) {
            *result = D_001E81F8;
        }
        return 0;
    }
    busy = func_0012A018(D_001E8040);
    if (!busy && result) {
        *result = D_001E81F8;
    }
    return busy;
}
/* localdecomp:end func_0018FA48 */

extern void *func_0011D380(void *, const void *, u32);
extern s32 func_00126290(s32);

/* localdecomp:start func_0018FAE8 */
void func_0018FAE8(VoiceEvent *event)
{
    func_0011D380(event->data, (u8 *)D_001A348C + 48, D_001A348C->payload.size);
    *event->out = D_001A348C->payload.size;
    event->status = D_001A348C->result;
    func_00126290(D_001A3494);
}
/* localdecomp:end func_0018FAE8 */
