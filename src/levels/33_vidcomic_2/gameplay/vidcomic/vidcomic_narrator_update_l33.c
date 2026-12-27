#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_2.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ s32 unk_28;
} S_003BC3A8_q;


extern void stream_voice_play_preloaded(void *);

/* localdecomp:start func_L33_003BC3A8 */
extern StreamState sound_stream_state;
extern void vidcomic_narrator_init(struct Moby *);
extern void vidcomic_narrator_watch_stream(struct Moby *);
extern void vidcomic_narrator_request_line(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);

/* Update of the level's voice line moby: sets itself up in state 0, picks the next line to play
   while the voice stream is idle and none is pending, and then watches the stream. */
void vidcomic_narrator_update_l33(struct Moby *moby) {
    struct Moby *self = moby;
    S_003BC3A8_q *pvars = self->pvar;
    if (self->state == 0) {
        vidcomic_narrator_init(moby);
        moby_set_state(moby, 1, -1);
    }
    if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0 && pvars->unk_28 == 0) {
        vidcomic_narrator_request_line(moby);
    }
    vidcomic_narrator_watch_stream(moby);
}
/* localdecomp:end func_L33_003BC3A8 */

/* localdecomp:start func_L33_003BC440 */
extern s32 vidcomic_health_upgrade_count(void);

/* Sets up the voice line moby: records the current number of set bits in `vidcomic_health_upgrade_bits` and marks no
   line as pending. */
void vidcomic_narrator_init(struct Moby *moby) {
    struct VidcomicNarratorVars *pvars = moby->pvar;
    moby->update_dist = 0xFF;
    pvars->last_count = vidcomic_health_upgrade_count();
    pvars->line_pending = 0;
}
/* localdecomp:end func_L33_003BC440 */

/* localdecomp:start func_L33_003BC478 */
/* Clears the pending flag once the voice stream is busy with a sound numbered 7000 or higher,
   and starts a preloaded voice line when one is waiting and ready. */
void vidcomic_narrator_watch_stream(struct Moby *moby) {
    struct VidcomicNarratorVars *pvars = moby->pvar;

    if ((*(VidcomicNarratorUpdateL34View *)&sound_stream_state).unk_70 >= 7000) {
        if (pvars->line_pending != 0) {
            pvars->line_pending = 0;
        }
    }
    if ((*(VidcomicNarratorUpdateL34View *)&sound_stream_state).unk_76 == 0 && (*(VidcomicNarratorUpdateL34View *)&sound_stream_state).unk_9E == 3 && (*(VidcomicNarratorUpdateL34View *)&sound_stream_state).unk_98 < 7000) {
        stream_voice_play_preloaded(&sound_stream_state);
        pvars->line_pending = 0;
    }
}
/* localdecomp:end func_L33_003BC478 */

/* localdecomp:start func_L33_003BC500 */

typedef struct {
    s32 cuboid_line;
    s32 first_line;
    s32 count_line;
    u8 padC[0x14];
    s32 cuboid;
    s32 last_count;
    s32 line_pending;
} VidcomicNarratorVars;

extern struct Hero hero;
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(s32, s32);

/* Requests the next voice line that is due: one when the hero first enters the cuboid at
   pvars+0x20, one once at the start, and one each time the number of set bits in `vidcomic_health_upgrade_bits`
   changes. Marks a line as pending. */
void vidcomic_narrator_request_line(struct Moby *moby) {
    struct VidcomicNarratorVars *pvars = moby->pvar;

    if (!(hero.vidcomic_flags & 2) && pvars->cuboid != -1 &&
        point_in_cuboid(&hero.pos, pvars->cuboid, 0) != 0) {
        hero.vidcomic_flags |= 2;
        stream_voice_request((pvars->cuboid_line & 0x3FFF) + 0x7D0, 0);
        pvars->line_pending = 1;
    }
    if (hero.vidcomic_weapon == 4 && (((u8)hero.vidcomic_flags ^ 1) & 1)) {
        hero.vidcomic_flags |= 1;
        stream_voice_request((pvars->first_line & 0x3FFF) + 0x7D0, 0);
        pvars->line_pending = 1;
    } else if (pvars->last_count != vidcomic_health_upgrade_count()) {
        pvars->last_count = vidcomic_health_upgrade_count();
        stream_voice_request((pvars->count_line & 0x3FFF) + 0x7D0, 0);
        pvars->line_pending = 1;
    }
}
/* localdecomp:end func_L33_003BC500 */
