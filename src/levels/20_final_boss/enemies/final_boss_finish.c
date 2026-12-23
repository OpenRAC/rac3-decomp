#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_20.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_20.h"
#include "names/levels/shared.h"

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
void final_boss_finish(u8 *moby)
{
    u8 *pvars = *(u8 **)(moby + 0x68);

    if (*(s32 *)(pvars + 0x2F8) != 0) {
        moby_remove(*(void **)(pvars + 0x2F8));
        *(s32 *)(pvars + 0x2F8) = 0;
    }
    if (*(s32 *)(pvars + 0x2FC) != 0) {
        moby_remove(*(void **)(pvars + 0x2FC));
        *(s32 *)(pvars + 0x2FC) = 0;
    }
    if (*(u8 **)(pvars + 0x618) != 0)
        *(s32 *)(*(u8 **)(pvars + 0x618) + 0x98) = 0;
    if (*(u8 **)(pvars + 0x67C) != 0)
        *(s32 *)(*(u8 **)(pvars + 0x67C) + 0x98) = 0;
    if (*(s32 *)(pvars + 0x648) != 0) {
        camera_volume_remove(0, *(s32 *)(pvars + 0x644));
        *(s32 *)(pvars + 0x648) = 0;
    }
    final_boss_killed_saved_flag = 1;
    final_boss_defeated = 1;
    autosave_request(0, level_current);
    if (frame_counter > 100)
        music_request_track(*(s32 *)(pvars + 0x668), *(s32 *)(pvars + 0x66C));
    else
        music_request_track(*(s32 *)(pvars + 0x668), -1);
    if (frame_counter >= 6 || (*(unsigned long *)(moby + 0xB0) & 0xFFFFFFFF00000000UL) == 0)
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
void final_boss_tick_common(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);

    timer_tick(pvars + 0x2D0);
    timer_tick_short(pvars + 0x2D4);
    timer_tick(pvars + 0x664);
    if (*(u16 *)(moby + 0x96) < 0xFFFF) {
        *(u16 *)(moby + 0x96) += 1;
    }
    joint_layer_target_scale_by_flag(moby, pvars + 0x240, 10, 1, 2.5f);
    if (moby[0x31] != 0) {
        if (vec_distance_squared(final_boss_game_camera, moby + 0x10) < 8100.0f) {
            moby_ground_probe(moby);
            moby[0x6F] = 0x54;
        }
    }
    joint_layer_drive(moby, pvars + 0x330, 4, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars + 0x3B0, 5, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars + 0x430, 6, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars + 0x4B0, 7, 0.0432f, 0.43200004f);
    joint_layer_drive(moby, pvars + 0x530, 8, 0.0432f, 0.43200004f);
}
/* localdecomp:end func_L20_003D6D18 */
