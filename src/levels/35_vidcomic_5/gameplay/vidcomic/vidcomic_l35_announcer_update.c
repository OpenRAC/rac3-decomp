#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x84];
    s32 f84;
} S_Sub_003BC958;
typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad1[0x47];
    S_Sub_003BC958 *f68;
} VidcomicAnnouncerMoby;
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
} VidcomicSoundStreamState;

/* localdecomp:start func_L35_003BC958 */
extern VidcomicSoundStreamState sound_stream_state;
extern void vidcomic_l35_announcer_init(void *);
extern void vidcomic_l35_announcer_cancel_line(VidcomicAnnouncerMoby *);
extern void vidcomic_announcer_play_next(void *);
extern void moby_set_state(u8 *, s32, s32);

/* Update of the level's line announcer (probably voice-over): initializes it, plays the next due
   line when nothing else is playing, and drops its own line when it has to. */
void vidcomic_l35_announcer_update(VidcomicAnnouncerMoby *moby) {
    S_Sub_003BC958 *pvars = moby->f68;

    if (moby->f20 == 0) {
        vidcomic_l35_announcer_init(moby);
        moby_set_state((u8 *)moby, 1, -1);
    }
    if (sound_stream_state.f6C == 0 && sound_stream_state.f24 == -1 && sound_stream_state.f94 == 0 && pvars->f84 == 0) {
        vidcomic_announcer_play_next(moby);
    }
    vidcomic_l35_announcer_cancel_line(moby);
}
/* localdecomp:end func_L35_003BC958 */

/* localdecomp:start func_L35_003BC9F0 */
typedef struct {
    u8 pad0[0x60];
    s32 f60; s32 f64; s32 f68; s32 f6C; s32 f70; s32 f74; s32 f78; s32 f7C; s32 f80; s32 f84;
} S_L35_9F0;

/* Initializes the announcer: clears its progress and once-only trigger flags. */
void vidcomic_l35_announcer_init(void *moby) {
    S_L35_9F0 *pvars = (S_L35_9F0 *)((VidcomicAnnouncerMoby *)moby)->f68;

    *((u8 *)moby + 0x30) = 0xFF;
    pvars->f60 = 0;
    pvars->f64 = 0;
    pvars->f68 = 0;
    pvars->f6C = 0;
    pvars->f70 = 0;
    pvars->f74 = 0;
    pvars->f78 = 0;
    pvars->f7C = 0;
    pvars->f80 = 0;
    pvars->f84 = 0;
}
/* localdecomp:end func_L35_003BC9F0 */

/* localdecomp:start func_L35_003BCA28 */
extern VidcomicSoundStreamState sound_stream_state;
extern s32 stream_voice_play_preloaded(void);

/* Clears the announcer's pending flag when the line state at `sound_stream_state` shows a line numbered
   7000 or more, or cancels the line through `stream_voice_play_preloaded` in one particular state of it. */
void vidcomic_l35_announcer_cancel_line(VidcomicAnnouncerMoby *moby)
{
    S_Sub_003BC958 *pvars = moby->f68;

    if (sound_stream_state.f70 >= 0x1B58) {
        if (pvars->f84 != 0) {
            pvars->f84 = 0;
            sound_stream_state.f24 = -1;
        }
    }
    if (sound_stream_state.f76 == 0 && sound_stream_state.f9E == 3 && sound_stream_state.f98 < 0x1B58) {
        stream_voice_play_preloaded();
        pvars->f84 = 0;
    }
}
/* localdecomp:end func_L35_003BCA28 */

/* localdecomp:start func_L35_003BCAB8 */
typedef struct {
    u8 pad0[0x48];
    f32 f48;
} VidcomicAnnouncerHazardVars;
typedef struct {
    u8 pad0[0x68];
    VidcomicAnnouncerHazardVars *f68;
    u8 pad1[0x100 - 0x6C];
} VidcomicAnnouncerHazardMoby;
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
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
} VidcomicAnnouncerVars;
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad1[0x1B04 - 0x90];
    s32 f1B04;
    u8 pad2[0x1B38 - 0x1B08];
    u32 f1B38;
    u8 pad3[0x25C4 - 0x1B3C];
    s32 f25C4;
} VidcomicAnnouncerHero;

