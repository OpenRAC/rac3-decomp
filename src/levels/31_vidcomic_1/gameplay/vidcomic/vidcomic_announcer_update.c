#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"
#include "structs/moby.h"

typedef struct S_003B4630_1 {
    /* 0x00 */ u8 unk_00[0x1C];
    /* 0x1C */ s32 unk_1C;
} S_003B4630_1;

typedef struct {
    u8 pad0[0x70];
    s16 unk_70;
    u8 pad72[4];
    s16 unk_76;
    u8 pad78[0x98 - 0x78];
    s16 unk_98;
    u8 pad9A[4];
    s16 unk_9E;
} S_1CCFD0;

extern s32 stream_voice_play_preloaded(void);

/* localdecomp:start func_L31_003B4630 */
extern StreamState sound_stream_state;
extern void vidcomic_announcer_init();
extern void moby_set_state(struct Moby *, s32, s32);
extern void vidcomic_announcer_pick_line(struct Moby *);
extern void vidcomic_announcer_track_line(struct Moby *);

/* Update of the vid-comic announcer: sets it up in state 0, looks for a new line to say while no
   speech is busy, and tracks the current one. */
void vidcomic_announcer_update(struct Moby *moby) {
    S_003B4630_1 *pvars = moby->pvar;
    StreamState *speech;

    if (moby->state == 0) {
        vidcomic_announcer_init();
        moby_set_state(moby, 1, -1);
    }
    speech = &sound_stream_state;
    if (speech->channels[1].handle == 0 && speech->voice_request == -1 && speech->channels[2].handle == 0 && pvars->unk_1C == 0) {
        vidcomic_announcer_pick_line(moby);
    }
    vidcomic_announcer_track_line(moby);
}
/* localdecomp:end func_L31_003B4630 */

/* localdecomp:start func_L31_003B46C8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ u8 unk_14[4];
    /* 0x18 */ s32 unk_18;
} S_003B46C8_1;
/* Initializes the announcer: sets its byte to 0xFF and clears two of its said-it flags. */
void vidcomic_announcer_init(struct Moby *moby) {
    S_003B46C8_1 *pvars = moby->pvar;
    moby->update_dist = 0xFF;
    pvars->unk_18 = 0;
    pvars->unk_10 = 0;
}
/* localdecomp:end func_L31_003B46C8 */

/* localdecomp:start func_L31_003B46E0 */
/* Clears the announcer's pending flag once a line numbered 7000 or more is current, or after
   starting the preloaded line in one particular speech state. */
void vidcomic_announcer_track_line(struct Moby *moby) {
    S_003B4630_1 *pvars = moby->pvar;

    if ((*(S_1CCFD0 *)&sound_stream_state).unk_70 >= 7000) {
        if (pvars->unk_1C != 0) {
            pvars->unk_1C = 0;
        }
    }
    if ((*(S_1CCFD0 *)&sound_stream_state).unk_76 == 0 && (*(S_1CCFD0 *)&sound_stream_state).unk_9E == 3 && (*(S_1CCFD0 *)&sound_stream_state).unk_98 < 7000) {
        stream_voice_play_preloaded();
        pvars->unk_1C = 0;
    }
}
/* localdecomp:end func_L31_003B46E0 */

/* localdecomp:start func_L31_003B4768 */
typedef struct {
    s32 first_area_line;
    s32 first_hit_line;
    s32 second_area_line;
    s32 unk_0C;
    s32 said_second_area;
    s32 unk_14;
    s32 said_first_area;
    s32 pending;
    s32 second_cuboid;
    s32 first_cuboid;
} VidcomicAnnouncerPvars;
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ f32 unk_30;
    /* 0x34 */ u8 unk_34[0x80 - 0x34];
} VidcomicAnnouncerCuboid;
extern struct Hero hero;
extern s32 vidcomic_spawner_frame_counter; __asm__(".extern D_L31_001DF340, 16");
extern VidcomicAnnouncerCuboid *vidcomic_cuboid_array; __asm__(".extern D_L31_001DF880, 16");
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(s32, s32);

/*
 * Picks an announcer line to request: one the first time the hero's word is set, one once he
 * enters the first cuboid or passes its x, and one for the second cuboid. Each is said once.
 */
void vidcomic_announcer_pick_line(struct Moby *moby) {
    VidcomicAnnouncerPvars *pvars = (VidcomicAnnouncerPvars *)moby->pvar;

    if (hero.vidcomic_weapon != 0 && !(hero.vidcomic_flags & 2)) {
        hero.vidcomic_flags |= 2;
        if (vidcomic_spawner_frame_counter >= 0xB) {
            stream_voice_request((pvars->first_hit_line & 0x3FFF) + 0x7D0, 0);
            pvars->pending = 1;
            return;
        }
    }
    if (pvars->first_cuboid != -1) {
        if ((point_in_cuboid(&hero.pos.x, pvars->first_cuboid, 0) != 0 || vidcomic_cuboid_array[pvars->first_cuboid].unk_30 < hero.pos.x) &&
            (((u8)hero.vidcomic_flags ^ 1) & 1) && pvars->said_first_area == 0) {
            pvars->said_first_area = 1;
            if (vidcomic_spawner_frame_counter >= 0xB) {
                stream_voice_request((pvars->first_area_line & 0x3FFF) + 0x7D0, 0);
                pvars->pending = 1;
                return;
            }
        }
    }
    if (pvars->second_cuboid != -1) {
        if (point_in_cuboid(&hero.pos.x, pvars->second_cuboid, 0) != 0 || vidcomic_cuboid_array[pvars->second_cuboid].unk_30 < hero.pos.x) {
            if (pvars->said_second_area == 0) {
                pvars->said_second_area = 1;
                stream_voice_request((pvars->second_area_line & 0x3FFF) + 0x7D0, 0);
                pvars->pending = 1;
            }
        }
    }
}
/* localdecomp:end func_L31_003B4768 */
