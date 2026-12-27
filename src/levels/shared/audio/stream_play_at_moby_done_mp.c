#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/audio/stream_play_at_moby_done_mp.h"

typedef struct MobyStreamChannelMp {
    void *unk_00;
    u8 pad4[0xA - 4];
    s16 unk_0A;
    u8 pad0C[0x20 - 0xC];
    s32 slot_index;
} MobyStreamChannelMp;
typedef struct MobyStreamRetryViewMp {
    u8 pad0[0x94];
    u8 channel[4];
    s16 track;
    s16 volume;
    s16 flags;
    u8 pad9E[0xB0 - 0x9E];
    s32 moby;
} MobyStreamRetryViewMp;
typedef struct SoundSlotHandleViewMp {
    u8 pad0[0xC0];
    void *unk_C0;
} SoundSlotHandleViewMp;

/* localdecomp:start func_L39_005C2C78 */
extern u8 mp_sound_state[];
extern u8 mp_stream_state[];
extern void stream_play_at_moby_mp(s32 a0, s32 a1, s32 a2, void *a3, s32 a4);

/* Playback callback for a moby stream: stores the handle in the channel and its sound slot and
   marks the channel started. A zero handle means the request failed, so it is made again. */
void stream_play_at_moby_done_mp(void *handle, long context)
{
    MobyStreamChannelMp *channel = context;
    MobyStreamRetryViewMp *stream;
    s32 slot_index;

    if (channel == 0)
        return;
    channel->unk_00 = handle;
    slot_index = channel->slot_index;
    if (slot_index >= 0) {
        SoundSlotHandleViewMp *slot = (SoundSlotHandleViewMp *)(mp_sound_state + (slot_index << 7));
        slot->unk_C0 = handle;
    }
    if (handle != 0) {
        if (channel->unk_0A == 1)
            channel->unk_0A = 2;
    } else {
        stream = (MobyStreamRetryViewMp *)mp_stream_state;
        stream_play_at_moby_mp(stream->track, stream->flags, stream->moby, stream->channel, stream->volume);
    }
}
/* localdecomp:end func_L39_005C2C78 */
