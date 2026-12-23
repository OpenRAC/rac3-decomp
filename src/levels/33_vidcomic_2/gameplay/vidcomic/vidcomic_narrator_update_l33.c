#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"

typedef struct { u8 p0[0x24]; s32 w24; u8 p28[0x44]; s32 w6C; u8 p70[0x24]; s32 w94; } VoiceStreamIdleFields;
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0x47]; u8 *p68; } VidcomicNarratorMoby;
typedef struct { u8 p0[0x28]; s32 w28; } S_003BC3A8_q;

typedef struct { u8 pad0[0x28]; s32 f28; } S_003BC478_P;
typedef struct { u8 pad0[0x68]; S_003BC478_P *f68; } S_003BC478_A;
typedef struct {
    u8 pad0[0x70]; s16 f70; u8 pad72[4]; s16 f76;
    u8 pad78[0x20]; s16 f98; u8 pad9A[4]; s16 f9E;
} S_1CCFD0_003BC478;

extern void stream_voice_play_preloaded(void *);

/* localdecomp:start func_L33_003BC3A8 */
extern VoiceStreamIdleFields sound_stream_state;
extern void vidcomic_narrator_init(u8 *);
extern void vidcomic_narrator_watch_stream(u8 *);
extern void vidcomic_narrator_request_line(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Update of the level's voice line moby: sets itself up in state 0, picks the next line to play
   while the voice stream is idle and none is pending, and then watches the stream. */
void vidcomic_narrator_update_l33(u8 *moby) {
    VidcomicNarratorMoby *self = (VidcomicNarratorMoby *)moby;
    S_003BC3A8_q *pvars = (S_003BC3A8_q *)self->p68;
    if (self->b20 == 0) {
        vidcomic_narrator_init(moby);
        moby_set_state(moby, 1, -1);
    }
    if (sound_stream_state.w6C == 0 && sound_stream_state.w24 == -1 && sound_stream_state.w94 == 0 && pvars->w28 == 0) {
        vidcomic_narrator_request_line(moby);
    }
    vidcomic_narrator_watch_stream(moby);
}
/* localdecomp:end func_L33_003BC3A8 */

/* localdecomp:start func_L33_003BC440 */
extern s32 vidcomic_health_upgrade_count(void);

/* Sets up the voice line moby: records the current number of set bits in `vidcomic_health_upgrade_bits` and marks no
   line as pending. */
void vidcomic_narrator_init(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);
    moby[0x30] = 0xFF;
    pvars[0x24 / 4] = vidcomic_health_upgrade_count();
    pvars[0x28 / 4] = 0;
}
/* localdecomp:end func_L33_003BC440 */

/* localdecomp:start func_L33_003BC478 */
/* Clears the pending flag once the voice stream is busy with a sound numbered 7000 or higher,
   and starts a preloaded voice line when one is waiting and ready. */
void vidcomic_narrator_watch_stream(u8 *moby) {
    S_003BC478_P *pvars = ((S_003BC478_A *)moby)->f68;

    if ((*(S_1CCFD0_003BC478 *)&sound_stream_state).f70 >= 7000) {
        if (pvars->f28 != 0) {
            pvars->f28 = 0;
        }
    }
    if ((*(S_1CCFD0_003BC478 *)&sound_stream_state).f76 == 0 && (*(S_1CCFD0_003BC478 *)&sound_stream_state).f9E == 3 && (*(S_1CCFD0_003BC478 *)&sound_stream_state).f98 < 7000) {
        stream_voice_play_preloaded(&sound_stream_state);
        pvars->f28 = 0;
    }
}
/* localdecomp:end func_L33_003BC478 */

/* localdecomp:start func_L33_003BC500 */
typedef struct {
    u8 pad0[0x1B04];
    s32 f1B04;
    u8 pad1B08[0x30];
    s32 f1B38;
} VidcomicNarratorHeroView;

typedef struct {
    s32 cuboid_line;
    s32 first_line;
    s32 count_line;
    u8 padC[0x14];
    s32 cuboid;
    s32 last_count;
    s32 line_pending;
} VidcomicNarratorVars;

extern u8 hero[];
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(s32, s32);
extern s32 vidcomic_health_upgrade_count(void);

/* Requests the next voice line that is due: one when the hero first enters the cuboid at
   pvars+0x20, one once at the start, and one each time the number of set bits in `vidcomic_health_upgrade_bits`
   changes. Marks a line as pending. */
void vidcomic_narrator_request_line(u8 *moby) {
    VidcomicNarratorVars *pvars = *(VidcomicNarratorVars **)(moby + 0x68);

    if (!(((VidcomicNarratorHeroView *)hero)->f1B38 & 2) && pvars->cuboid != -1 &&
        point_in_cuboid(hero + 0x80, pvars->cuboid, 0) != 0) {
        ((VidcomicNarratorHeroView *)hero)->f1B38 |= 2;
        stream_voice_request((pvars->cuboid_line & 0x3FFF) + 0x7D0, 0);
        pvars->line_pending = 1;
    }
    if (((VidcomicNarratorHeroView *)hero)->f1B04 == 4 && ((hero[0x1B38] ^ 1) & 1)) {
        ((VidcomicNarratorHeroView *)hero)->f1B38 |= 1;
        stream_voice_request((pvars->first_line & 0x3FFF) + 0x7D0, 0);
        pvars->line_pending = 1;
    } else if (pvars->last_count != vidcomic_health_upgrade_count()) {
        pvars->last_count = vidcomic_health_upgrade_count();
        stream_voice_request((pvars->count_line & 0x3FFF) + 0x7D0, 0);
        pvars->line_pending = 1;
    }
}
/* localdecomp:end func_L33_003BC500 */
