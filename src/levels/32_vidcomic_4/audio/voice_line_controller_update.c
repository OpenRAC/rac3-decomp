#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_4.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/audio_types.h"
#include "structs/stream.h"

typedef struct {
    u8 pad0[0x34];
    s32 unk_34;
} S_Sub;

/* localdecomp:start func_L32_003C3E50 */
extern StreamState sound_stream_state;
extern void voice_line_controller_init(void *);
extern void voice_line_controller_watch(struct Moby *);
extern void voice_line_controller_play_next(struct Moby *);
extern void moby_set_state(u8 *, s32, s32);

/* Update of a voice-line controller: initializes it, starts the next requested line when no
   voice stream is busy and none of its own is playing, and watches the current one. */
void voice_line_controller_update(struct Moby *moby) {
    S_Sub *pvars = moby->pvar;

    if (moby->state == 0) {
        voice_line_controller_init(moby);
        moby_set_state((u8 *)moby, 1, -1);
    }
    if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0 && pvars->unk_34 == 0) {
        voice_line_controller_play_next(moby);
    }
    voice_line_controller_watch(moby);
}
/* localdecomp:end func_L32_003C3E50 */

/* localdecomp:start func_L32_003C3EE8 */
/* Initializes the voice-line controller: clears its five request flags and the playing flag. */
void voice_line_controller_init(void *moby) {
    struct Moby *bytes = moby;
    struct VoiceLineControllerVars *pvars = bytes->pvar;
    bytes->update_dist = 0xFF;
    pvars->unk_20 = 0; pvars->unk_24 = 0; pvars->unk_28 = 0; pvars->unk_2C = 0; pvars->unk_30 = 0; pvars->unk_34 = 0;
}
/* localdecomp:end func_L32_003C3EE8 */

/* localdecomp:start func_L32_003C3F10 */
extern void stream_voice_play_preloaded(void);

/* Clears the controller's playing flag once the voice stream is done, and starts a preloaded
   voice that is waiting. */
void voice_line_controller_watch(struct Moby *moby) {
    S_Sub *pvars = moby->pvar;

    if (sound_stream_state.channels[1].track >= 7000) {
        if (pvars->unk_34 != 0) {
            pvars->unk_34 = 0;
        }
    }
    if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 7000) {
        stream_voice_play_preloaded();
        pvars->unk_34 = 0;
    }
}
/* localdecomp:end func_L32_003C3F10 */

/* localdecomp:start func_L32_003C3F98 */
/* Asks the voice-line controller to play one of its lines: kinds 0 to 3 and 6 set a request
   flag, 4 and 5 do nothing. */
void voice_line_controller_request(struct Moby *moby, s32 kind) {
    struct VoiceLineControllerVars *pvars;

    pvars = moby->pvar;
    switch (kind) {
    case 0:
        pvars->unk_20 = 1;
        return;
    case 1:
        pvars->unk_24 = 1;
        return;
    case 2:
        pvars->unk_28 = 1;
        return;
    case 3:
        pvars->unk_2C = 1;
        return;
    case 6:
        pvars->unk_30 = 1;
        break;
    case 4:
    case 5:
        break;
    }
}
/* localdecomp:end func_L32_003C3F98 */

/* localdecomp:start func_L32_003C4000 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u8 pad1C[4];
    s32 unk_20;
    s32 unk_24;
    s32 unk_28;
    s32 unk_2C;
    s32 unk_30;
    s32 unk_34;
} VoiceLineControllerVars;


extern struct Hero hero;
extern void stream_voice_request(s32, s32);

/* Plays the first pending voice line and marks the controller busy. After the five requested
   kinds it checks two one-time lines triggered by the hero's state (hero +0x1B04 equal to 3, and
   hero state 0xAD). */
void voice_line_controller_play_next(struct Moby *moby) {
    struct VoiceLineControllerVars *pvars = moby->pvar;

    if (pvars->unk_20 != 0) {
        pvars->unk_20 = 0;
        stream_voice_request((pvars->unk_00 & 0x3FFF) + 2000, 0);
        pvars->unk_34 = 1;
    } else if (pvars->unk_24 != 0) {
        pvars->unk_24 = 0;
        stream_voice_request((pvars->unk_04 & 0x3FFF) + 2000, 0);
        pvars->unk_34 = 1;
    } else if (pvars->unk_28 != 0) {
        pvars->unk_28 = 0;
        stream_voice_request((pvars->unk_08 & 0x3FFF) + 2000, 0);
        pvars->unk_34 = 1;
    } else if (pvars->unk_2C != 0) {
        pvars->unk_2C = 0;
        stream_voice_request((pvars->unk_0C & 0x3FFF) + 2000, 0);
        pvars->unk_34 = 1;
    } else if (pvars->unk_30 != 0) {
        pvars->unk_30 = 0;
        stream_voice_request((pvars->unk_18 & 0x3FFF) + 2000, 0);
        pvars->unk_34 = 1;
    } else if (hero.vidcomic_weapon == 3 && (((u8)hero.vidcomic_flags ^ 1) & 1)) {
        hero.vidcomic_flags |= 1;
        stream_voice_request((pvars->unk_10 & 0x3FFF) + 2000, 0);
        pvars->unk_34 = 1;
    } else if (hero.state == 0xAD && !(hero.vidcomic_flags & 2)) {
        hero.vidcomic_flags |= 2;
        stream_voice_request((pvars->unk_14 & 0x3FFF) + 2000, 0);
        pvars->unk_34 = 1;
    }
}
/* localdecomp:end func_L32_003C4000 */
