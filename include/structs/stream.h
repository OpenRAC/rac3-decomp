#ifndef STRUCTS_STREAM_H
#define STRUCTS_STREAM_H

#include "common.h"

/* One sound that is streamed from the disc. */
typedef struct {
    /* 0x00 */ u32 handle;    /* 0: free, 0xFFFFFFFF: waits for an answer of the sound system */
    /* 0x04 */ s16 track;     /* -1 for none */
    /* 0x06 */ s16 volume;
    /* 0x08 */ s16 flags;     /* 1: loop */
    /* 0x0A */ s16 state;     /* 2: buffers, 3: ready, 4: plays, 5: stop asked for, 6: stops; 0x8000: paused */
    /* 0x0C */ s16 control;   /* 0x8000: pause asked for */
    /* 0x0E */ u8 pause_timer[2];
    /* 0x10 */ s16 crossfade; /* its end may start the fade to the next track */
    /* 0x12 */ u8 unk_12[2];
    /* 0x14 */ s32 position;
    /* 0x18 */ s32 time_left;
    /* 0x1C */ s32 moby;      /* a voice comes from here */
    /* 0x20 */ s32 slot;      /* the sound slot of a voice */
    /* 0x24 */ s32 timer;
} StreamChannel;

/* Music and voice streams, and the disc read that feeds them. */
typedef struct {
    /* 0x00 */ u8 unk_00[4];
    /* 0x04 */ s16 read_status;
    /* 0x06 */ u8 read_break;
    /* 0x07 */ u8 suspended;
    /* 0x08 */ s32 read_sector;
    /* 0x0C */ u8 unk_0C[4];
    /* 0x10 */ s32 read_count;
    /* 0x14 */ s32 read_dest;
    /* 0x18 */ void (*read_callback)(s32, s32);
    /* 0x1C */ s32 read_callback_arg;
    /* 0x20 */ u8 unk_20[4];
    /* 0x24 */ s32 voice_request; /* the voice line that starts when channel 2 is free */
    /* 0x28 */ s32 voice_request_moby;
    /* 0x2C */ s16 track_change_step;
    /* 0x2E */ u8 unk_2E[2];
    /* 0x30 */ s32 fade_start; /* time left when the fade began */
    /* 0x34 */ s32 fade_length;
    /* 0x38 */ s32 change_delay;
    /* 0x3C */ s16 queued_track;
    /* 0x3E */ s16 queued_transition; /* a piece that leads to the queued track, -1 for none */
    /* 0x40 */ u8 unk_40[4];
    /* 0x44 */ StreamChannel channels[4]; /* music, voice, next voice, transition music */
} StreamState;

#endif
