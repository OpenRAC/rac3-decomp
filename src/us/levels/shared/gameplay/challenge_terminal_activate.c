#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L01_003B2728 (src/levels/shared/L01_003B2728.c): 17 -> 20 */
extern u8 *moby_array_base_veldin_us;
extern void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L01_003B0F58 */
extern u8 *moby_array_base_veldin_us;
extern f32 screen_fade_level_us;
extern s32 hero_health_us[];
extern s32 hero_max_health_us[];
extern void moby_set_state(s32, s32, s32);
extern void func_L01_003B15F8_003B0F58(void);
extern s32 func_L01_00326F08(void);
extern void moby_set_triggered(void *, s32);
extern void challenge_start(void *, void *);

typedef struct {
    u8 pad0[0x30];
    s32 (*fn30)(s32);
    s32 (*fn34)(void);
    u8 pad38[4];
    s32 (*fn3C)(s32);
} ChallengePromptInterface;
extern ChallengePromptInterface *class_vtable_get_kind0(s32, s32);

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    s32 w34;
    u8 pad38[4];
    s32 w3C;
    u8 pad40[0x50 - 0x40];
    u8 b50;
    u8 pad51[0x64 - 0x51];
    s32 w64;
} ChallengeActivateVars;
typedef struct {
    u8 pad0[0x30];
    u8 b30;
    u8 pad31[3];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    ChallengeActivateVars *w68;
} ChallengeActivateMoby;

void challenge_terminal_activate(u8 *moby) {
    ChallengeActivateMoby *a0 = (ChallengeActivateMoby *)moby;
    ChallengeActivateVars *v = a0->w68;
    ChallengePromptInterface *t = class_vtable_get_kind0(0x19E1, 0x6C);
    s32 id;
    ChallengeActivateMoby *q;

    func_L01_003B15F8_003B0F58();
    if (v->w30 == 0) {
        hero_health_us[0] = hero_max_health_us[0];
    }
    a0->h34 &= ~2;
    id = v->w30 == 0 ? -2 : v->b50 != 0 ? -3 : v->w34;
    if (t->fn30(id) == 0 && func_L01_00326F08() == 0 && t->fn34() != 0) {
        screen_fade_level_us = 2.0f;
        v->w64 = 0x14;
        moby_set_state((s32)a0, 2, -1);
        return;
    }
    if (v->w3C != -1) {
        q = (ChallengeActivateMoby *)(moby_array_base_veldin_us + (v->w3C << 8));
        q->b30 = 0xFF;
        q->h34 &= ~2;
        moby_set_triggered(q, 1);
        moby_set_state((s32)a0, 4, -1);
        screen_fade_level_us = 2.0f;
        return;
    }
    if (id != -3 && t->fn30(id) == 0) {
        if (t->fn3C(id) != 0) {
            screen_fade_level_us = 2.0f;
            v->w64 = 0x14;
            moby_set_state((s32)a0, 3, -1);
            return;
        }
    }
    challenge_start(a0, v);
}
/* localdecomp:end func_L01_003B0F58 */
