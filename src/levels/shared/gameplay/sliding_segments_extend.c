#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/sliding_segments_extend.h"

typedef int u128_t __attribute__((mode(TI)));

typedef int Q __attribute__((mode(TI)));
typedef struct {u8 pad[0x30]; Q pos; u8 tail[0x40];} Rec;

typedef struct {
    s32 done;
    s32 progress;
    s32 duration;
    s32 count;
    s32 sound_slot;
    u8 pad14[0xC];
    s32 ids[8];
    u8 positions[0x80];
} SlidingSegmentsVars;

/* declared by functions of L19_003ADE70.c, which this file was cut from */
extern u8 sound_slots_base[];
extern void moby_set_state(void *, int, int);
extern void sound_stop(int);

/* localdecomp:start func_L19_003AEBD8 */
extern void moby_set_state(void *, int, int);
/* If the sliding segments are in state 1, moves them to state 3, which extends them. */
void sliding_segments_extend(unsigned char *moby) {
    if (moby[32] == 1) {
        moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L19_003AEBD8 */

/* localdecomp:start func_L19_003AEC08 */

extern void fx_beam(u128_t *a, u128_t *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3,
                          f32 f0, f32 f1, f32 f2);
extern void fx_billboard(void *p, s32 a, u32 color, s32 b, f32 f0, f32 f1, f32 f2);

/* Draw callback for the emitter: a red beam from the moby to the beam end with a glow billboard
   at the end. */
void laser_l19_beam_draw(u8 *moby) {
    u128_t ends[2];
    u8 *pvars = *(u8 **)(moby + 104);
    ends[0] = *(u128_t *)(moby + 16);
    ends[1] = *(u128_t *)(pvars + 96);
    fx_beam(&ends[0], &ends[1], 14, 1, 0x401010FF, 0x401010FF, 0x401010FF, 0x401010FF, 0.05f, 1.0f, 0.5f);
    fx_billboard(pvars + 96, 6, 0x401010FF, 1, 0.175f, 0.08f, 0.0f);
}
/* localdecomp:end func_L19_003AEC08 */

/* localdecomp:start func_L19_003AECC0 */
extern u8 *moby_array;
__asm__(".extern D_L19_001DF71C, 4");
extern u8 *moby_array_003AECC0;
extern s32 level_chunk_is_current_at(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern s32 timer_tick(void *);
extern s32 moby_is_triggered(void *);
extern void sliding_segments_init(u8 *);
extern void sliding_segments_place(u8 *);

/* Update of a set of segments that slide out one after another, such as a bridge. It runs the
   states retracting (1), retracted (2), extending (3) and extended (4), keeps a sound looping
   while they move, and latches a done flag once triggered. */
void sliding_segments_update(u8 *moby) {
    u8 *pvars;

    if (level_chunk_is_current_at(moby + 0x10) == 0) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        sliding_segments_init(moby);
        break;
    case 1: {
        u8 *sound;
        s32 sound_slot = *(s32 *)(pvars + 0x10);
        if (sound_slot == -1 || (sound = sound_slots_base + (sound_slot << 7), *(u8 **)(sound + 0xDC) != moby_array + (*(s32 *)(pvars + 0x20) << 8)) ||
            sound[0xD0] == 0) {
            *(s32 *)(pvars + 0x10) = moby_play_sound(0, 4, moby_array + (*(s32 *)(pvars + 0x20) << 8));
        }
        if (*(s32 *)pvars != 0) {
            moby_set_state(moby, 3, -1);
        }
        timer_tick(pvars + 4);
        if (*(s32 *)(pvars + 4) <= 0) {
            *(s32 *)(pvars + 4) = 0;
            moby_set_state(moby, 2, -1);
        }
        sliding_segments_place(moby);
        break;
    }
    case 2: {
        u8 *sound;
        s32 sound_slot = *(s32 *)(pvars + 0x10);
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(sound + 0xDC) == moby_array_003AECC0 + (*(s32 *)(pvars + 0x20) << 8) && sound[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        *(s32 *)(pvars + 0x10) = -1;
        if (moby_is_triggered(moby)) {
            *(s32 *)pvars = 1;
        }
        if (*(s32 *)(pvars + 0x14) >= 0) {
            if (moby_is_triggered(moby_array + (*(s32 *)(pvars + 0x14) << 8))) {
                *(s32 *)pvars = 1;
            }
        }
        if (*(s32 *)pvars != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3: {
        u8 *sound;
        s32 sound_slot = *(s32 *)(pvars + 0x10);
        if (sound_slot == -1 || (sound = sound_slots_base + (sound_slot << 7), *(u8 **)(sound + 0xDC) != moby_array + (*(s32 *)(pvars + 0x20) << 8)) ||
            sound[0xD0] == 0) {
            *(s32 *)(pvars + 0x10) = moby_play_sound(0, 4, moby_array + (*(s32 *)(pvars + 0x20) << 8));
        }
        if (*(s32 *)pvars == 0) {
            moby_set_state(moby, 1, -1);
        }
        *(s32 *)(pvars + 4) += 1;
        if (*(s32 *)(pvars + 4) >= *(s32 *)(pvars + 8)) {
            *(s32 *)(pvars + 4) = *(s32 *)(pvars + 8);
            moby_set_state(moby, 4, -1);
        }
        sliding_segments_place(moby);
        break;
    }
    case 4: {
        u8 *sound;
        s32 sound_slot = *(s32 *)(pvars + 0x10);
        if (sound_slot != -1) {
            sound = sound_slots_base + (sound_slot << 7);
            if (*(u8 **)(sound + 0xDC) == moby_array_003AECC0 + (*(s32 *)(pvars + 0x20) << 8) && sound[0xD0] != 0) {
                sound_stop(sound_slot);
            }
        }
        *(s32 *)(pvars + 0x10) = -1;
        *(s32 *)(pvars + 4) = *(s32 *)(pvars + 8);
        if (*(s32 *)pvars == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L19_003AECC0 */

/* localdecomp:start func_L19_003AEFA8 */
/* PAL port of the NTSC-U match src/us/levels/func_L19_003AD358.c */


extern void moby_set_state(void *, int, int);
extern u8 *moby_array_003AD358;

/* Sets up the sliding segments: converts the duration from seconds to frames, records where each
   listed moby stands (the extended positions) and starts retracted and counting down, or fully
   extended if the done flag is already set. */
void sliding_segments_init(u8 *moby)
{
    SlidingSegmentsVars *pvars = *(SlidingSegmentsVars **)(moby + 0x68);
    s32 i;
    s32 *ids;
    u8 *positions;

    pvars->duration = (s32)((f32)pvars->duration * 5e+01f);
    pvars->sound_slot = -1;
    i = 0;
    if (pvars->ids[0] >= 0) {
        ids = pvars->ids;
        positions = pvars->positions;
        do {
            i++;
            *(u128_t *)positions = *(u128_t *)((*ids << 8) + (s32)moby_array_003AD358 + 0x10);
            ids++;
            positions += 16;
        } while (i < 8 && *ids >= 0);
    }
    pvars->count = i;
    if (pvars->done != 0) {
        moby_set_state(moby, 3, -1);
        pvars->progress = pvars->duration;
    } else {
        moby_set_state(moby, 1, -1);
        pvars->progress = 0;
    }
}
/* localdecomp:end func_L19_003AEFA8 */
