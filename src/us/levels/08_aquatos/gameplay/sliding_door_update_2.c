#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"
#include "pvars/aquatos.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `aquatos_help_terminal_update` in
 * src/levels/08_aquatos/gameplay/sliding_door_update.c: the timer is 30 frames, not 25.
 */
/* localdecomp:start func_L08_003C5510 */
#include "vu0.h"
#include "structs/hero.h"


extern struct Hero hero_us;
extern SlidingDoorUpdateView D_L08_00242140;
extern HelpSlotShownCounts help_slots_us;
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern f32 sliding_door_hero_facing_dot;
extern f32 sliding_door_hero_direction_dot;
__asm__(".extern D_L08_001E1748, 4");
__asm__(".extern D_L08_001E174C, 4");

extern void mat3_from_euler_vu0_us(void *, void *);
extern s32 timer_tick_us(void *);
extern s32 points_within_radius(f32, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 game_mode_push_us(s32, s32, s32, s32, u8 *);
extern void moby_set_state(void *, s32, s32);
extern s32 help_show(s32, s32);

/* Updates a terminal the hero can use from one side: it shows a prompt, opens a screen on the
   button press and then, while waiting, shows the first help message not yet seen. */
void aquatos_help_terminal_update_us(struct Moby *a0) {
    struct AquatosHelpTerminalVars *p = a0->pvar;
    f32 f;
    vu0_v4 d;

    switch (a0->state) {
    case 0:
        *(s32 *)&a0->rotation.z = 0;
        mat3_from_euler_vu0_us(a0->matrix, &a0->rotation);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (timer_tick_us(p) == 0)
            break;
        if (points_within_radius(4.0f, &hero_us.pos, &a0->position) == 0)
            break;
        sliding_door_hero_facing_dot = vec3_dot_us(&a0->matrix[1], hero_us.body_moby->matrix);
        vec_sub_ab(&d, &hero_us.pos, &a0->position);
        vec_set_length_us(&d, &d, 1.0f);
        f = vec3_dot_us(&a0->matrix[1], &d);
        sliding_door_hero_direction_dot = f;
        if (hero_us.body_kind != 0)
            break;
        if (hero_us.guise_timer != 0)
            break;
        if (sliding_door_hero_facing_dot > 0.25f && f < -0.25f) {
            if (hero_us.ground_frames != 0) {
                message_slot_show(0, 1, 0x856, 1, 0, 0, 0);
                if (hero_pad_us->pressed & 0x10) {
                    game_mode_push_us(5, 1, 6, 0, 0);
                    p->timer = 0x1E;
                    moby_set_state(a0, 2, -1);
                }
            }
        }
        break;
    case 2:
        if (D_L08_00242140.unk_68 >= 0 && D_L08_00242140.unk_774 != 0) {
            if (help_slots_us.unk_BF4 == 0) {
                if (help_show(0x13CB, 0xFF) != 0)
                    p->unk_04 = 1;
            } else if (help_slots_us.unk_D20 == 0) {
                if (help_show(0x149F, 0x118) != 0)
                    p->unk_04 = 1;
            } else if (help_slots_us.unk_C0C == 0) {
                if (help_show(0x13CD, 0x101) != 0)
                    p->unk_04 = 1;
            } else if (help_slots_us.unk_C18 == 0) {
                if (help_show(0x13CE, 0x102) != 0)
                    p->unk_04 = 1;
            } else if (help_slots_us.unk_C24 == 0) {
                if (help_show(0x13CF, 0x103) != 0)
                    p->unk_04 = 1;
            }
        }
        if (timer_tick_us(p) != 0 || p->unk_04 != 0)
            moby_set_state(a0, 1, -1);
        break;
    }
}
/* localdecomp:end func_L08_003C5510 */
