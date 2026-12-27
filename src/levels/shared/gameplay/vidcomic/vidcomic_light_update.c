#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_gameplay_records.h"
#include "vu0.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L30_0034CF28 */


extern s32 frame_counter;
extern u8 point_lights[];

extern int vidcomic_point_in_view(void *, float);
extern s32 light_add(void *, f32, s32, f32);
extern void light_release(void *);

/* Keeps a dynamic light on an object: in view it allocates the light if needed and updates its
   position, size and color; out of view it frees it. Does nothing but clear the handle in the
   first 5 frames. */
void vidcomic_light_update(void *position, s32 *light_handle, s32 color, f32 size, f32 extra) {
    s32 old_handle;
    struct VidcomicLightRecord *light;

    if (frame_counter < 5) {
        *light_handle = -1;
        return;
    }
    if (vidcomic_point_in_view(position, 1.05f) != 0) {
        old_handle = *light_handle;
        if (old_handle == -1) {
            *light_handle = light_add(position, size, color, extra);
            if (*light_handle == old_handle) {
                return;
            }
        }
        light = point_lights + *light_handle * 32;
        *(vu0_q *)&light->unk_10 = *(vu0_q *)position;
        light->unk_10.w = size;
        light->unk_00 = (color & 0xFF) * 0.0078125f;
        light->unk_04 = ((color >> 8) & 0xFF) * 0.0078125f;
        light->unk_08 = ((color >> 16) & 0xFF) * 0.0078125f;
    } else {
        light_release(light_handle);
    }
}
/* localdecomp:end func_L30_0034CF28 */

LINKER_REMNANT("asm/levels", func_L30_0034D068);

/* localdecomp:start func_L30_0034D088 */


extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 story_flags[];
extern u8 vidcomic_token_totals[] __attribute__((section(".sdata")));
extern u16 vidcomic_best_times[] __attribute__((section(".sdata")));
extern struct Hero hero;
extern VidcomicFinishProgress player_bolts;
extern void request_level_change(s32, s32);
extern void fade_to_black(s32);

/* Finishes a vid-comic level: keeps the best amount for the level, and when record is set adds
   it to a capped running total and keeps the lowest time; then clears the run's counters and
   goes to the next level, or fades out when none is queued. */
void vidcomic_level_finish(s32 record, s32 amount, s32 time) {
    s32 level_slot = level_current + 0x2C;
    s32 comic_index = level_current - 0x1E;
    u8 *best;
    u8 *total;
    u16 *best_time;
    s32 i;
    if ((u32)comic_index < 6) {
        best = &story_flags[level_slot];
        if (*best < amount) {
            *best = amount;
        }
    }
    if (record != 0) {
        total = &vidcomic_token_totals[comic_index];
        amount += *total;
        if (amount >= 0xFF) {
            *total = 0xFF;
        } else {
            *total = amount;
        }
        best_time = &vidcomic_best_times[comic_index];
        if (*best_time < 10) {
            *best_time = 35999;
        }
        if (time < *best_time) {
            *best_time = time;
        }
    }
    story_flags[0x52] = 0;
    player_bolts.unk_72 = 0;
    player_bolts.unk_70 = 0;
    player_bolts.unk_74 = 0;
    player_bolts.unk_76 = 0;
    player_bolts.unk_75 = 0;
    player_bolts.unk_77 = 0;
    (*(struct Hero *)&(*(struct Hero *)&hero)).vidcomic_flags = 0;
    (*(struct Hero *)&(*(struct Hero *)&hero)).look_lockout = 0;
    for (i = 3; i >= 0; i--) {
        player_bolts.unk_60[i] = 0;
    }
    if (story_flags[0x50] != 0) {
        if (story_flags[0x50] != 0xFF) {
            request_level_change(story_flags[0x50], 1);
        } else {
            request_level_change(-1, 1);
        }
    } else {
        fade_to_black(0xD);
        (*(struct Hero *)&(*(struct Hero *)&hero)).fall_fade_pending = 1;
    }
}
/* localdecomp:end func_L30_0034D088 */
