#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0032C3A8 (src/levels/03_starship_phoenix/L03_0032C3A8.c) */
typedef struct VrCourseUpdateVars {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x60 - 0x1C];
    s32 q60[8];
    u8 pad2[0xCC - 0x80];
    s32 fCC;
    u8 pad3[0xDC - 0xD0];
    s32 fDC;
    u8 pad4[0xEC - 0xE0];
    u8 bEC[4];
    u8 bF0;
    u8 bF1;
    u16 hF2;
    u8 bF4;
    u8 pad5;
    u8 bF6;
    u8 pad6;
    s32 fF8;
    u8 pad7[0x104 - 0xFC];
    s32 f104;
} VrCourseUpdateVars;
typedef struct VrCourseMoby {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x20 - 0x1C];
    u8 b20;
    u8 pad2[0x68 - 0x21];
    VrCourseUpdateVars *p68;
    u8 pad3[0x100 - 0x6C];
} VrCourseMoby;
typedef struct ChallengeCourseRounds {
    s16 h0;
    u8 pad2[2];
    u32 *p4;
    u8 b8;
    u8 pad9[0x28 - 9];
} ChallengeCourseRounds;
typedef struct VrCourseHeroResult {
    u8 pad[0x2824];
    f32 f2824;
    u8 pad1[0x2850 - 0x2828];
    s32 f2850;
} VrCourseHeroResult;

/* localdecomp:start func_L03_0032BD00 */
extern f32 screen_dim_level_l03_us;
extern VrCourseMoby *moby_array_us;
__asm__(".extern D_L03_001DD14A, 1");
extern u8 vr_course_reopen_menu_us;
extern ChallengeCourseRounds challenge_table_us[];
extern VrCourseHeroResult hero_us[];
extern s32 player_bolts_us[];
extern u8 vr_course_exit_transform_us[];
extern u8 D_001BBB30[];

