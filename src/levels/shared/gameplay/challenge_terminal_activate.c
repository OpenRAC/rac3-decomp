#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/variants/levels/shared/gameplay/challenge_terminal_activate.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef void (*Fn_003B52B0)(u8 *, s32);

/* declared by functions of L01_003B2688.c, which this file was cut from */
extern u8 *moby_array;
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B2728 */
extern f32 screen_fade_level;
extern s32 hero_health[];
extern s32 hero_max_health[];
extern void items_refill_ammo_callback(void);
extern s32 mission_data_value_get(void);
extern void moby_set_triggered(void *, s32);
extern void challenge_start(void *, void *);

extern ChallengePromptInterface *class_vtable_get_kind0(s32, s32);


/* Activates a terminal: depending on the class 0x19E1 interface and the controller flag, goes to
   the prompt, loading or linked-moby states, or starts the challenge at once. */
void challenge_terminal_activate(struct Moby *moby) {
    struct Moby *terminal = moby;
    ChallengeActivateVars *vars = terminal->pvar;
    ChallengePromptInterface *iface = class_vtable_get_kind0(0x19E1, 0x6C);
    s32 scene_id;
    struct Moby *linked_moby;

    items_refill_ammo_callback();
    if (vars->unk_30 == 0) {
        hero_health[0] = hero_max_health[0];
    }
    terminal->mode_flags &= ~2;
    scene_id = vars->unk_30 == 0 ? -2 : vars->unk_50 != 0 ? -3 : vars->unk_34;
    if (iface->fn30(scene_id) == 0 && mission_data_value_get() == 0 && iface->fn34() != 0) {
        screen_fade_level = 2.0f;
        vars->unk_64 = 0x11;
        moby_set_state((s32)terminal, 2, -1);
        return;
    }
    if (vars->moby_index != -1) {
        linked_moby = (struct Moby *)(moby_array + (vars->moby_index << 8));
        linked_moby->update_dist = 0xFF;
        linked_moby->mode_flags &= ~2;
        moby_set_triggered(linked_moby, 1);
        moby_set_state((s32)terminal, 4, -1);
        screen_fade_level = 2.0f;
        return;
    }
    if (scene_id != -3 && iface->fn30(scene_id) == 0) {
        if (iface->fn3C(scene_id) != 0) {
            screen_fade_level = 2.0f;
            vars->unk_64 = 0x11;
            moby_set_state((s32)terminal, 3, -1);
            return;
        }
    }
    challenge_start(terminal, vars);
}
/* localdecomp:end func_L01_003B2728 */
