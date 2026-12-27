#include "common.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L32_0034A198 */
extern f32 D_L32_001DD03C;
extern void vidcomic_trail_shot_clear_state(void *);
extern s32 vidcomic_trail_shot_step(void *);
extern void moby_set_state(void *, s32, s32);
extern void gui_set_screen_size_forward_l01(void *);
extern void draw_callback2_add(void *, void *);
extern void items_refill_ammo_callback(void);
extern s32 moby_state_entered(void *);
extern void explosion_l04_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void annihilator_v5_update(void *);
/* Update of a moving vidcomic moby: state 0 sets it up, state 1 moves it until it hits
   something, and state 2 fires an effect on entry and then runs `annihilator_v5_update`. */
void vidcomic_trail_shot_update(struct Moby *moby) {
    switch (moby->state) {
    case 0:
        vidcomic_trail_shot_clear_state(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (vidcomic_trail_shot_step(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
        gui_set_screen_size_forward_l01(moby);
        draw_callback2_add(items_refill_ammo_callback, moby);
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            explosion_l04_spawn(&moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 1, D_L32_001DD03C, 20.0f, 1, 1, 0, 0);
        }
        annihilator_v5_update(moby);
        break;
    }
}
/* localdecomp:end func_L32_0034A198 */
