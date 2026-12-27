#include "common.h"
#include "names/levels/data_19.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/sliding_segments_extend.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"
#include "structs/sound.h"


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
/* If the sliding segments are in state 1, moves them to state 3, which extends them. */
void sliding_segments_extend(struct Moby *moby) {
    if (moby->state == 1) {
        moby_set_state(moby, 3, -1);
    }
}
/* localdecomp:end func_L19_003AEBD8 */

/* localdecomp:start func_L19_003AEC08 */

extern void fx_beam(vu0_q *a, vu0_q *b, s32 c, s32 d, u32 c0, u32 c1, u32 c2, u32 c3,
                          f32 f0, f32 f1, f32 f2);
extern void fx_billboard(void *p, s32 a, u32 color, s32 b, f32 f0, f32 f1, f32 f2);

/* Draw callback for the emitter: a red beam from the moby to the beam end with a glow billboard
   at the end. */
void laser_l19_beam_draw(struct Moby *moby) {
    vu0_q ends[2];
    struct LaserBeamVars *pvars = moby->pvar;
    ends[0] = *(vu0_q *)&moby->position;
    ends[1] = *(vu0_q *)&pvars->position;
    fx_beam(&ends[0], &ends[1], 14, 1, 0x401010FF, 0x401010FF, 0x401010FF, 0x401010FF, 0.05f, 1.0f, 0.5f);
    fx_billboard(&pvars->position, 6, 0x401010FF, 1, 0.175f, 0.08f, 0.0f);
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
extern void sliding_segments_init(struct Moby *);
extern void sliding_segments_place(struct Moby *);

/* Update of a set of segments that slide out one after another, such as a bridge. It runs the
   states retracting (1), retracted (2), extending (3) and extended (4), keeps a sound looping
   while they move, and latches a done flag once triggered. */
void sliding_segments_update(struct Moby *moby) {
    struct SlidingSegmentsVars *pvars;

    if (level_chunk_is_current_at(&moby->position) == 0) {
        return;
    }
    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        sliding_segments_init(moby);
        break;
    case 1: {
        struct SoundSlot *sound;
        s32 sound_slot = pvars->sound_slot;
        if (sound_slot == -1 || (sound = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7)), sound->owner != moby_array + (pvars->ids << 8)) ||
            sound->state == 0) {
            pvars->sound_slot = moby_play_sound(0, 4, moby_array + (pvars->ids << 8));
        }
        if (pvars->done != 0) {
            moby_set_state(moby, 3, -1);
        }
        timer_tick(&pvars->progress);
        if (pvars->progress <= 0) {
            pvars->progress = 0;
            moby_set_state(moby, 2, -1);
        }
        sliding_segments_place(moby);
        break;
    }
    case 2: {
        struct SoundSlot *sound;
        s32 sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            sound = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
            if (sound->owner == moby_array_003AECC0 + (pvars->ids << 8) && sound->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        if (moby_is_triggered(moby)) {
            pvars->done = 1;
        }
        if (pvars->unk_14 >= 0) {
            if (moby_is_triggered(moby_array + (pvars->unk_14 << 8))) {
                pvars->done = 1;
            }
        }
        if (pvars->done != 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    }
    case 3: {
        struct SoundSlot *sound;
        s32 sound_slot = pvars->sound_slot;
        if (sound_slot == -1 || (sound = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7)), sound->owner != moby_array + (pvars->ids << 8)) ||
            sound->state == 0) {
            pvars->sound_slot = moby_play_sound(0, 4, moby_array + (pvars->ids << 8));
        }
        if (pvars->done == 0) {
            moby_set_state(moby, 1, -1);
        }
        pvars->progress += 1;
        if (pvars->progress >= pvars->duration) {
            pvars->progress = pvars->duration;
            moby_set_state(moby, 4, -1);
        }
        sliding_segments_place(moby);
        break;
    }
    case 4: {
        struct SoundSlot *sound;
        s32 sound_slot = pvars->sound_slot;
        if (sound_slot != -1) {
            sound = (struct SoundSlot *)(sound_slots_base + (sound_slot << 7));
            if (sound->owner == moby_array_003AECC0 + (pvars->ids << 8) && sound->state != 0) {
                sound_stop(sound_slot);
            }
        }
        pvars->sound_slot = -1;
        pvars->progress = pvars->duration;
        if (pvars->done == 0) {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L19_003AECC0 */

/* localdecomp:start func_L19_003AEFA8 */
extern u8 *moby_array_003AD358;

/* Sets up the sliding segments: converts the duration from seconds to frames, records where each
   listed moby stands (the extended positions) and starts retracted and counting down, or fully
   extended if the done flag is already set. */
void sliding_segments_init(struct Moby *moby)
{
    struct SlidingSegmentsVars *pvars = moby->pvar;
    s32 i;
    s32 *ids;
    u8 *positions;

    pvars->duration = (s32)((f32)pvars->duration * 5e+01f);
    pvars->sound_slot = -1;
    i = 0;
    if (pvars->ids >= 0) {
        ids = &pvars->ids;
        positions = &pvars->positions;
        do {
            i++;
            *(vu0_q *)positions = *(vu0_q *)&((struct Moby *)moby_array_003AD358)[*ids].position;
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
