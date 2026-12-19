#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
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

extern s32 D_0024112C;

/* localdecomp:start func_0019AF90 */
void func_0019AF90(void *player, void *payload)
{
    StatePlayer *p = player;
    const PlayerState *state = payload;
    StateEntry *entry;
    StateEntry *newer;
    StateEntry *node;
    s32 seq = state->sequence;
    s32 age;
    s32 i;

    /* Reject repeats and the preceding 99 sequence numbers, including wraparound. */
    if (p->sequence >= seq) {
        age = p->sequence - seq;
    } else {
        s32 wrapped = seq - 256;
        age = p->sequence - wrapped;
    }
    if (age < 100) {
        return;
    }

    if (D_0024112C - p->lastFrame > 600) {
        p->gaps = 0;
    }

    if (!p->count) {
        p->newest = &p->queue[0];
        p->newest->older = 0;
        p->newest->newer = 0;
        p->newest->state = *state;
        p->newest->used = 1;
        p->count++;
        if (p->lastFrame) {
            p->flags = 0;
            p->status = 0;
            p->current = p->newest;
            p->sequence = p->newest->state.sequence;
            if (D_0024112C - p->lastFrame < 600) {
                p->gaps++;
            } else {
                p->gaps = 0;
            }
            if (p->gaps > 10 && p->delay > 4) {
                p->delay = 4;
            }
            p->lastFrame = D_0024112C;
        } else {
            p->delay = 2;
        }
    } else if (p->count == 16) {
        /* A full queue can only replace its newest state. */
        if (p->newest->state.sequence > seq && p->newest->state.sequence - seq < 100) {
            return;
        }
        if (p->newest->state.sequence < seq) {
            s32 wrapped = seq - 256;
            if (p->newest->state.sequence - wrapped < 100) {
                return;
            }
        }
        p->newest->state = *state;
    } else {
        s32 wrapped;

        /* Walk back from the head, stopping at the state being played. */
        entry = p->newest;
        newer = 0;
        wrapped = seq - 256;
        while (entry) {
            if (entry->state.sequence == seq) {
                return;
            }
            if (!((entry->state.sequence > seq && entry->state.sequence - seq < 100) ||
                  (entry->state.sequence < seq && entry->state.sequence - wrapped < 100))) {
                break;
            }
            if (entry == p->current) {
                break;
            }
            newer = entry;
            entry = entry->older;
        }

        for (i = 0; i < 16; i++) {
            if (!p->queue[i].used) {
                node = &p->queue[i];
                node->used = 1;
                node->newer = newer;
                node->state = *state;
                if (!newer) {
                    node->older = p->newest;
                    p->newest->newer = node;
                    p->newest = node;
                } else {
                    node->older = entry;
                    newer->older = node;
                    if (entry) {
                        entry->newer = node;
                    }
                }
                break;
            }
        }
        p->count++;
        if (!p->current) {
            /* Start playback at the oldest buffered state. */
            entry = p->newest;
            while (entry->older) {
                entry = entry->older;
            }
            p->flags = 0;
            p->status = 0;
            p->current = entry;
            p->sequence = entry->state.sequence;
            if (D_0024112C - p->lastFrame < 600) {
                p->gaps++;
            } else {
                p->gaps = 0;
            }
            if (p->gaps > 10 && p->delay > 4) {
                p->delay = 4;
            }
            p->lastFrame = D_0024112C;
        }
    }
}
/* localdecomp:end func_0019AF90 */

/* localdecomp:start func_0019B478 */
void func_0019B478(void *player)
{
    StatePlayer *p = player;

    p->status = 0;
    if (p->current) {
        p->current->used = 0;
        p->current = p->current->newer;
        p->count--;

        if (p->count >= 4 && D_0024112C - p->lastFrame > 900) {
            p->lastFrame = D_0024112C - 600;
            if (p->delay <= 0) {
                p->delay = 1;
            }
        }

        /* Drop one extra state while reducing the backlog. */
        if (p->current && p->catchingUp) {
            p->current->used = 0;
            p->current = p->current->newer;
            p->count--;
        }
        if (p->catchingUp && p->count < (s32)(p->delay * 0.25f) + 3) {
            p->catchingUp = 0;
        }
        if (p->count > (s32)(p->delay * 0.25f) + 4) {
            p->catchingUp = 1;
        }

        if (p->current) {
            p->current->older = 0;
            p->flags = 0;
            p->sequence = p->current->state.sequence;
        } else {
            p->newest = 0;
        }
    }
}
/* localdecomp:end func_0019B478 */
