#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_32.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x34];
    s32 f34;
} S_Sub_003C3E50;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x47];
    S_Sub_003C3E50 *f68;
} VoiceLineControllerMoby;
typedef struct {
    u8 pad0[0x24];
    s32 f24;
    u8 pad1[0x44];
    s32 f6C;
    s16 f70;
    u8 pad2[4];
    s16 f76;
    u8 pad3[0x1C];
    s32 f94;
    s16 f98;
    u8 pad4[4];
    s16 f9E;
} SoundStreamStateView;

/* localdecomp:start func_L32_003C3E50 */
extern SoundStreamStateView sound_stream_state;
extern void voice_line_controller_init(void *);
extern void voice_line_controller_watch(VoiceLineControllerMoby *);
extern void voice_line_controller_play_next(void *);
extern void moby_set_state(u8 *, s32, s32);

/* Update of a voice-line controller: initializes it, starts the next requested line when no
   voice stream is busy and none of its own is playing, and watches the current one. */
void voice_line_controller_update(VoiceLineControllerMoby *moby) {
    S_Sub_003C3E50 *pvars = moby->f68;

    if (moby->f20 == 0) {
        voice_line_controller_init(moby);
        moby_set_state((u8 *)moby, 1, -1);
    }
    if (sound_stream_state.f6C == 0 && sound_stream_state.f24 == -1 && sound_stream_state.f94 == 0 && pvars->f34 == 0) {
        voice_line_controller_play_next(moby);
    }
    voice_line_controller_watch(moby);
}
/* localdecomp:end func_L32_003C3E50 */

/* localdecomp:start func_L32_003C3EE8 */
/* Initializes the voice-line controller: clears its five request flags and the playing flag. */
void voice_line_controller_init(void *moby) {
    unsigned char *bytes = moby;
    int *pvars = *(int **)(bytes + 0x68);
    bytes[0x30] = 0xFF;
    pvars[8] = 0; pvars[9] = 0; pvars[10] = 0; pvars[11] = 0; pvars[12] = 0; pvars[13] = 0;
}
/* localdecomp:end func_L32_003C3EE8 */

/* localdecomp:start func_L32_003C3F10 */
extern SoundStreamStateView sound_stream_state;
extern void stream_voice_play_preloaded(void);

/* Clears the controller's playing flag once the voice stream is done, and starts a preloaded
   voice that is waiting. */
void voice_line_controller_watch(VoiceLineControllerMoby *moby) {
    S_Sub_003C3E50 *pvars = moby->f68;

    if (sound_stream_state.f70 >= 7000) {
        if (pvars->f34 != 0) {
            pvars->f34 = 0;
        }
    }
    if (sound_stream_state.f76 == 0 && sound_stream_state.f9E == 3 && sound_stream_state.f98 < 7000) {
        stream_voice_play_preloaded();
        pvars->f34 = 0;
    }
}
/* localdecomp:end func_L32_003C3F10 */

/* localdecomp:start func_L32_003C3F98 */
/* Asks the voice-line controller to play one of its lines: kinds 0 to 3 and 6 set a request
   flag, 4 and 5 do nothing. */
void voice_line_controller_request(void *moby, s32 kind) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    switch (kind) {
    case 0:
        *(s32 *)((u8 *)pvars + 0x20) = 1;
        return;
    case 1:
        *(s32 *)((u8 *)pvars + 0x24) = 1;
        return;
    case 2:
        *(s32 *)((u8 *)pvars + 0x28) = 1;
        return;
    case 3:
        *(s32 *)((u8 *)pvars + 0x2C) = 1;
        return;
    case 6:
        *(s32 *)((u8 *)pvars + 0x30) = 1;
        break;
    case 4:
    case 5:
        break;
    }
}
/* localdecomp:end func_L32_003C3F98 */

/* localdecomp:start func_L32_003C4000 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    u8 pad1C[4];
    s32 f20;
    s32 f24;
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
} VoiceLineControllerVars;

typedef struct {
    u8 pad0[0x1B04];
    s32 f1B04;
    u8 pad1B08[0x30];
    s32 f1B38;
    u8 pad1B3C[0x25C4 - 0x1B3C];
    s32 f25C4;
} VoiceLineHeroView;

extern VoiceLineHeroView hero;
extern void stream_voice_request(s32, s32);

/* Plays the first pending voice line and marks the controller busy. After the five requested
   kinds it checks two one-time lines triggered by the hero's state (hero +0x1B04 equal to 3, and
   hero state 0xAD). */
void voice_line_controller_play_next(void *moby) {
    VoiceLineControllerVars *pvars = *(VoiceLineControllerVars **)((u8 *)moby + 0x68);

    if (pvars->f20 != 0) {
        pvars->f20 = 0;
        stream_voice_request((pvars->f0 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (pvars->f24 != 0) {
        pvars->f24 = 0;
        stream_voice_request((pvars->f4 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (pvars->f28 != 0) {
        pvars->f28 = 0;
        stream_voice_request((pvars->f8 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (pvars->f2C != 0) {
        pvars->f2C = 0;
        stream_voice_request((pvars->fC & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (pvars->f30 != 0) {
        pvars->f30 = 0;
        stream_voice_request((pvars->f18 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (hero.f1B04 == 3 && ((*(u8 *)&hero.f1B38 ^ 1) & 1)) {
        hero.f1B38 |= 1;
        stream_voice_request((pvars->f10 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    } else if (hero.f25C4 == 0xAD && !(hero.f1B38 & 2)) {
        hero.f1B38 |= 2;
        stream_voice_request((pvars->f14 & 0x3FFF) + 2000, 0);
        pvars->f34 = 1;
    }
}
/* localdecomp:end func_L32_003C4000 */
