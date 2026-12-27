#include "common.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
int mpeg_request_input(int x);
extern s32 mpeg_dispatch_callback(s32, s32 *);
extern s32 mpeg_reset_decoder();
/* --- end of declarations from other files --- */

/* localdecomp:start mpeg_reset_decoder */
typedef struct {
    s32 ended;
    s32 pendingCount;
    s32 outputState;
    u8 unk_0C[0x98 - 0xC];
    s32 lastPts;
    u8 unk_9C[0xC0 - 0x9C];
    s32 firstOutput;
    u8 unk_C4[0x128 - 0xC4];
    s32 pictureIndex;
    u8 unk_12C[0x858 - 0x12C];
    s32 mpeg2;
    u8 unk_85C[0x878 - 0x85C];
    s32 aborted;
} MpegPlayback;

typedef struct {
    u8 unk_00[8];
    s32 frameIndex;
    u8 unk_0C[0x40 - 0xC];
    MpegPlayback *decoder;
} MpegHandle;

extern void mpeg_reset_ipu(MpegPlayback *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} ResetDecoderDecoder;


/* Reset playback counters and the IPU for a new stream on handle. Return 1. */
s32 mpeg_reset_decoder(MpegHandle *handle) {
    MpegPlayback *decoder = handle->decoder;
    u32 control;

    decoder->aborted = 0;
    decoder->ended = 0;
    decoder->pendingCount = 0;
    decoder->outputState = 0;
    handle->frameIndex = 0;
    decoder->firstOutput = 0;
    decoder->lastPts = -1;
    mpeg_reset_ipu(decoder);
    decoder->pictureIndex = 0;
    decoder->mpeg2 = 0;
    control = *(u32 *)0x10002010;
    *(u32 *)0x10002010 = (control & 0xFF7FFFFF) | 0x800000;
    return 1;
}
/* localdecomp:end mpeg_reset_decoder */

/* localdecomp:start mpeg_sequence_ended */
/* Return the end flag from the decoder attached to handle. */
s32 mpeg_sequence_ended(struct VideoDecMpeg *handle) {
    return *(s32 *)(handle->work);
}
/* localdecomp:end mpeg_sequence_ended */

/* localdecomp:start mpeg_no_pending_pictures */
/* Return whether handle has no pending pictures to drain. */
s32 mpeg_no_pending_pictures(struct VideoDecMpeg *handle) {
    ResetDecoderDecoder *decoder = handle->work;
    return decoder->unk_04 == 0;
}
/* localdecomp:end mpeg_no_pending_pictures */

LINKER_REMNANT("asm/mp_core/remnants", func_00143380);

/* localdecomp:start mpeg_set_callback */
typedef struct {
    void *func;
    void *arg;
    void *gp;
} MpegCallbackSlot;

typedef struct {
    u8 pad00[0xC];
    MpegCallbackSlot handlers[1];
} MpegCallbackTable;

typedef struct {
    u8 pad00[0x40];
    MpegCallbackTable *table;
} MpegCallbackOwner;

/*
 * Install callback and user data at index in the owner's handler table. Save the caller's global
 * pointer and return the previous function.
 */
void *mpeg_set_callback(MpegCallbackOwner *owner, s32 index, void *callback, void *user) {
    MpegCallbackTable *table = owner->table;
    void *previous = table->handlers[index].func;
    void *gp;

    table->handlers[index].func = callback;
    table->handlers[index].arg = user;
    /* The handler keeps the caller's $gp. */
    __asm__ __volatile__("move %0, $gp" : "=r"(gp));
    table->handlers[index].gp = gp;
    return previous;
}
/* localdecomp:end mpeg_set_callback */
LINKER_REMNANT("asm/mp_core/remnants", func_001433C0);

/* localdecomp:start mpeg_dispatch_callback */
#include "cpu.h"
#include "cpu.h"
typedef struct {
    s32 (*callback)();
    s32 arg;
    void *gp;
} MpegHandler;
typedef struct {
    u8 pad[0xC];
    MpegHandler entries[1];
} MpegCallbacks;
typedef struct {
    u8 pad[0x40];
    MpegCallbacks *callbacks;
} MpegCallbackHandle;

/*
 * Select a callback on handle by the first word of event and restore its global pointer for the
 * call. Return its result or zero if absent.
 */
s32 mpeg_dispatch_callback(s32 handle, s32 *event)
{
    MpegCallbackHandle *owner = (MpegCallbackHandle *)handle;
    MpegCallbacks *table;
    void *savedGp;
    s32 (*callback)();
    s32 result = 0;

    if (owner != 0) {
        table = owner->callbacks;
        if (table != 0) {
            callback = table->entries[*event].callback;
            if (callback != 0) {
                savedGp = CpuSwapGp(table->entries[*event].gp);
                result = callback(handle, event, table->entries[*event].arg);
                CpuSwapGp(savedGp);
            }
        }
    }
    return result;
}
/* localdecomp:end mpeg_dispatch_callback */

/* localdecomp:start mpeg_request_input */
#include "cpu.h"
typedef struct {
    u8 pad0[0x18];
    s32 (*fn)(int, s32 *, s32);
    s32 pad1C;
    s32 gp;
} MpegInputCallback;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} ResetDecoderTable;


/*
 * Issue event 1 to request more stream data from handle's input callback. Return 1 even when no
 * callback is installed.
 */
int mpeg_request_input(int handle) {
    s32 event[8];
    event[0] = 1;
    if (handle != 0) {
        MpegInputCallback *table = ((struct VideoDecMpeg *)handle)->work;
        if (table != 0) {
            s32 (*callback)(int, s32 *, s32) = table->fn;
            if (callback != 0) {
                void *savedGp;
                s32 callbackResult;
                void *callbackGp;
                savedGp = CpuSwapGp((void *)table->gp);
                callbackResult = callback(handle, event, ((ResetDecoderTable *)((u8 *)table + event[0] * 12))->unk_10);
                callbackGp = CpuSwapGp(savedGp);
            }
        }
    }
    return 1;
}
/* localdecomp:end mpeg_request_input */
