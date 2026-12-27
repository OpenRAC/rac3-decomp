#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L31_003A5CB0 */
extern s32 vidcomic_spawner_frame_counter;
__asm__(".extern D_L31_001DF340, 16");
extern s32 bobbing_sparkle_bob_period;
extern f32 bobbing_sparkle_bob_height;
extern f32 bobbing_sparkle_scale_factor;
__asm__(".extern D_L31_001DEA20, 4");
__asm__(".extern D_L31_001DEA18, 4");
__asm__(".extern D_L31_001DEA1C, 4");
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern s32 moby_is_triggered(void *);
extern f32 progress_ease_in(s32, s32, f32);
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern void moby_set_colour(void *, s32, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void sparkle_burst_to_camera(void *, s32);
extern void moby_sounds_stop(void *, s32);


typedef struct {
    char pad0[0x10];
    u32 collision;
    char pad14[0x30];
    u16 unk_44;
} H_003A5CB0;


/* Update of a bobbing object that waits to be triggered: it floats around its start point and,
   once triggered, plays a sound, bursts into sparkles and hides. */
void bobbing_sparkle_object_update(struct Moby *moby) {
    vu0_v4 *home = moby->pvar;
    H_003A5CB0 *moby_class;
    f32 wave;
    s32 period;

    switch (moby->state) {
    case 0:
        *(vu0_q *)home = *(vu0_q *)&moby->position;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            moby->mode_flags &= ~0x41;
            moby_class = moby->pclass;
            moby->mode_flags |= moby_class->unk_44 & 0x1000;
            moby->collision = moby_class->collision;
        }
        *(vu0_q *)&moby->position = *(vu0_q *)home;
        period = bobbing_sparkle_bob_period;
        wave = fast_sin(angle_wrap_front(progress_ease_in(vidcomic_spawner_frame_counter % period, period, 0.0f) * 6.2831855f));
        moby->position.z += bobbing_sparkle_bob_height * wave;
        moby->scale = bobbing_sparkle_scale_factor * moby->pclass->scale;
        moby_set_colour(moby, 0, 0xFF, 0);
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            moby_play_sound(0, 0, moby);
            sparkle_burst_to_camera(&moby->position, 0x1E);
            moby->collision = 0;
            moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        break;
    }
}
/* localdecomp:end func_L31_003A5CB0 */
