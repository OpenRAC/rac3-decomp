#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/vr_course_update.h"

typedef struct VrCourseFinishVars {
    u8 pad0[0xF2];
    u16 f2;
    u8 f4;
    u8 pad1[0x108 - 0xF5];
    s32 f108;
} VrCourseFinishVars;

typedef struct EnemyGroupTokenVars {
    u8 pad[0xB4];
    s32 cnt[16];
} EnemyGroupTokenVars;

typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x10]; } VrCourseCuboid;
typedef struct { u8 pad0[0x68]; struct { u8 pad[0xD0]; s32 idx; } *p68; } Obj_32CF78;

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

/* localdecomp:start func_L03_0032C3A8 */
extern f32 screen_dim_level_l03;
extern VrCourseMoby *moby_array;
__asm__(".extern D_L03_001DD10A, 1");
extern u8 vr_course_reopen_menu;
extern ChallengeCourseRounds challenge_table[];
extern VrCourseHeroResult hero[];
extern s32 player_bolts[];
extern u8 vr_course_exit_transform[];
extern u8 D_001BBB30[];

extern void vr_course_init(VrCourseMoby *);
extern void vr_course_frame_update(VrCourseMoby *);
extern void game_mode_push(s32, s32, s32, s32, s32);
extern void moby_set_state(VrCourseMoby *, s32, s32);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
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
extern void sound_stop(s32);
extern void challenge_arena_reset(VrCourseMoby *);
extern void challenge_return_lent_item(void);
extern void hero_teleport(void *, void *, s32, s32);
extern void weapon_objects_end(s32, s32);
extern s32 hud_label_active(s32);
extern s32 moby_state_entered(VrCourseMoby *);
extern void vr_course_return_to_start(VrCourseMoby *);
extern void teleport_hero_to(void *, s32);

/* Update of the controller that runs the Starship Phoenix challenge courses (probably VR
   training): fades, spawns each enemy wave, waits for it to be cleared, then pays the reward,
   shows the result and puts the hero back. */
void vr_course_update(VrCourseMoby *moby) {
    VrCourseUpdateVars *vars;
    f32 own_z;
    s32 all_ready;
    s32 arena_settled;
    VrCourseMoby *platform;

    vr_course_init(moby);
    vr_course_frame_update(moby);
    vars = moby->p68;
    switch (moby->b20) {
    case 2:
        screen_dim_level_l03 = screen_dim_level_l03 - 0.1200000048f;
        if (screen_dim_level_l03 <= 0.0f) {
            game_mode_push(3, 1, 0x11, 0, 0);
            moby_set_state(moby, 3, -1);
        }
        break;
    case 4:
        if (timer_tick_short(&vars->hF2)) {
            challenge_hud_open(moby);
            moby_set_state(moby, 5, -1);
        }
        break;
    case 5: {
        s32 i = vars->bF1;
        s32 j = vars->bF0 << 2;
        ChallengeCourseRounds *course = &challenge_table[i];
        challenge_set_open_sections(moby, *((u8 *)course->p4 + j));
        challenge_spawn_round(moby);
        if (course->b8) {
            challenge_group_apply(moby);
        }
        moby_set_state(moby, 6, -1);
        break;
    }
    case 6: {
        s32 i;
        arena_settled = challenge_animate_sections(moby) == 0;
        all_ready = 1;
        for (i = 0; i < 8; i++) {
            if (!vr_course_moby_is_ready((u8 *)moby_array + (vars->q60[i] << 8))) {
                all_ready = 0;
                break;
            }
        }
        if (all_ready) {
            vr_course_update_tokens(moby);
            if (arena_settled) {
                moby_set_state(moby, 7, -1);
            }
        }
        break;
    }
    case 7:
        challenge_kill_strays(moby);
        if (vr_course_update_tokens(moby) == 0) {
            moby_set_state(moby, 8, -1);
        }
        break;
    case 8: {
        s32 i = vars->bF1;
        s32 j = vars->bF0;
        ChallengeCourseRounds *course = &challenge_table[i];
        if (j < course->h0 - 1) {
            vars->fF8 = 0;
            vars->bF0 = j + 1;
            challenge_l03_hud_update(moby);
            moby_set_state(moby, 5, -1);
        } else {
            vars->bF4 = 1;
            if (challenge_award_prize(moby, vars->bF1)) {
                moby_set_state(moby, 10, -1);
            } else {
                vr_course_finish(moby);
            }
        }
        break;
    }
    case 9:
        hero[0].f2824 = 200.0f;
        frame_draw_callback_add(challenge_draw_result, moby);
        if (timer_tick(&vars->bEC)) {
            if (vars->f104 != -1) {
                sound_stop(vars->f104);
                vars->f104 = -1;
            }
        }
        if (timer_tick_short(&vars->hF2)) {
            hero[0].f2850 = player_bolts[2];
            challenge_arena_reset(moby);
            if (vars->bF1 > 8) {
                challenge_return_lent_item();
                if (vr_course_reopen_menu) {
                    moby_set_state(moby, 11, -1);
                } else {
                    hero_teleport(vr_course_exit_transform, vr_course_exit_transform + 0x10, 0, 1);
                    weapon_objects_end(0, 0);
                    moby_set_state(moby, 1, -1);
                }
            } else {
                moby_set_state(moby, 11, -1);
            }
            hero[0].f2850 = player_bolts[2];
        }
        break;
    case 10:
        if (D_001BBB30[0]) {
            if (hud_label_active(0) == 0) {
                vr_course_finish(moby);
            }
        } else {
            if (moby_state_entered(moby)) {
                vars->bF6 = 0;
            }
            challenge_animate_sections(moby);
            platform = &moby_array[vars->fDC];
            own_z = moby->f18;
            if (platform->f18 - own_z > 1.0f) {
                platform->p68->f18 = own_z * 0.01f + platform->p68->f18 * 0.99f;
            }
        }
        break;
    case 11:
        screen_dim_level_l03 = screen_dim_level_l03 + 0.1200000048f;
        if (1.0f <= screen_dim_level_l03) {
            screen_dim_level_l03 = 1.0f;
            weapon_objects_end(0, 0);
            vr_course_return_to_start(moby);
        }
        break;
    case 12:
        screen_dim_level_l03 = screen_dim_level_l03 + 0.1200000048f;
        if (1.0f <= screen_dim_level_l03) {
            screen_dim_level_l03 = 1.0f;
            teleport_hero_to(moby_array + *(s32 *)((u8 *)vars + 0xCC), 0);
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
    case 3:
    case 13:
    default:
        break;
    }
}
/* localdecomp:end func_L03_0032C3A8 */
