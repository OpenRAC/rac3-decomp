#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_003B0780 */


extern u8 *D_L01_001E009C_3B1F50;
__asm__(".extern D_L01_001E009C_3B1F50, 4");
extern f32 screen_fade_level_us;
__asm__(".extern D_L01_001DF9D0, 16");
extern struct Hero hero_us;
/* Returns the address of the hero's data block. */
static __inline__ u8 *hero_base(void) {
    return ((u8 *)&hero_us);
}

extern void challenge_terminal_init(void *, void *);
extern void challenge_start(void *, void *);
extern void challenge_terminal_show_help_us(void *, void *);
extern s32 timer_tick_us(void *);
extern ChallengeTerminalInterface *class_vtable_get_kind0(s32, s32);
extern s32 mission_data_value_get(void);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(void *);
extern s32 hero_move_to_status(void);

/* Update of a challenge terminal: runs the confirmation, loading and fade states that lead into
   the challenge, using the class 0x19E1 interface, and drives the screen fade from a frame timer.
   */
void challenge_terminal_update_us(struct Moby *m) {
    ChallengeTerminalVars *p;
    ChallengeTerminalInterface *v;
    s32 id;
    struct Moby *ent;

    p = m->pvar;
    if (m->state == 0) {
        challenge_terminal_init(m, p);
    }
    switch (m->state) {
    case 1:
        m->mode_flags |= 2;
        break;
    case 2:
        if (p->unk_64 != 0) {
            if (timer_tick_us(&p->unk_64)) {
                screen_fade_level_us = 0.0f;
            } else {
                screen_fade_level_us = (f32)p->unk_64 / 20.0f * 1.1f;
            }
        }
        v = class_vtable_get_kind0(0x19E1, 0x6C);
        if (!v->unk_38()) {
            return;
        }
        if (!mission_data_value_get() && p->unk_3C != -1) {
            ent = D_L01_001E009C_3B1F50 + (p->unk_3C << 8);
            ent->update_dist = 0xFF;
            ent->mode_flags &= 0xFFFD;
            moby_set_triggered(ent, 1);
            moby_set_state(m, 4, -1);
            screen_fade_level_us = 2.0f;
            break;
        }
        id = -2;
        if (p->unk_30 != 0) {
            id = -3;
            if (p->unk_50 == 0) {
                id = p->scene_id;
            }
        }
        if (id == -3 || v->unk_30(id)) {
            challenge_start(m, p);
            return;
        }
        if (v->unk_3C(id)) {
            screen_fade_level_us = 2.0f;
            p->unk_64 = 0x14;
            moby_set_state(m, 3, -1);
            return;
        }
        challenge_start(m, p);
        return;
    case 3:
        if (p->unk_64 != 0) {
            if (timer_tick_us(&p->unk_64)) {
                screen_fade_level_us = 0.0f;
            } else {
                screen_fade_level_us = (f32)p->unk_64 / 20.0f * 1.1f;
            }
        }
        if (class_vtable_get_kind0(0x19E1, 0x6C)->unk_40()) {
            screen_fade_level_us = 2.0f;
            challenge_start(m, p);
            return;
        }
        break;
    case 4:
        if (game_mode_in_cutscene()) {
            return;
        }
        screen_fade_level_us = 2.0f;
        if (mission_data_value_get()) {
            id = -2;
            if (p->unk_30 != 0) {
                id = -3;
                if (p->unk_50 == 0) {
                    id = p->scene_id;
                }
            }
            v = class_vtable_get_kind0(0x19E1, 0x6C);
            if (!v->unk_30(id)) {
                if (v->unk_34()) {
                    p->unk_64 = 0x14;
                    moby_set_state(m, 2, -1);
                    return;
                }
            }
        }
        challenge_start(m, p);
        return;
    case 5:
        if (moby_state_entered(m)) {
            p->unk_64 = 0x14;
        }
        v = class_vtable_get_kind0(0x19E1, 0x6C);
        if (((struct Hero *)hero_base())->state != 0xB0 && v->unk_1C() && !hero_move_to_status()) {
            v->unk_2C(0, -100.0f);
        }
        if (timer_tick_us(&p->unk_64)) {
            screen_fade_level_us = 0.0f;
            if (*(s32 *)&((struct Hero *)hero_base())->state != 0xB0 && v->unk_1C()) {
                moby_set_state(m, 6, -1);
            } else {
                moby_set_state(m, 9, -1);
            }
            return;
        }
        screen_fade_level_us = (f32)p->unk_64 / 20.0f * 1.1f;
        break;
    case 6:
        if (moby_state_entered(m)) {
            p->unk_64 = 0x3C;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, -100.0f);
        }
        if (timer_tick_us(&p->unk_64)) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, p->unk_2C);
            moby_set_state(m, 9, -1);
            return;
        }
        break;
    case 7:
        if (moby_state_entered(m)) {
            p->unk_64 = 0x14;
        }
        if (p->unk_10 == -1) {
            v = class_vtable_get_kind0(0x19E1, 0x6C);
            if (v->unk_1C() && !hero_move_to_status()) {
                v->unk_2C(0, -100.0f);
            }
        }
        if (timer_tick_us(&p->unk_64)) {
            screen_fade_level_us = 0.0f;
            v = class_vtable_get_kind0(0x19E1, 0x6C);
            if (p->unk_10 == -1 && v->unk_1C()) {
                moby_set_state(m, 8, -1);
            } else {
                moby_set_state(m, 9, -1);
            }
            challenge_terminal_show_help_us(m, p);
            return;
        }
        screen_fade_level_us = (f32)p->unk_64 / 20.0f * 1.1f;
        break;
    case 8:
        if (moby_state_entered(m)) {
            p->unk_64 = 0x3C;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, -100.0f);
        }
        if (!timer_tick_us(&p->unk_64)) {
            return;
        }
        if (p->unk_30 == 0 || p->unk_2C != 0.0f) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, p->unk_2C);
        }
        moby_set_state(m, 9, -1);
        return;
    case 11:
        if (moby_state_entered(m)) {
            p->unk_64 = 0x14;
        }
        v = class_vtable_get_kind0(0x19E1, 0x6C);
        if (((struct Hero *)hero_base())->state != 0xB0 && v->unk_1C() && !hero_move_to_status()) {
            v->unk_2C(0, -100.0f);
        }
        if (timer_tick_us(&p->unk_64)) {
            screen_fade_level_us = 0.0f;
            if (*(s32 *)&((struct Hero *)hero_base())->state != 0xB0 && v->unk_1C()) {
                moby_set_state(m, 0xC, -1);
            } else {
                moby_set_state(m, 0xA, -1);
            }
            return;
        }
        screen_fade_level_us = (f32)p->unk_64 / 20.0f * 1.1f;
        break;
    case 12:
        if (moby_state_entered(m)) {
            p->unk_64 = 0x3C;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(0, -100.0f);
        }
        if (timer_tick_us(&p->unk_64)) {
            class_vtable_get_kind0(0x19E1, 0x6C)->unk_2C(&hero_us, p->unk_2C);
            moby_set_state(m, 0xA, -1);
            return;
        }
        break;
    }
}
/* localdecomp:end func_L01_003B0780 */
