#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct S_003B4630_1 { u8 p0[0x1C]; s32 f1C; } S_003B4630_1;
typedef struct S_003B4630_0 { u8 p0[0x20]; u8 f20; u8 p21[0x47]; S_003B4630_1 *f68; } S_003B4630_0;
typedef struct VidcomicAnnouncerSpeechState { u8 p0[0x24]; s32 f24; u8 p28[0x44]; s32 f6C; u8 p70[0x24]; s32 f94; } VidcomicAnnouncerSpeechState;

typedef struct {
    u8 pad0[0x70];
    s16 h70;
    u8 pad72[4];
    s16 h76;
    u8 pad78[0x98 - 0x78];
    s16 h98;
    u8 pad9A[4];
    s16 h9E;
} S_1CCFD0_003B46E0;

extern s32 stream_voice_play_preloaded(void);

/* localdecomp:start func_L31_003B4630 */
extern VidcomicAnnouncerSpeechState sound_stream_state;
extern void vidcomic_announcer_init();
extern void moby_set_state(S_003B4630_0 *, s32, s32);
extern void vidcomic_announcer_pick_line(S_003B4630_0 *);
extern void vidcomic_announcer_track_line(S_003B4630_0 *);

/* Update of the vid-comic announcer: sets it up in state 0, looks for a new line to say while no
   speech is busy, and tracks the current one. */
void vidcomic_announcer_update(S_003B4630_0 *moby) {
    S_003B4630_1 *pvars = moby->f68;
    VidcomicAnnouncerSpeechState *speech;

    if (moby->f20 == 0) {
        vidcomic_announcer_init();
        moby_set_state(moby, 1, -1);
    }
    speech = &sound_stream_state;
    if (speech->f6C == 0 && speech->f24 == -1 && speech->f94 == 0 && pvars->f1C == 0) {
        vidcomic_announcer_pick_line(moby);
    }
    vidcomic_announcer_track_line(moby);
}
/* localdecomp:end func_L31_003B4630 */

/* localdecomp:start func_L31_003B46C8 */
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[4]; s32 f18; } S_003B46C8_1;
typedef struct { u8 p0[0x30]; u8 f30; u8 p31[0x37]; S_003B46C8_1 *f68; } S_003B46C8_0;
/* Initializes the announcer: sets its byte at +0x30 to 0xFF and clears two of its said-it flags. */
void vidcomic_announcer_init(S_003B46C8_0 *moby) {
    S_003B46C8_1 *pvars = moby->f68;
    moby->f30 = 0xFF;
    pvars->f18 = 0;
    pvars->f10 = 0;
}
/* localdecomp:end func_L31_003B46C8 */

/* localdecomp:start func_L31_003B46E0 */
/* Clears the announcer's pending flag once a line numbered 7000 or more is current, or after
   starting the preloaded line in one particular speech state. */
void vidcomic_announcer_track_line(S_003B4630_0 *moby) {
    S_003B4630_1 *pvars = moby->f68;

    if ((*(S_1CCFD0_003B46E0 *)&sound_stream_state).h70 >= 7000) {
        if (pvars->f1C != 0) {
            pvars->f1C = 0;
        }
    }
    if ((*(S_1CCFD0_003B46E0 *)&sound_stream_state).h76 == 0 && (*(S_1CCFD0_003B46E0 *)&sound_stream_state).h9E == 3 && (*(S_1CCFD0_003B46E0 *)&sound_stream_state).h98 < 7000) {
        stream_voice_play_preloaded();
        pvars->f1C = 0;
    }
}
/* localdecomp:end func_L31_003B46E0 */

/* localdecomp:start func_L31_003B4768 */
typedef struct {
    s32 first_area_line;
    s32 first_hit_line;
    s32 second_area_line;
    s32 fC;
    s32 said_second_area;
    s32 f14;
    s32 said_first_area;
    s32 pending;
    s32 second_cuboid;
    s32 first_cuboid;
} VidcomicAnnouncerPvars;
typedef struct {
    u8 pad0[0x80];
    f32 pos[4];
    u8 pad1[0x1B04 - 0x90];
    s32 f1B04;
    u8 pad2[0x1B38 - 0x1B08];
    u32 f1B38;
} VidcomicAnnouncerHeroView;
typedef struct { u8 p0[0x30]; f32 f30; u8 p34[0x80 - 0x34]; } VidcomicAnnouncerCuboid;
extern VidcomicAnnouncerHeroView hero;
extern s32 vidcomic_spawner_frame_counter; __asm__(".extern D_L31_001DF340, 16");
extern VidcomicAnnouncerCuboid *vidcomic_cuboid_array; __asm__(".extern D_L31_001DF880, 16");
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(s32, s32);

/* Picks an announcer line to request: one the first time the hero's word at +0x1B04 is set, one
   once he enters the first cuboid or passes its x, and one for the second cuboid. Each is said
   once. */
void vidcomic_announcer_pick_line(S_003B4630_0 *moby) {
    VidcomicAnnouncerPvars *pvars = (VidcomicAnnouncerPvars *)moby->f68;

    if (hero.f1B04 != 0 && !(hero.f1B38 & 2)) {
        hero.f1B38 |= 2;
        if (vidcomic_spawner_frame_counter >= 0xB) {
            stream_voice_request((pvars->first_hit_line & 0x3FFF) + 0x7D0, 0);
            pvars->pending = 1;
            return;
        }
    }
    if (pvars->first_cuboid != -1) {
        if ((point_in_cuboid(hero.pos, pvars->first_cuboid, 0) != 0 || vidcomic_cuboid_array[pvars->first_cuboid].f30 < hero.pos[0]) &&
            (((u8)hero.f1B38 ^ 1) & 1) && pvars->said_first_area == 0) {
            pvars->said_first_area = 1;
            if (vidcomic_spawner_frame_counter >= 0xB) {
                stream_voice_request((pvars->first_area_line & 0x3FFF) + 0x7D0, 0);
                pvars->pending = 1;
                return;
            }
        }
    }
    if (pvars->second_cuboid != -1) {
        if (point_in_cuboid(hero.pos, pvars->second_cuboid, 0) != 0 || vidcomic_cuboid_array[pvars->second_cuboid].f30 < hero.pos[0]) {
            if (pvars->said_second_area == 0) {
                pvars->said_second_area = 1;
                stream_voice_request((pvars->second_area_line & 0x3FFF) + 0x7D0, 0);
                pvars->pending = 1;
            }
        }
    }
}
/* localdecomp:end func_L31_003B4768 */