extern void vr_course_init(VrCourseMoby *);
extern void vr_course_frame_update(VrCourseMoby *);
extern void func_0039BEC0(s32, s32, s32, s32, s32);
extern void moby_set_state(VrCourseMoby *, s32, s32);
extern s32 func_003883C8(void *);
extern s32 func_00388398(void *);
extern void challenge_hud_open(VrCourseMoby *);
extern void challenge_set_open_sections(VrCourseMoby *, s32);
extern void challenge_spawn_round(VrCourseMoby *);
extern void challenge_group_apply(VrCourseMoby *);
extern s32 challenge_animate_sections(VrCourseMoby *);
extern s32 vr_course_moby_is_ready(void *);
extern s32 vr_course_update_tokens(VrCourseMoby *);
extern void challenge_kill_strays(VrCourseMoby *);
extern void challenge_l03_hud_update(VrCourseMoby *);
extern s32 challenge_award_prize(VrCourseMoby *, s32);
extern void vr_course_finish(VrCourseMoby *);
extern void frame_draw_callback_add(void *, void *);
extern void challenge_draw_result(void);
extern void func_0039FB08(s32);
extern void challenge_arena_reset(VrCourseMoby *);
extern void challenge_return_lent_item(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void weapon_objects_end(s32, s32);
extern s32 hud_label_active(s32);
extern s32 moby_state_entered(VrCourseMoby *);
extern void vr_course_return_to_start(VrCourseMoby *);
extern void teleport_hero_to(void *, s32);

void vr_course_update(VrCourseMoby *self) {
    VrCourseUpdateVars *p;
    f32 f;
    s32 ok;
    s32 z;
    VrCourseMoby *g;

    vr_course_init(self);
    vr_course_frame_update(self);
    p = self->p68;
    switch (self->b20) {
    case 2:
        screen_dim_level_l03_us = screen_dim_level_l03_us - 0.1f;
        if (screen_dim_level_l03_us <= 0.0f) {
            func_0039BEC0(3, 1, 0x11, 0, 0);
            moby_set_state(self, 3, -1);
        }
        break;
    case 4:
        if (func_003883C8(&p->hF2)) {
            challenge_hud_open(self);
            moby_set_state(self, 5, -1);
        }
        break;
    case 5: {
        s32 i = p->bF1;
        s32 j = p->bF0 << 2;
        ChallengeCourseRounds *e = &challenge_table_us[i];
        challenge_set_open_sections(self, *((u8 *)e->p4 + j));
        challenge_spawn_round(self);
        if (e->b8) {
            challenge_group_apply(self);
        }
        moby_set_state(self, 6, -1);
        break;
    }
    case 6: {
        s32 i;
        z = challenge_animate_sections(self) == 0;
        ok = 1;
        for (i = 0; i < 8; i++) {
            if (!vr_course_moby_is_ready((u8 *)moby_array_us + (p->q60[i] << 8))) {
                ok = 0;
                break;
            }
        }
        if (ok) {
            vr_course_update_tokens(self);
            if (z) {
                moby_set_state(self, 7, -1);
            }
        }
        break;
    }
    case 7:
        challenge_kill_strays(self);
        if (vr_course_update_tokens(self) == 0) {
            moby_set_state(self, 8, -1);
        }
        break;
    case 8: {
        s32 i = p->bF1;
        s32 j = p->bF0;
        ChallengeCourseRounds *e = &challenge_table_us[i];
        if (j < e->h0 - 1) {
            p->fF8 = 0;
            p->bF0 = j + 1;
            challenge_l03_hud_update(self);
            moby_set_state(self, 5, -1);
        } else {
            p->bF4 = 1;
            if (challenge_award_prize(self, p->bF1)) {
                moby_set_state(self, 10, -1);
            } else {
                vr_course_finish(self);
            }
        }
        break;
    }
    case 9:
        hero_us[0].f2824 = 200.0f;
        frame_draw_callback_add(challenge_draw_result, self);
        if (func_00388398(&p->bEC)) {
            if (p->f104 != -1) {
                func_0039FB08(p->f104);
                p->f104 = -1;
            }
        }
        if (func_003883C8(&p->hF2)) {
            hero_us[0].f2850 = player_bolts_us[2];
            challenge_arena_reset(self);
            if (p->bF1 > 8) {
                challenge_return_lent_item();
                if (vr_course_reopen_menu_us) {
                    moby_set_state(self, 11, -1);
                } else {
                    hero_teleport(vr_course_exit_transform_us, vr_course_exit_transform_us + 0x10, 0, 1);
                    weapon_objects_end(0, 0);
                    moby_set_state(self, 1, -1);
                }
            } else {
                moby_set_state(self, 11, -1);
            }
            hero_us[0].f2850 = player_bolts_us[2];
        }
        break;
    case 10:
        if (D_001BBB30[0]) {
            if (hud_label_active(0) == 0) {
                vr_course_finish(self);
            }
        } else {
            if (moby_state_entered(self)) {
                p->bF6 = 0;
            }
            challenge_animate_sections(self);
            g = &moby_array_us[p->fDC];
            f = self->f18;
            if (g->f18 - f > 1.0f) {
                g->p68->f18 = f * 0.01f + g->p68->f18 * 0.99f;
            }
        }
        break;
    case 11:
        screen_dim_level_l03_us = screen_dim_level_l03_us + 0.1f;
        if (1.0f <= screen_dim_level_l03_us) {
            screen_dim_level_l03_us = 1.0f;
            weapon_objects_end(0, 0);
            vr_course_return_to_start(self);
        }
        break;
    case 12:
        screen_dim_level_l03_us = screen_dim_level_l03_us + 0.1f;
        if (1.0f <= screen_dim_level_l03_us) {
            screen_dim_level_l03_us = 1.0f;
            teleport_hero_to(moby_array_us + *(s32 *)((u8 *)p + 0xCC), 0);
            moby_set_state(self, 1, -1);
        }
        break;
    case 1:
    case 3:
    case 13:
    default:
        break;
    }
}
/* localdecomp:end func_L03_0032BD00 */
