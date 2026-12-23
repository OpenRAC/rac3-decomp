#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/audio/sound_stream_queue_update.h"

typedef struct SoundQueueVars {
    u8 pad0[0x1D0];
    s32 f1D0[8];
    u8 f1F0[8];
    u8 f1F8[8];
    s16 f200[8];
    s16 f210;
    s16 f212;
    s16 f214;
} SoundQueueVars;
typedef struct SoundQueueMoby {
    u8 pad0[0x68];
    SoundQueueVars *f68;
} SoundQueueMoby;

/* localdecomp:start func_L07_003A2108 */
extern SoundQueueMoby *sound_stream_queue_moby;
extern u8 sound_stream_state[];
extern void moby_set_state(u8 *, s32, s32);
extern s32 timer_tick_short(s16 *);
extern s32 sound_stream_line_group(u8);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);

/* Update of the voice-line queue controller: counts down the queued lines' lifetimes and, when
   the audio stream is free, starts the oldest one still alive, skipping a repeat of the last
   line in its group. */
void sound_stream_queue_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 i;
    u8 slot;
    s32 group;
    u8 *stream;
    if (moby[0x20] == 0) {
        *(s16 *)(vars + 0x214) = 0;
        *(s16 *)(vars + 0x212) = 0;
        *(s16 *)(vars + 0x210) = 0;
        sound_stream_queue_moby = (SoundQueueMoby *)moby;
        moby_set_state(moby, 1, -1);
    }
    for (i = 0; i < *(s16 *)(vars + 0x214); i++) {
        timer_tick_short((s16 *)(vars + 0x200 + (((*(s16 *)(vars + 0x210) + i) & 7) << 1)));
    }
    switch (moby[0x20]) {
    case 1:
        stream = sound_stream_state;
        if (*(s32 *)(stream + 0x6C) != 0 || *(s32 *)(stream + 0x24) != -1 || *(s32 *)(stream + 0x94) != 0) break;
        *(u16 *)(moby + 0x96) += 1;
        while (*(s16 *)(vars + 0x214) > 0) {
            slot = *(u8 *)(vars + 0x210);
            *(s16 *)(vars + 0x214) -= 1;
            *(s16 *)(vars + 0x210) = (*(u16 *)(vars + 0x210) + 1) & 7;
            if (*(s16 *)((s32)vars + (slot << 1) + 0x200) > 0) {
                u8 *lines = vars + 0x1F0;
                u8 *line = lines + slot;

                group = sound_stream_line_group(*line);
                if (group != -1) {
                    u8 *last = vars + 0x218;
                    u8 *prev = last + group;
                    if (*prev == *line) continue;
                    *prev = *line;
                }
                if (*line >= 0x62 && *line <= 0x72) {
                    stream_voice_request(((*(s32 *)(vars + (*line << 2))) & 0x3FFF) + 0xBB8, 0);
                } else if (*(u8 *)((s32)vars + slot + 0x1F8) != 0) {
                    stream_voice_request(*(s32 *)(vars + (*line << 2)) + 0x7D0, *(s32 *)((s32)vars + (slot << 2) + 0x1D0));
                } else {
                    stream_voice_request((*(s32 *)(vars + (*line << 2)) & 0x3FFF) + 0x7D0, 0);
                }
                moby_set_state(moby, 2, -1);
                break;
            }
        }
        break;
    case 2:
        stream = sound_stream_state;
        if (*(s16 *)(stream + 0x76) == 0 && *(s16 *)(stream + 0x9E) == 3 && *(s16 *)(stream + 0x98) < 7000) {
            stream_voice_play_preloaded();
            moby_set_state(moby, 1, -1);
        }
        break;
    }
}
/* localdecomp:end func_L07_003A2108 */

/* localdecomp:start func_L07_003A2380 */
extern SoundQueueMoby *sound_stream_queue_moby;

/* Adds a line to the 8-entry voice queue with its moby, positional flag and lifetime in frames.
   Returns 1, or 0 when the queue is full. */
s32 sound_stream_queue_add(u8 line, s32 moby_addr, u8 positional, s16 frames)
{
    SoundQueueVars *queue = sound_stream_queue_moby->f68;

    if (queue->f214 < 8) {
        queue->f1D0[queue->f212] = moby_addr;
        queue->f1F8[queue->f212] = positional;
        queue->f1F0[queue->f212] = line;
        queue->f200[queue->f212] = frames;
        queue->f212 = (queue->f212 + 1) & 7;
        queue->f214++;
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
extern u8 *sound_stream_queue_moby_003A2450;
extern u8 sound_stream_state[];
__asm__(".extern D_001CCFD0, 16");

/* Drops every queued voice line, returns the controller to state 1 and tells both stream
   channels to stop unless they are already stopping. */
void sound_stream_queue_clear(void) {
    u8 *controller = sound_stream_queue_moby_003A2450;
    s16 *lifetime = (s16 *)(*(u8 **)(controller + 0x68) + 0x20E);
    s32 i;
    u16 *stream;

    for (i = 7; i >= 0; i--) {
        *lifetime = 0;
        lifetime--;
    }
    sound_stream_queue_moby_003A2450[0x20] = 1;
    stream = (u16 *)sound_stream_state;
    if ((u16)(stream[0x76 / 2] - 6) >= 2) stream[0x76 / 2] = 5;
    if ((u16)(stream[0x9E / 2] - 6) >= 2) stream[0x9E / 2] = 5;
}
/* localdecomp:end func_L07_003A2450 */

/* localdecomp:start func_L07_003A24C8 */
extern u8 *sound_stream_queue_moby_003A24C8;
/* Returns the controller's counter of frames with a free stream when it is in state 1 with an
   empty queue, else 0. */
s32 sound_stream_queue_idle_frames(void) {
    u8 *controller = sound_stream_queue_moby_003A24C8;
    u8 *vars = *(u8 **)(controller + 0x68);
    if (controller[0x20] == 1 && *(s16 *)(vars + 0x214) == 0) {
        return *(u16 *)(controller + 0x96);
    }
    return 0;
}
/* localdecomp:end func_L07_003A24C8 */
