#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/audio_types.h"
#include "structs/stream.h"

typedef struct {
    u8 pad0[0x84];
    s32 unk_84;
} S_Sub;

/* localdecomp:start func_L35_003BC958 */
extern StreamState sound_stream_state;
extern void vidcomic_l35_announcer_init(struct Moby *);
extern void vidcomic_l35_announcer_cancel_line(struct Moby *);
extern void vidcomic_announcer_play_next(struct Moby *);
extern void moby_set_state(u8 *, s32, s32);

/* Update of the level's line announcer (probably voice-over): initializes it, plays the next due
   line when nothing else is playing, and drops its own line when it has to. */
void vidcomic_l35_announcer_update(struct Moby *moby) {
    S_Sub *pvars = moby->pvar;

    if (moby->state == 0) {
        vidcomic_l35_announcer_init(moby);
        moby_set_state((u8 *)moby, 1, -1);
    }
    if (sound_stream_state.channels[1].handle == 0 && sound_stream_state.voice_request == -1 && sound_stream_state.channels[2].handle == 0 && pvars->unk_84 == 0) {
        vidcomic_announcer_play_next(moby);
    }
    vidcomic_l35_announcer_cancel_line(moby);
}
/* localdecomp:end func_L35_003BC958 */

/* localdecomp:start func_L35_003BC9F0 */

/* Initializes the announcer: clears its progress and once-only trigger flags. */
void vidcomic_l35_announcer_init(struct Moby *moby) {
    struct VidcomicAnnouncerVars *pvars = moby->pvar;

    *(&moby->update_dist) = 0xFF;
    pvars->state = 0;
    pvars->unk_64 = 0;
    pvars->unk_68 = 0;
    pvars->unk_6C = 0;
    pvars->unk_70 = 0;
    pvars->unk_74 = 0;
    pvars->unk_78 = 0;
    pvars->unk_7C = 0;
    pvars->unk_80 = 0;
    pvars->unk_84 = 0;
}
/* localdecomp:end func_L35_003BC9F0 */

/* localdecomp:start func_L35_003BCA28 */
extern s32 stream_voice_play_preloaded(void);

/* Clears the announcer's pending flag when the line state at `sound_stream_state` shows a line numbered
   7000 or more, or cancels the line through `stream_voice_play_preloaded` in one particular state of it. */
void vidcomic_l35_announcer_cancel_line(struct Moby *moby)
{
    S_Sub *pvars = moby->pvar;

    if (sound_stream_state.channels[1].track >= 0x1B58) {
        if (pvars->unk_84 != 0) {
            pvars->unk_84 = 0;
            sound_stream_state.voice_request = -1;
        }
    }
    if (sound_stream_state.channels[1].state == 0 && sound_stream_state.channels[2].state == 3 && sound_stream_state.channels[2].track < 0x1B58) {
        stream_voice_play_preloaded();
        pvars->unk_84 = 0;
    }
}
/* localdecomp:end func_L35_003BCA28 */

/* localdecomp:start func_L35_003BCAB8 */
typedef struct {
    u8 pad0[0x48];
    f32 unk_48;
} VidcomicAnnouncerHazardVars;
typedef struct {
    s32 snd[16];
    s32 key40;
    s32 key44;
    s32 key48;
    s32 key4C;
    s32 key50;
    s32 key54;
    s32 key58;
    s32 key5C;
    s32 unk_60;
    s32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    s32 unk_70;
    s32 unk_74;
    s32 unk_78;
    s32 unk_7C;
    s32 unk_80;
    s32 unk_84;
} VidcomicAnnouncerVars;

extern struct Hero hero;
extern struct Moby *vidcomic_moby_base_l35; __asm__(".extern D_L35_001DF89C, 4");
extern f32 vidcomic_hazard_damage_depth; __asm__(".extern D_L35_001DEAA4, 16");
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(int, int);

/* Plays the announcer's next due line: first the five opening lines in order, then lines tied to
   the hero entering cuboids, his state, the hazard reaching him and similar events, each once. */
void vidcomic_announcer_play_next(struct Moby *moby) {
    struct VidcomicAnnouncerVars *pvars = moby->pvar;
    VidcomicAnnouncerHazardVars *hazard_pvars;

    if (((u8)hero.vidcomic_flags ^ 1) & 1) {
        switch (pvars->state) {
        case 0:
            stream_voice_request((pvars->snd_0 & 0x3FFF) + 0x7D0, 0);
            break;
        case 1:
            stream_voice_request((pvars->snd_4 & 0x3FFF) + 0x7D0, 0);
            break;
        case 2:
            stream_voice_request((pvars->snd_8 & 0x3FFF) + 0x7D0, 0);
            break;
        case 3:
            stream_voice_request((pvars->snd_C & 0x3FFF) + 0x7D0, 0);
            break;
        case 4:
            stream_voice_request((pvars->snd_10 & 0x3FFF) + 0x7D0, 0);
            hero.vidcomic_flags |= 1;
            break;
        }
        pvars->unk_84 = 1;
        pvars->state++;
    } else if (pvars->unk_64 == 0 && pvars->unk_50 != -1 && point_in_cuboid(&hero.pos.x, pvars->unk_50, 0) != 0) {
        pvars->unk_64 = 1;
        stream_voice_request((pvars->snd_1C & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (pvars->unk_68 == 0 && pvars->unk_54 != -1 && point_in_cuboid(&hero.pos.x, pvars->unk_54, 0) != 0) {
        pvars->unk_68 = 1;
        stream_voice_request((pvars->snd_20 & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (pvars->unk_6C == 0 && pvars->unk_58 != -1 && point_in_cuboid(&hero.pos.x, pvars->unk_58, 0) != 0) {
        pvars->unk_6C = 1;
        stream_voice_request((pvars->snd_24 & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (pvars->unk_7C == 0 && pvars->unk_48 != -1 && point_in_cuboid(&hero.pos.x, pvars->unk_48, 0) != 0) {
        pvars->unk_7C = 1;
        stream_voice_request((pvars->snd_14 & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (pvars->unk_80 == 0 && pvars->unk_4C != -1 && point_in_cuboid(&hero.pos.x, pvars->unk_4C, 0) != 0) {
        pvars->unk_80 = 1;
        stream_voice_request((pvars->snd_18 & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (!(hero.vidcomic_flags & 4) && pvars->unk_44 != -1 && point_in_cuboid(&hero.pos.x, pvars->unk_44, 0) != 0) {
        hero.vidcomic_flags |= 4;
        stream_voice_request((pvars->snd_28 & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (pvars->unk_70 == 0 && hero.state == 0xA0) {
        pvars->unk_70 = 1;
        stream_voice_request((pvars->snd_2C & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (pvars->unk_74 == 0 && pvars->unk_40 != -1 && point_in_cuboid(&hero.pos.x, pvars->unk_40, 0) != 0) {
        pvars->unk_74 = 1;
        stream_voice_request((pvars->snd_30 & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (pvars->unk_78 == 0 && pvars->unk_5C != -1 && (hazard_pvars = vidcomic_moby_base_l35[pvars->unk_5C].pvar) != 0
               && hero.pos.z + vidcomic_hazard_damage_depth < hazard_pvars->unk_48) {
        pvars->unk_78 = 1;
        stream_voice_request((pvars->snd_34 & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    } else if (!(hero.vidcomic_flags & 2) && hero.vidcomic_weapon == 2) {
        hero.vidcomic_flags |= 2;
        stream_voice_request((pvars->snd_38 & 0x3FFF) + 0x7D0, 0);
        pvars->unk_84 = 1;
    }
}
/* localdecomp:end func_L35_003BCAB8 */
