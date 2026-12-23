#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_33.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L33_00350378 */
extern s32 moby_state_entered(u8 *);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern s32 moby_play_sound(s32, s32, void *);
extern void particle_emitter_update(void *, void *);
extern s32 timer_tick(void *);
extern void moby_remove(void *);
extern s32 vidcomic_glob_burst_frames;
__asm__(".extern D_L33_001DD7C8, 4");
extern f32 vidcomic_glob_burst_damage_radius_scale;
__asm__(".extern D_L33_001DD7CC, 4");
extern u8 vidcomic_glob_burst_emitter[] __attribute__((section(".sdata")));

/* State 0 of a glob, the burst: on entry deals area damage (only if it can split) and plays a
   sound, then keeps emitting particles and fades out until its timer ends and it is removed. */
void vidcomic_glob_burst_update(void *arg) {
    u8 *moby = arg;
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 alpha;
    u8 current;

    if (moby_state_entered(moby)) {
        if (*(s32 *)(pvars + 0x3C) > 0) {
            ball_damage_pushed(moby, moby + 0x10, 0x30001, 0, 1, 0, vidcomic_glob_burst_damage_radius_scale * *(f32 *)(pvars + 0x20), 20.0f, 1.0f);
        }
        moby_play_sound(2, 0, moby);
        *(s32 *)(pvars + 0x10) = vidcomic_glob_burst_frames;
    }
    particle_emitter_update(vidcomic_glob_burst_emitter, moby);
    alpha = (s32)((f32)*(s32 *)(pvars + 0x10) * 128.0f / (f32)vidcomic_glob_burst_frames);
    current = moby[0x23];
    if (current < alpha) {
        alpha = current;
    }
    moby[0x23] = alpha;
    if (timer_tick(pvars + 0x10)) {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L33_00350378 */
