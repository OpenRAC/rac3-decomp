#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_34.h"
#include "names/levels/shared.h"
#include "names/variants/levels/34_vidcomic_3/gameplay/vidcomic/vidcomic_narrator_update_l34.h"
#include "structs/hero.h"
#include "structs/vidcomic_3_records.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/stream.h"

typedef struct {
    u8 pad0[0x80];
    s32 unk_80;
} Sub;

/* localdecomp:start func_L34_003BEF28 */
extern StreamState sound_stream_state[];
extern void vidcomic_narrator_reset_l34(struct Moby *);
extern void moby_set_state(struct Moby *, s32, s32);
extern void vidcomic_narrator_track_stream_l34(struct Moby *);
extern void vidcomic_narrator_pick_line_l34(struct Moby *);

/* Update of the level's voice line moby: sets itself up in state 0, picks the next line to play
   while the voice stream is idle and none is pending, and then watches the stream. */
void vidcomic_narrator_update_l34(struct Moby *moby) {
    Sub *pvars = moby->pvar;

    if (moby->state == 0) {
        vidcomic_narrator_reset_l34(moby);
        moby_set_state(moby, 1, -1);
    }
    if (sound_stream_state[0].channels[1].handle == 0 && sound_stream_state[0].voice_request == -1 && sound_stream_state[0].channels[2].handle == 0 && pvars->unk_80 == 0) {
        vidcomic_narrator_pick_line_l34(moby);
    }
    vidcomic_narrator_track_stream_l34(moby);
}
/* localdecomp:end func_L34_003BEF28 */

/* localdecomp:start func_L34_003BEFC0 */
/* Clears the voice line moby's pending flag and its record of which lines have played. */
void vidcomic_narrator_reset_l34(struct Moby *moby) {
    struct VidcomicNarratorResetVars *pvars = moby->pvar;

    moby->update_dist = 0xFF;
    pvars->unk_60 = 0;
    pvars->unk_64 = 0;
    pvars->unk_68 = 0;
    pvars->unk_6C = 0;
    pvars->unk_70 = 0;
    pvars->unk_74 = 0;
    pvars->unk_78 = 0;
    pvars->unk_7C = 0;
    pvars->unk_80 = 0;
}
/* localdecomp:end func_L34_003BEFC0 */

/* localdecomp:start func_L34_003BEFF8 */
extern void stream_voice_play_preloaded(void);
extern StreamState sound_stream_state_003BEFF8;

/* Clears the pending flag once the voice stream is busy with a sound numbered 7000 or higher,
   and starts a preloaded voice line when one is waiting and ready. */
void vidcomic_narrator_track_stream_l34(struct Moby *moby) {
    Sub *pvars = moby->pvar;

    if (sound_stream_state_003BEFF8.channels[1].track >= 7000) {
        if (pvars->unk_80 != 0) {
            pvars->unk_80 = 0;
        }
    }
    if (sound_stream_state_003BEFF8.channels[1].state == 0 && sound_stream_state_003BEFF8.channels[2].state == 3 && sound_stream_state_003BEFF8.channels[2].track < 7000) {
        stream_voice_play_preloaded();
        pvars->unk_80 = 0;
    }
}
/* localdecomp:end func_L34_003BEFF8 */

/* localdecomp:start func_L34_003BF080 */
typedef struct {
    s32 lines[13];
    u8 pad34[0x40 - 0x34];
    s32 cuboid_index;
    s32 cuboid_index2;
    s32 cuboid_index3;
    s32 cuboid_index4;
    s32 cuboid_index5;
    s32 unk_54;
    s32 unk_58;
    s32 unk_5C;
    s32 unk_60;
    s32 unk_64;
    s32 unk_68;
    s32 unk_6C;
    s32 unk_70;
    s32 unk_74;
    s32 counter;
    s32 counter2;
    s32 line_pending;
} VidcomicNarratorVarsL34;


extern struct Hero hero;
extern u8 hero_position[];
extern u8 *vidcomic_moby_array_l34;
extern f32 vidcomic_narrator_low_health_fraction_l34;
extern s32 point_in_cuboid(void *, s32, s32);
extern void stream_voice_request(s32, s32);
extern s32 vidcomic_health_upgrade_count(void);

/*
 * Requests at most one voice line that is due, checking in order: entering various cuboids, a
 * watched moby reaching state 2, follow-ups to earlier lines, and a low value of the hero's word
 * (probably health). Each plays once.
 */
void vidcomic_narrator_pick_line_l34(struct Moby *moby) {
    VidcomicNarratorVarsL34 *pvars = moby->pvar;
    f32 fraction;

    if (pvars->unk_60 == 0 && pvars->cuboid_index5 != -1 && point_in_cuboid(hero_position, pvars->cuboid_index5, 0)) {
        pvars->unk_60 = 1;
        stream_voice_request((pvars->lines[0] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (((u8)hero.vidcomic_flags ^ 1) & 1) {
        hero.vidcomic_flags |= 1;
        stream_voice_request((pvars->lines[1] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->counter == 0 && pvars->unk_58 != -1 && vidcomic_moby_array_l34[(pvars->unk_58 << 8) + 0x20] == 2) {
        pvars->counter = 1;
        stream_voice_request((pvars->lines[2] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->counter == 1) {
        pvars->counter = 2;
        stream_voice_request((pvars->lines[3] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->counter == 2 && point_in_cuboid(hero_position, pvars->unk_5C, 0)) {
        pvars->counter++;
        stream_voice_request((pvars->lines[3] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->unk_64 == 0 && pvars->cuboid_index4 != -1 && point_in_cuboid(hero_position, pvars->cuboid_index4, 0)) {
        pvars->unk_64 = 1;
        stream_voice_request((pvars->lines[5] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->counter2 == 0 && pvars->cuboid_index3 != -1 && point_in_cuboid(hero_position, pvars->cuboid_index3, 0)) {
        pvars->counter2++;
        stream_voice_request((pvars->lines[6] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->counter2 == 1) {
        pvars->counter2 = 2;
        stream_voice_request((pvars->lines[7] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->counter2 == 2) {
        pvars->counter2 = 3;
        stream_voice_request((pvars->lines[8] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->unk_68 == 0 && pvars->cuboid_index != -1 && point_in_cuboid(hero_position, pvars->cuboid_index, 0)) {
        pvars->unk_68 = 1;
        stream_voice_request((pvars->lines[9] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->unk_6C == 0 && pvars->cuboid_index2 != -1 && point_in_cuboid(hero_position, pvars->cuboid_index2, 0)) {
        pvars->unk_6C = 1;
        stream_voice_request((pvars->lines[10] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    fraction = (f32)hero.health / ((f32)vidcomic_health_upgrade_count() * 20.0f + 100.0f);
    if (pvars->unk_70 == 0 && fraction < vidcomic_narrator_low_health_fraction_l34) {
        pvars->unk_70 = 1;
        stream_voice_request((pvars->lines[11] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
        return;
    }
    if (pvars->unk_74 == 0 && pvars->unk_54 != -1 && point_in_cuboid(hero_position, pvars->unk_54, 0)) {
        pvars->unk_74 = 1;
        stream_voice_request((pvars->lines[12] & 0x3FFF) + 2000, 0);
        pvars->line_pending = 1;
    }
}
/* localdecomp:end func_L34_003BF080 */
