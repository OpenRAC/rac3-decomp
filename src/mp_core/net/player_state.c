#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 history[0x10];
    u16 position[3];
    u8 sequence;
    u8 flags;
    u8 data[0x80];
} PlayerState;

typedef struct StateEntry {
    PlayerState state;
    struct StateEntry *newer;
    struct StateEntry *older;
    u8 used;
} StateEntry;

typedef struct {
    u8 pad0[0x1F0];
    StateEntry queue[16];
    u8 flags;
    u8 status;
    u8 padC32[2];
    s32 sequence;
    s32 count;
    s32 lastFrame;
    u8 catchingUp;
    s8 delay;
    u8 gaps;
    StateEntry *current;
    StateEntry *newest;
    u8 padC4C[0xC70 - 0xC4C];
} StatePlayer;

extern s32 mp_frame_count;

/* localdecomp:start net_queue_player_state */
/* net_queue_player_state: Insert the snapshot in payload into the 16-entry queue for player.
 * Compare wrapping sequence numbers to discard duplicates and late packets. Track restarts to
 * adjust playback delay. */
void net_queue_player_state(void *player, void *payload)
{
    StatePlayer *stream = player;
    const PlayerState *state = payload;
    StateEntry *entry;
    StateEntry *newer;
    StateEntry *freeEntry;
    s32 sequence = state->sequence;
    s32 age;
    s32 slot;

    /* Reject repeats and the preceding 99 sequence numbers, including wraparound. */
    if (stream->sequence >= sequence) {
        age = stream->sequence - sequence;
    } else {
        s32 wrapped = sequence - 256;
        age = stream->sequence - wrapped;
    }
    if (age < 100) {
        return;
    }

    if (mp_frame_count - stream->lastFrame > 600) {
        stream->gaps = 0;
    }

    if (!stream->count) {
        stream->newest = &stream->queue[0];
        stream->newest->older = 0;
        stream->newest->newer = 0;
        stream->newest->state = *state;
        stream->newest->used = 1;
        stream->count++;
        if (stream->lastFrame) {
            stream->flags = 0;
            stream->status = 0;
            stream->current = stream->newest;
            stream->sequence = stream->newest->state.sequence;
            if (mp_frame_count - stream->lastFrame < 600) {
                stream->gaps++;
            } else {
                stream->gaps = 0;
            }
            if (stream->gaps > 10 && stream->delay > 4) {
                stream->delay = 4;
            }
            stream->lastFrame = mp_frame_count;
        } else {
            stream->delay = 2;
        }
    } else if (stream->count == 16) {
        /* A full queue can only replace its newest state. */
        if (stream->newest->state.sequence > sequence && stream->newest->state.sequence - sequence < 100) {
            return;
        }
        if (stream->newest->state.sequence < sequence) {
            s32 wrapped = sequence - 256;
            if (stream->newest->state.sequence - wrapped < 100) {
                return;
            }
        }
        stream->newest->state = *state;
    } else {
        s32 wrapped;

        /* Walk back from the head, stopping at the state being played. */
        entry = stream->newest;
        newer = 0;
        wrapped = sequence - 256;
        while (entry) {
            if (entry->state.sequence == sequence) {
                return;
            }
            if (!((entry->state.sequence > sequence && entry->state.sequence - sequence < 100) ||
                  (entry->state.sequence < sequence && entry->state.sequence - wrapped < 100))) {
                break;
            }
            if (entry == stream->current) {
                break;
            }
            newer = entry;
            entry = entry->older;
        }

        for (slot = 0; slot < 16; slot++) {
            if (!stream->queue[slot].used) {
                freeEntry = &stream->queue[slot];
                freeEntry->used = 1;
                freeEntry->newer = newer;
                freeEntry->state = *state;
                if (!newer) {
                    freeEntry->older = stream->newest;
                    stream->newest->newer = freeEntry;
                    stream->newest = freeEntry;
                } else {
                    freeEntry->older = entry;
                    newer->older = freeEntry;
                    if (entry) {
                        entry->newer = freeEntry;
                    }
                }
                break;
            }
        }
        stream->count++;
        /* Begin playback at the oldest buffered state after the initial delay. */
        if (!stream->current) {
            /* Start playback at the oldest buffered state. */
            entry = stream->newest;
            while (entry->older) {
                entry = entry->older;
            }
            stream->flags = 0;
            stream->status = 0;
            stream->current = entry;
            stream->sequence = entry->state.sequence;
            if (mp_frame_count - stream->lastFrame < 600) {
                stream->gaps++;
            } else {
                stream->gaps = 0;
            }
            if (stream->gaps > 10 && stream->delay > 4) {
                stream->delay = 4;
            }
            stream->lastFrame = mp_frame_count;
        }
    }
}
/* localdecomp:end net_queue_player_state */

/* localdecomp:start net_advance_player_state */
/* net_advance_player_state: Consume the current snapshot for player. Skip an extra one while
 * catching up and unlink older states from the new head. */
void net_advance_player_state(void *player)
{
    StatePlayer *stream = player;

    stream->status = 0;
    if (stream->current) {
        stream->current->used = 0;
        stream->current = stream->current->newer;
        stream->count--;

        if (stream->count >= 4 && mp_frame_count - stream->lastFrame > 900) {
            stream->lastFrame = mp_frame_count - 600;
            if (stream->delay <= 0) {
                stream->delay = 1;
            }
        }

        /* Drop one extra state while reducing the backlog. */
        if (stream->current && stream->catchingUp) {
            stream->current->used = 0;
            stream->current = stream->current->newer;
            stream->count--;
        }
        /* Different high and low thresholds keep catch-up from toggling on every update. */
        if (stream->catchingUp && stream->count < (s32)(stream->delay * 0.25f) + 3) {
            stream->catchingUp = 0;
        }
        if (stream->count > (s32)(stream->delay * 0.25f) + 4) {
            stream->catchingUp = 1;
        }

        if (stream->current) {
            stream->current->older = 0;
            stream->flags = 0;
            stream->sequence = stream->current->state.sequence;
        } else {
            stream->newest = 0;
        }
    }
}
/* localdecomp:end net_advance_player_state */
