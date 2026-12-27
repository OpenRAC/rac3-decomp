#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `vidcomic_level_finish` in
 * src/levels/shared/gameplay/vidcomic/vidcomic_light_update.c: the call takes 16 (60 Hz frames)
 * against 13.
 */
/* localdecomp:start func_L30_0034C1A8 */


extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern u8 story_flags_us[];
extern u8 vidcomic_token_totals_us[] __attribute__((section(".sdata")));
extern u16 vidcomic_best_times[] __attribute__((section(".sdata")));
extern struct Hero hero_us;
extern VidcomicFinishProgress player_bolts_us;
extern void request_level_change_us(s32, s32);
extern void fade_to_black_us(s32);

/* Finishes a vid-comic level: keeps the best amount for the level, and when record is set adds it
   to a capped running total and keeps the lowest time; then clears the run's counters and goes to
   the next level, or fades out when none is queued. */
void vidcomic_level_finish_us(s32 flag, s32 amount, s32 time) {
    s32 slot = level_current_us + 0x2C;
    s32 idx = level_current_us - 0x1E;
    u8 *p;
    u8 *q;
    u16 *t;
    s32 i;
    if ((u32)idx < 6) {
        p = &story_flags_us[slot];
        if (*p < amount) {
            *p = amount;
        }
    }
    if (flag != 0) {
        q = &vidcomic_token_totals_us[idx];
        amount += *q;
        if (amount >= 0xFF) {
            *q = 0xFF;
        } else {
            *q = amount;
        }
        t = &vidcomic_best_times[idx];
        if (*t < 10) {
            *t = 35999;
        }
        if (time < *t) {
            *t = time;
        }
    }
    story_flags_us[0x52] = 0;
    player_bolts_us.unk_72 = 0;
    player_bolts_us.unk_70 = 0;
    player_bolts_us.unk_74 = 0;
    player_bolts_us.unk_76 = 0;
    player_bolts_us.unk_75 = 0;
    player_bolts_us.unk_77 = 0;
    (*(struct Hero *)&(*(struct Hero *)&hero_us)).vidcomic_flags = 0;
    (*(struct Hero *)&(*(struct Hero *)&hero_us)).look_lockout = 0;
    for (i = 3; i >= 0; i--) {
        player_bolts_us.unk_60[i] = 0;
    }
    if (story_flags_us[0x50] != 0) {
        if (story_flags_us[0x50] != 0xFF) {
            request_level_change_us(story_flags_us[0x50], 1);
        } else {
            request_level_change_us(-1, 1);
        }
    } else {
        fade_to_black_us(0x10);
        (*(struct Hero *)&(*(struct Hero *)&hero_us)).fall_fade_pending = 1;
    }
}
/* localdecomp:end func_L30_0034C1A8 */