extern VidcomicAnnouncerHero hero;
extern VidcomicAnnouncerHazardMoby *vidcomic_moby_base_l35; __asm__(".extern D_L35_001DF89C, 4");
extern f32 vidcomic_hazard_damage_depth; __asm__(".extern D_L35_001DEAA4, 16");
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(int, int);

/* Plays the announcer's next due line: first the five opening lines in order, then lines tied to
   the hero entering cuboids, his state, the hazard reaching him and similar events, each once. */
void vidcomic_announcer_play_next(void *moby) {
    VidcomicAnnouncerVars *pvars = (VidcomicAnnouncerVars *)((VidcomicAnnouncerMoby *)moby)->f68;
    VidcomicAnnouncerHazardVars *hazard_pvars;

    if (((u8)hero.f1B38 ^ 1) & 1) {
        switch (pvars->f60) {
        case 0:
            stream_voice_request((pvars->snd[0] & 0x3FFF) + 0x7D0, 0);
            break;
        case 1:
            stream_voice_request((pvars->snd[1] & 0x3FFF) + 0x7D0, 0);
            break;
        case 2:
            stream_voice_request((pvars->snd[2] & 0x3FFF) + 0x7D0, 0);
            break;
        case 3:
            stream_voice_request((pvars->snd[3] & 0x3FFF) + 0x7D0, 0);
            break;
        case 4:
            stream_voice_request((pvars->snd[4] & 0x3FFF) + 0x7D0, 0);
            hero.f1B38 |= 1;
            break;
        }
        pvars->f84 = 1;
        pvars->f60++;
    } else if (pvars->f64 == 0 && pvars->key50 != -1 && point_in_cuboid(hero.pos, pvars->key50, 0) != 0) {
        pvars->f64 = 1;
        stream_voice_request((pvars->snd[7] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f68 == 0 && pvars->key54 != -1 && point_in_cuboid(hero.pos, pvars->key54, 0) != 0) {
        pvars->f68 = 1;
        stream_voice_request((pvars->snd[8] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f6C == 0 && pvars->key58 != -1 && point_in_cuboid(hero.pos, pvars->key58, 0) != 0) {
        pvars->f6C = 1;
        stream_voice_request((pvars->snd[9] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f7C == 0 && pvars->key48 != -1 && point_in_cuboid(hero.pos, pvars->key48, 0) != 0) {
        pvars->f7C = 1;
        stream_voice_request((pvars->snd[5] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f80 == 0 && pvars->key4C != -1 && point_in_cuboid(hero.pos, pvars->key4C, 0) != 0) {
        pvars->f80 = 1;
        stream_voice_request((pvars->snd[6] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (!(hero.f1B38 & 4) && pvars->key44 != -1 && point_in_cuboid(hero.pos, pvars->key44, 0) != 0) {
        hero.f1B38 |= 4;
        stream_voice_request((pvars->snd[10] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f70 == 0 && hero.f25C4 == 0xA0) {
        pvars->f70 = 1;
        stream_voice_request((pvars->snd[11] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f74 == 0 && pvars->key40 != -1 && point_in_cuboid(hero.pos, pvars->key40, 0) != 0) {
        pvars->f74 = 1;
        stream_voice_request((pvars->snd[12] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (pvars->f78 == 0 && pvars->key5C != -1 && (hazard_pvars = vidcomic_moby_base_l35[pvars->key5C].f68) != 0
               && hero.pos[2] + vidcomic_hazard_damage_depth < hazard_pvars->f48) {
        pvars->f78 = 1;
        stream_voice_request((pvars->snd[13] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    } else if (!(hero.f1B38 & 2) && hero.f1B04 == 2) {
        hero.f1B38 |= 2;
        stream_voice_request((pvars->snd[14] & 0x3FFF) + 0x7D0, 0);
        pvars->f84 = 1;
    }
}
/* localdecomp:end func_L35_003BCAB8 */
