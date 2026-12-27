#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `challenge_terminal_activate`. Constants changed from PAL to NTSC-U: 17 -> 20.
 */
extern u8 *moby_array_base_veldin_us;
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B0F58 */
extern f32 screen_fade_level_us;
extern s32 hero_health_us[];
extern s32 hero_max_health_us[];
extern void func_L01_003B15F8_003B0F58(void);
extern s32 mission_data_value_get(void);
extern void moby_set_triggered(void *, s32);
extern void challenge_start(void *, void *);

extern ChallengePromptInterface *class_vtable_get_kind0(s32, s32);


/* Activates a terminal: depending on the class 0x19E1 interface and the controller flag, goes to
   the prompt, loading or linked-moby states, or starts the challenge at once. */
void challenge_terminal_activate_us(struct Moby *moby) {
    struct Moby *a0 = moby;
    ChallengeActivateVars *v = a0->pvar;
    ChallengePromptInterface *t = class_vtable_get_kind0(0x19E1, 0x6C);
    s32 id;
    struct Moby *q;

    func_L01_003B15F8_003B0F58();
    if (v->unk_30 == 0) {
        hero_health_us[0] = hero_max_health_us[0];
    }
    a0->mode_flags &= ~2;
    id = v->unk_30 == 0 ? -2 : v->unk_50 != 0 ? -3 : v->unk_34;
    if (t->fn30(id) == 0 && mission_data_value_get() == 0 && t->fn34() != 0) {
        screen_fade_level_us = 2.0f;
        v->unk_64 = 0x14;
        moby_set_state((s32)a0, 2, -1);
        return;
    }
    if (v->moby_index != -1) {
        q = (struct Moby *)(moby_array_base_veldin_us + (v->moby_index << 8));
        q->update_dist = 0xFF;
        q->mode_flags &= ~2;
        moby_set_triggered(q, 1);
        moby_set_state((s32)a0, 4, -1);
        screen_fade_level_us = 2.0f;
        return;
    }
    if (id != -3 && t->fn30(id) == 0) {
        if (t->fn3C(id) != 0) {
            screen_fade_level_us = 2.0f;
            v->unk_64 = 0x14;
            moby_set_state((s32)a0, 3, -1);
            return;
        }
    }
    challenge_start(a0, v);
}
/* localdecomp:end func_L01_003B0F58 */
