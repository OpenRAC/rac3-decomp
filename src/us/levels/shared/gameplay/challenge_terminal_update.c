#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003B1F50 (src/levels/shared/L01_003B1F50.c) */
/* localdecomp:start func_L01_003B0780 */
typedef struct {
    u8 p0[0x1C];
    s32 (*f1C)(void);
    u8 p20[0xC];
    void (*f2C)(void *, f32);
    s32 (*f30)(s32);
    s32 (*f34)(void);
    s32 (*f38)(void);
    s32 (*f3C)(s32);
    s32 (*f40)(void);
} ChallengeTerminalInterface;

typedef struct {
    u8 p0[0x10];
    s32 w10;
    u8 p14[0x18];
    f32 f2C;
    s32 w30;
    s32 w34;
    u8 p38[4];
    s32 w3C;
    u8 p40[0x10];
    u8 b50;
    u8 p51[0x13];
    s32 w64;
} ChallengeTerminalVars;

typedef struct {
    u8 p0[0x20];
    u8 state;
    u8 p21[0x13];
    u16 h34;
    u8 p36[0x32];
    ChallengeTerminalVars *p68;
} ChallengeTerminalMoby;

extern u8 *D_L01_001E009C_3B1F50;
__asm__(".extern D_L01_001E009C_3B1F50, 4");
extern f32 screen_fade_level_us;
__asm__(".extern D_L01_001DF9D0, 16");
extern u8 hero_us[];
static __inline__ u8 *hero_base(void) {
    return hero_us;
}

extern void challenge_terminal_init(void *, void *);
extern void challenge_start(void *, void *);
extern void challenge_terminal_show_help_us(void *, void *);
extern s32 func_00388398(void *);
extern ChallengeTerminalInterface *class_vtable_get_kind0(s32, s32);
extern s32 func_L01_00326F08(void);
extern void moby_set_triggered(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 game_mode_in_cutscene(void);
extern s32 moby_state_entered(void *);
extern s32 hero_move_to_status(void);

void challenge_terminal_update(ChallengeTerminalMoby *m) {
    ChallengeTerminalVars *p;
    ChallengeTerminalInterface *v;
    s32 id;
    u8 *ent;

    p = m->p68;
    if (m->state == 0) {
        challenge_terminal_init(m, p);
    }
    switch (m->state) {
    case 1:
        m->h34 |= 2;
        break;
    case 2:
        if (p->w64 != 0) {
            if (func_00388398(&p->w64)) {
                screen_fade_level_us = 0.0f;
            } else {
                screen_fade_level_us = (f32)p->w64 / 20.0f * 1.1f;
            }
        }
        v = class_vtable_get_kind0(0x19E1, 0x6C);
        if (!v->f38()) {
            return;
        }
        if (!func_L01_00326F08() && p->w3C != -1) {
            ent = D_L01_001E009C_3B1F50 + (p->w3C << 8);
            ent[0x30] = 0xFF;
            *(u16 *)(ent + 0x34) &= 0xFFFD;
            moby_set_triggered(ent, 1);
            moby_set_state(m, 4, -1);
            screen_fade_level_us = 2.0f;
            break;
        }
        id = -2;
        if (p->w30 != 0) {
            id = -3;
            if (p->b50 == 0) {
                id = p->w34;
            }
        }
        if (id == -3 || v->f30(id)) {
            challenge_start(m, p);
            return;
        }
        if (v->f3C(id)) {
            screen_fade_level_us = 2.0f;
            p->w64 = 0x14;
            moby_set_state(m, 3, -1);
            return;
        }
        challenge_start(m, p);
        return;
    case 3:
        if (p->w64 != 0) {
            if (func_00388398(&p->w64)) {
                screen_fade_level_us = 0.0f;
            } else {
                screen_fade_level_us = (f32)p->w64 / 20.0f * 1.1f;
            }
        }
        if (class_vtable_get_kind0(0x19E1, 0x6C)->f40()) {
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
        if (func_L01_00326F08()) {
            id = -2;
            if (p->w30 != 0) {
                id = -3;
                if (p->b50 == 0) {
                    id = p->w34;
                }
            }
            v = class_vtable_get_kind0(0x19E1, 0x6C);
            if (!v->f30(id)) {
                if (v->f34()) {
                    p->w64 = 0x14;
                    moby_set_state(m, 2, -1);
                    return;
                }
            }
        }
        challenge_start(m, p);
        return;
    case 5:
        if (moby_state_entered(m)) {
            p->w64 = 0x14;
        }
        v = class_vtable_get_kind0(0x19E1, 0x6C);
        if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && v->f1C() && !hero_move_to_status()) {
            v->f2C(0, -100.0f);
        }
        if (func_00388398(&p->w64)) {
            screen_fade_level_us = 0.0f;
            if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && v->f1C()) {
                moby_set_state(m, 6, -1);
            } else {
                moby_set_state(m, 9, -1);
            }
            return;
        }
        screen_fade_level_us = (f32)p->w64 / 20.0f * 1.1f;
        break;
    case 6:
        if (moby_state_entered(m)) {
            p->w64 = 0x3C;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (func_00388398(&p->w64)) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, p->f2C);
            moby_set_state(m, 9, -1);
            return;
        }
        break;
    case 7:
        if (moby_state_entered(m)) {
            p->w64 = 0x14;
        }
        if (p->w10 == -1) {
            v = class_vtable_get_kind0(0x19E1, 0x6C);
            if (v->f1C() && !hero_move_to_status()) {
                v->f2C(0, -100.0f);
            }
        }
        if (func_00388398(&p->w64)) {
            screen_fade_level_us = 0.0f;
            v = class_vtable_get_kind0(0x19E1, 0x6C);
            if (p->w10 == -1 && v->f1C()) {
                moby_set_state(m, 8, -1);
            } else {
                moby_set_state(m, 9, -1);
            }
            challenge_terminal_show_help_us(m, p);
            return;
        }
        screen_fade_level_us = (f32)p->w64 / 20.0f * 1.1f;
        break;
    case 8:
        if (moby_state_entered(m)) {
            p->w64 = 0x3C;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (!func_00388398(&p->w64)) {
            return;
        }
        if (p->w30 == 0 || p->f2C != 0.0f) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, p->f2C);
        }
        moby_set_state(m, 9, -1);
        return;
    case 11:
        if (moby_state_entered(m)) {
            p->w64 = 0x14;
        }
        v = class_vtable_get_kind0(0x19E1, 0x6C);
        if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && v->f1C() && !hero_move_to_status()) {
            v->f2C(0, -100.0f);
        }
        if (func_00388398(&p->w64)) {
            screen_fade_level_us = 0.0f;
            if (*(s32 *)(hero_base() + 0x25C4) != 0xB0 && v->f1C()) {
                moby_set_state(m, 0xC, -1);
            } else {
                moby_set_state(m, 0xA, -1);
            }
            return;
        }
        screen_fade_level_us = (f32)p->w64 / 20.0f * 1.1f;
        break;
    case 12:
        if (moby_state_entered(m)) {
            p->w64 = 0x3C;
        }
        if (!hero_move_to_status()) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(0, -100.0f);
        }
        if (func_00388398(&p->w64)) {
            class_vtable_get_kind0(0x19E1, 0x6C)->f2C(hero_us, p->f2C);
            moby_set_state(m, 0xA, -1);
            return;
        }
        break;
    }
}
/* localdecomp:end func_L01_003B0780 */
