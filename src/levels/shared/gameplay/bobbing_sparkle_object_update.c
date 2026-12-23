#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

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

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_003A5CB0;
typedef int Q_003A5CB0 __attribute__((mode(TI)));

typedef struct {
    char pad0[0x10];
    u32 f10;
    char pad14[0x30];
    u16 f44;
} H_003A5CB0;

typedef struct {
    char pad0[0x10];
    V_003A5CB0 pos;
    u8 state;
    char pad21[3];
    H_003A5CB0 *h;
    char pad28[4];
    f32 f2C;
    char pad30[4];
    u16 f34;
    char pad36[0x32];
    V_003A5CB0 *p;
    char pad6C[0x2C];
    s32 f98;
} BobbingSparkleMoby;

/* Update of a bobbing object that waits to be triggered: it floats around its start point and,
   once triggered, plays a sound, bursts into sparkles and hides. */
void bobbing_sparkle_object_update(BobbingSparkleMoby *moby) {
    V_003A5CB0 *home = moby->p;
    H_003A5CB0 *moby_class;
    f32 wave;
    s32 period;

    switch (moby->state) {
    case 0:
        *(Q_003A5CB0 *)home = *(Q_003A5CB0 *)&moby->pos;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (moby_state_entered(moby)) {
            moby->f34 &= ~0x41;
            moby_class = moby->h;
            moby->f34 |= moby_class->f44 & 0x1000;
            moby->f98 = moby_class->f10;
        }
        *(Q_003A5CB0 *)&moby->pos = *(Q_003A5CB0 *)home;
        period = bobbing_sparkle_bob_period;
        wave = fast_sin(angle_wrap_front(progress_ease_in(vidcomic_spawner_frame_counter % period, period, 0.0f) * 6.2831855f));
        moby->pos.z += bobbing_sparkle_bob_height * wave;
        moby->f2C = bobbing_sparkle_scale_factor * *(f32 *)((u8 *)moby->h + 0x24);
        moby_set_colour(moby, 0, 0xFF, 0);
        if (moby_is_triggered(moby)) {
            moby_set_state(moby, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(moby)) {
            moby_play_sound(0, 0, moby);
            sparkle_burst_to_camera(&moby->pos, 0x1E);
            moby->f98 = 0;
            moby->f34 = (moby->f34 | 0x41) & ~0x1000;
            moby_sounds_stop(moby, 1);
        }
        break;
    }
}
/* localdecomp:end func_L31_003A5CB0 */
