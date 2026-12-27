#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"
#include "pvars/final_boss.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

/* localdecomp:start func_L20_003D6BF8 */
extern void moby_remove(void *);
extern void camera_volume_remove(s32, s32);
extern s32 autosave_request(s32, s32);
extern void music_request_track(s32, s32);
extern void moby_killed(void *, s32, s32);
extern u8 final_boss_killed_saved_flag __attribute__((section(".data")));
extern s32 level_current;
extern s32 final_boss_defeated;
__asm__(".extern D_L20_001DEBF0, 4");
extern s32 frame_counter;
/* Ends the boss fight: removes the two attachments, frees its camera volume, sets the fight-over
   flags, restores music and, depending on a timer and the moby's data, records the boss as
   killed. */
void final_boss_finish(struct Moby *moby)
{
    struct FinalBossFinishVars *pvars = moby->pvar;

    if (pvars->moby != 0) {
        moby_remove((void *)pvars->moby);
        pvars->moby = 0;
    }
    if (pvars->moby2 != 0) {
        moby_remove((void *)pvars->moby2);
        pvars->moby2 = 0;
    }
    if (&pvars->unk_618->bsphere != 0)
        pvars->unk_618->collision = 0;
    if (&pvars->unk_67C->bsphere != 0)
        pvars->unk_67C->collision = 0;
    if (pvars->unk_648 != 0) {
        camera_volume_remove(0, pvars->volume);
        pvars->unk_648 = 0;
    }
    final_boss_killed_saved_flag = 1;
    final_boss_defeated = 1;
    autosave_request(0, level_current);
    if (frame_counter > 100)
        music_request_track(pvars->track, pvars->argument);
    else
        music_request_track(pvars->track, -1);
    if (frame_counter >= 6 || (*(unsigned long *)&moby->mission & 0xFFFFFFFF00000000UL) == 0)
        moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L20_003D6BF8 */

/* localdecomp:start func_L20_003D6D18 */
extern s32 timer_tick(void *);
extern s32 timer_tick_short(void *);
extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern u8 final_boss_game_camera[];

/* Per-frame housekeeping for the boss: ticks its timers and age counter, drives its joint
   layers, and probes the ground under it while it is drawn and within 90 units of the camera. */
void final_boss_tick_common(struct Moby *moby) {
    struct VarsRecord *pvars = moby->pvar;

    timer_tick(pvars->unk_2D0);
    timer_tick_short(pvars->unk_2D4);
    timer_tick(pvars->unk_664);
    if (moby->state_time < 0xFFFF) {
        moby->state_time += 1;
    }
    joint_layer_target_scale_by_flag(moby, &pvars->layer, 10, 1, 2.5f);
    if (moby->in_view != 0) {
        if (vec_distance_squared(final_boss_game_camera, &moby->position) < 8100.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0x54;
        }
    }
    joint_layer_drive(moby, pvars->unk_330, 4, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars->unk_3B0, 5, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars->unk_430, 6, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars->unk_4B0, 7, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars->unk_530, 8, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L20_003D6D18 */
