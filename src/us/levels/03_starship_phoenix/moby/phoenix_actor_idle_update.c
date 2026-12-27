#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "pvars/starship_phoenix.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003B0DC8 */

extern u8 item_owned_1e_us[];
__asm__(".extern D_00142CBE, 16");
extern s32 D_L03_001D6694_003B0DC8;
extern s32 moby_state_entered(void *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove_us(void *);
extern s32 rand_int_us(s32, s32);
extern s32 timer_tick_us(void *);
extern s32 game_mode_in_cutscene(void);
extern void crew_member5_attach(void *);

/* Steps a moby's state machine, choosing idle and other animations (moby_anim_blend) with a random
 * timer, and hides or shows the moby by a global flag and `game_mode_in_cutscene`. */
void phoenix_actor_idle_update_us(struct Moby *a) {
    struct ClassL03_003b0dc8Vars *s = a->pvar;
    switch (a->state) {
    case 0:
        if (s->unk_12C != 0 || item_owned_1e_us[0] == 0) {
            if (a->cur_seq != 1) moby_anim_blend_us(a, 1, 0, 10);
            moby_set_state(a, 2, -1);
        } else {
            moby_remove_us(a);
            return;
        }
    case 2:
        if (moby_state_entered(a) != 0) {
            if (a->cur_seq != 1) moby_anim_blend_us(a, 1, 0, 10);
            s->unk_128 = rand_int_us(0x226, 0x352);
        }
        if (timer_tick_us(&s->unk_128) != 0) {
            s->unk_128 = rand_int_us(0x226, 0x352);
            if (a->cur_seq != 2) moby_anim_blend_us(a, 2, 0, 20);
        } else if ((a->anim_flags & 2) != 0) {
            if (a->cur_seq != 1) moby_anim_blend_us(a, 1, 0, 20);
        }
        break;
    case 4:
        if (moby_state_entered(a) != 0 && a->cur_seq != 3) moby_anim_blend_us(a, 3, 0, 10);
        break;
    case 3:
        if (moby_state_entered(a) != 0 && a->cur_seq != 4) moby_anim_blend_us(a, 4, 0, 10);
        break;
    case 5:
        if (moby_state_entered(a) != 0 && a->cur_seq != 5) moby_anim_blend_us(a, 5, 0, 10);
        break;
    }
    if (D_L03_001D6694_003B0DC8 == 2) {
        a->in_view = 0;
        a->mode_flags |= 1;
    } else {
        if (game_mode_in_cutscene() == 0) {
            a->in_view = 1;
            a->mode_flags &= 0xFFFE;
        }
        crew_member5_attach(a);
    }
}
/* localdecomp:end func_L03_003B0DC8 */
