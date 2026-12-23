#include "common.h"

typedef struct Rec_005C2C78 {
    void *f0;
    u8 pad4[0xA - 4];
    s16 h0A;
    u8 pad0C[0x20 - 0xC];
    s32 f20;
} Rec_005C2C78;
typedef struct Glob_005C2C78 {
    u8 pad0[0x94];
    u8 f94[4];
    s16 h98;
    s16 h9A;
    s16 h9C;
    u8 pad9E[0xB0 - 0x9E];
    s32 fB0;
} Glob_005C2C78;
typedef struct Slot_005C2C78 {
    u8 pad0[0xC0];
    void *fC0;
} Slot_005C2C78;

/* localdecomp:start func_L39_005C2C78 */
extern u8 D_1FE020[];
extern u8 D_225660[];
extern void func_L39_005C1700(s32 a0, s32 a1, s32 a2, void *a3, s32 a4);

/* Playback callback for a moby stream: stores the handle in the channel and its sound slot and
   marks the channel started. A zero handle means the request failed, so it is made again. */
void func_L39_005C2C78(void *handle, long context)
{
    Rec_005C2C78 *channel = (Rec_005C2C78 *)context;
    Glob_005C2C78 *stream;
    s32 slot_index;

    if (channel == 0)
        return;
    channel->f0 = handle;
    slot_index = channel->f20;
    if (slot_index >= 0) {
        Slot_005C2C78 *slot = (Slot_005C2C78 *)(D_1FE020 + (slot_index << 7));
        slot->fC0 = handle;
    }
    if (handle != 0) {
        if (channel->h0A == 1)
            channel->h0A = 2;
    } else {
        stream = (Glob_005C2C78 *)D_225660;
        func_L39_005C1700(stream->h98, stream->h9C, stream->fB0, stream->f94, stream->h9A);
    }
}
/* localdecomp:end func_L39_005C2C78 */
