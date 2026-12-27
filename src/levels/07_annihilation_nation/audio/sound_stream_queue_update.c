#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/audio/sound_stream_queue_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

typedef struct SoundQueueVars {
    u8 pad0[0x1D0];
    s32 unk_1D0[8];
    u8 unk_1F0[8];
    u8 unk_1F8[8];
    s16 unk_200[8];
    s16 unk_210;
    s16 unk_212;
    s16 counter;
} SoundQueueVars;

/* localdecomp:start func_L07_003A2108 */
extern struct Moby *sound_stream_queue_moby;
extern u8 sound_stream_state[];
extern void moby_set_state(struct Moby *, s32, s32);
extern s32 timer_tick_short(s16 *);
extern s32 sound_stream_line_group(u8);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);

typedef struct {
    /* 0x000 */ u8 pad_00[0x1F8];
    /* 0x1F8 */ u8 unk_1F8;
} SoundStreamQueueUpdateSlot;

typedef struct {
    /* 0x000 */ u8 pad_00[0x1D0];
    /* 0x1D0 */ s32 moby;
    /* 0x1D4 */ u8 pad_1D4[0x2C];
    /* 0x200 */ s16 unk_200;
} SoundStreamQueueUpdateVars;


/* Update of the voice-line queue controller: counts down the queued lines' lifetimes and, when
   the audio stream is free, starts the oldest one still alive, skipping a repeat of the last
   line in its group. */
void sound_stream_queue_update(struct Moby *moby) {
    struct SoundStreamQueueVars *vars = moby->pvar;
    s32 i;
    u8 slot;
    s32 group;
    struct SoundStreamState2 *stream;
    if (moby->state == 0) {
        vars->timer = 0;
        vars->unk_212 = 0;
        vars->slot = 0;
        sound_stream_queue_moby = moby;
        moby_set_state(moby, 1, -1);
    }
    for (i = 0; i < vars->timer; i++) {
        timer_tick_short((s16 *)((u8 *)&vars->unk_00[512] + (((vars->slot + i) & 7) << 1)));
    }
    switch (moby->state) {
    case 1:
        stream = sound_stream_state;
        if (stream->unk_6C != 0 || stream->unk_24 != -1 || stream->unk_94 != 0) break;
        moby->state_time += 1;
        while (vars->timer > 0) {
            slot = vars->slot;
            vars->timer -= 1;
            vars->slot = (vars->slot + 1) & 7;
            if (((SoundStreamQueueUpdateVars *)((s32)vars + (slot << 1)))->unk_200 > 0) {
                u8 *lines = &vars->unk_00[496];
                u8 *line = lines + slot;

                group = sound_stream_line_group(*line);
                if (group != -1) {
                    u8 *last = (u8 *)vars + 0x218;
                    u8 *prev = last + group;
                    if (*prev == *line) continue;
                    *prev = *line;
                }
                if (*line >= 0x62 && *line <= 0x72) {
                    stream_voice_request(((*(s32 *)((u8 *)vars + (*line << 2))) & 0x3FFF) + 0xBB8, 0);
                } else if (((SoundStreamQueueUpdateSlot *)((s32)vars + slot))->unk_1F8 != 0) {
                    stream_voice_request(*(s32 *)((u8 *)vars + (*line << 2)) + 0x7D0, ((SoundStreamQueueUpdateVars *)((s32)vars + (slot << 2)))->moby);
                } else {
                    stream_voice_request((*(s32 *)((u8 *)vars + (*line << 2)) & 0x3FFF) + 0x7D0, 0);
                }
                moby_set_state(moby, 2, -1);
                break;
            }
        }
        break;
    case 2:
        stream = sound_stream_state;
        if ((s16)stream->unk_76 == 0 && (s16)stream->unk_9E == 3 && stream->unk_98 < 7000) {
            stream_voice_play_preloaded();
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_003A2108 */

/* localdecomp:start func_L07_003A2380 */

/* Adds a line to the 8-entry voice queue with its moby, positional flag and lifetime in frames.
   Returns 1, or 0 when the queue is full. */
s32 sound_stream_queue_add(u8 line, s32 moby_addr, u8 positional, s16 frames)
{
    SoundQueueVars *queue = sound_stream_queue_moby->pvar;

    if (queue->counter < 8) {
        queue->unk_1D0[queue->unk_212] = moby_addr;
        queue->unk_1F8[queue->unk_212] = positional;
        queue->unk_1F0[queue->unk_212] = line;
        queue->unk_200[queue->unk_212] = frames;
        queue->unk_212 = (queue->unk_212 + 1) & 7;
        queue->counter++;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L07_003A2380 */

/* localdecomp:start func_L07_003A2408 */
/* Returns the group (0-3) that a voice line number belongs to, or -1 for 98 and above. */
s32 sound_stream_line_group(u8 line) {
    if (line < 9) return 0;
    if (line < 17) return 1;
    if (line < 27) return 2;
    if (line < 98) return 3;
    return -1;
}
/* localdecomp:end func_L07_003A2408 */

/* localdecomp:start func_L07_003A2450 */
extern struct Moby *sound_stream_queue_moby_003A2450;
__asm__(".extern D_001CCFD0, 16");

/* Drops every queued voice line, returns the controller to state 1 and tells both stream
   channels to stop unless they are already stopping. */
void sound_stream_queue_clear(void) {
    struct Moby *controller = sound_stream_queue_moby_003A2450;
    s16 *lifetime = (controller->pvar + 0x20E);
    s32 i;
    struct SoundStreamState2 *stream;

    for (i = 7; i >= 0; i--) {
        *lifetime = 0;
        lifetime--;
    }
    sound_stream_queue_moby_003A2450->state = 1;
    stream = (struct SoundStreamState2 *)sound_stream_state;
    if ((u16)(stream->unk_76 - 6) >= 2) stream->unk_76 = 5;
    if ((u16)(stream->unk_9E - 6) >= 2) stream->unk_9E = 5;
}
/* localdecomp:end func_L07_003A2450 */

/* localdecomp:start func_L07_003A24C8 */
extern u8 *sound_stream_queue_moby_003A24C8;
/* Returns the controller's counter of frames with a free stream when it is in state 1 with an
   empty queue, else 0. */
s32 sound_stream_queue_idle_frames(void) {
    struct Moby *controller = sound_stream_queue_moby_003A24C8;
    struct SoundStreamQueueIdleFramesVars *vars = controller->pvar;
    if (controller->state == 1 && vars->unk_214 == 0) {
        return controller->state_time;
    }
    return 0;
}
/* localdecomp:end func_L07_003A24C8 */
