#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/gameplay/arena_terminal_update.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/globals_ui.h"


/* localdecomp:start func_L07_003C0710 */
extern struct ArenaChallengeMenuTable arena_challenge_menu_table[];
extern s32 D_L07_002D32B0 __attribute__((section(".data")));
extern struct Pad *hero_pad;
extern s32 D_L07_001D6694;
extern u8 D_L07_001D6678[4];
extern s32 D_L07_001F2140 __attribute__((section(".data")));
extern char *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern char *annihilation_cuboids;
__asm__(".extern D_L07_001DF500, 16");
extern s16 D_001A4DBC __attribute__((section(".data")));
extern f32 annihilation_screen_fade;
extern s32 D_00142C30[];
extern s32 arena_menu_camera_position;
__asm__(".extern D_L07_001DE560, 4");
extern s32 arena_menu_camera_angles;
__asm__(".extern D_L07_001DE570, 4");
extern s32 game_mode_in_cutscene(void);
extern void arena_terminal_init(struct Moby *);
extern void arena_entry_hints(struct Moby *);
extern s32 hero_near_and_free(struct Moby *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void arena_menu_enter(s32);
extern void pad_reset_input(void *);
extern s32 moby_state_entered(void *);
extern void hud_bolts_dismiss(s32);
extern void hud_health_dismiss(void);
extern void hud_weapon_dismiss(void);
extern s32 timer_tick_short(void *);
extern void game_mode_push(s32, s32, s32, s32, s32);
extern void level_chunk_load(s32, s32);
extern s32 laser_relay_is_shutting_off(void *);
extern void arena_challenge_won();
extern s32 arena_challenge_result(void *);
extern void moby_set_state(s32, s32, s32);
extern u8 arena_challenge_can_continue(s32);
extern void arena_next_round(struct Moby *, s32);
extern void frame_draw_callback_add(void *, void *);
extern void arena_result_draw(void);
extern void moby_set_triggered(char *, s32);
extern void music_request_track(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void arena_start_selected_challenge(struct Moby *);
/* Update of the arena challenge terminal, which runs the whole challenge cycle: waiting for the
   hero, opening the menu, watching the running challenge, showing the result and fading back to
   the menu or out of the arena. */
void arena_terminal_update(struct Moby *moby) {
    struct Arena2Vars *vars;
    s32 status;
    char *cuboid;
    s32 waiting;
    if (game_mode_in_cutscene()) return;
    if (moby->state == 0) arena_terminal_init(moby);
    vars = moby->pvar;
    switch (moby->state) {
    case 1:
        arena_entry_hints(moby);
        if (hero_near_and_free(moby)) {
            message_slot_show(0, 12, 3144, 1, 0, 0, 0);
            if (D_L07_002D32B0 == 12 && (hero_pad->pressed & 16)) {
                arena_menu_enter((s32)moby);
                pad_reset_input(hero_pad);
            }
        }
        break;
    case 2:
        waiting = D_L07_001D6694;
        (moby->state_time)++;
        if (waiting == 0 && moby->state_time >= 2) arena_menu_enter((s32)moby);
        break;
    case 3:
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (moby_state_entered(moby)) {
            D_L07_001D6678[3] = 1;
            vars->timer_34 = 46;
        }
        ((s32 (*)(void))hud_bolts_dismiss)();
        hud_health_dismiss();
        hud_weapon_dismiss();
        if (timer_tick_short(&vars->timer_34)) {
            D_L07_001D6678[3] = 0;
            game_mode_push(3, 1, 17, 0, 0);
        }
        break;
    case 4:
        break;
    case 5:
        if (D_L07_001F2140) level_chunk_load(0, 0);
        if (laser_relay_is_shutting_off(annihilation_moby_base + (vars->moby_index << 8)) == 0)
            arena_challenge_won(moby, vars->challenge);
        break;
    case 6:
        status = arena_challenge_result(annihilation_moby_base + (vars->moby_index2 << 8));
        if (status == 4) break;
        if (status == 0) {
            arena_challenge_won(moby, vars->challenge);
        } else {
            if (status == 1) vars->unk_30 = -2;
            else if (status == 2 && vars->challenge == 19) vars->unk_30 = -3;
            moby_set_state((s32)moby, 7, -1);
        }
        break;
    /* Result screen; chains into the follow-on round when the entry has one. */
    case 7:
        if (moby_state_entered(moby)) {
            vars->timer_34 = 0;
            vars->timer_36 = 200;
        }
        D_001A4DBC = 4;
        if (timer_tick_short(&vars->timer_36)) {
            if (!arena_challenge_can_continue(vars->challenge) || D_L07_002D32B0 != 0) {
                vars->timer_34 = 0;
            } else if (++vars->timer_34 >= 10) arena_next_round(moby, vars->challenge);
        } else frame_draw_callback_add(arena_result_draw, moby);
        break;
    /* Fades out, then returns the hero and hands over any reward. */
    case 8:
        D_001A4DBC = 4;
        if (annihilation_screen_fade < 1.0f) annihilation_screen_fade += 0.036000002175569534f;
        else {
            annihilation_screen_fade = 1.0f;
            if (arena_challenge_menu_table[vars->challenge].kind == 0)
                moby_set_triggered(annihilation_moby_base + (vars->moby_index2 << 8), 1);
            if (D_L07_001F2140 != 1) level_chunk_load(1, 0);
            music_request_track(vars->track, -1);
            if (vars->unk_2C) {
                cuboid = annihilation_cuboids + (vars->cuboid_index2 << 7);
                hero_teleport(cuboid + 0x30, cuboid + 0x70, 116, 1);
                (((*(void (**)(u8 *))&vars->unk_2C)))(moby);
                vars->unk_2C = 0;
                moby_set_state((s32)moby, 1, -1);
            } else {
                hero_teleport(&moby->position, &moby->rotation, 116, 1);
                camera_scripted_set(0, &arena_menu_camera_position, &arena_menu_camera_angles, 0, 0, 0);
                moby_set_state((s32)moby, 9, -1);
            }
        }
        break;
    case 9:
        if (annihilation_screen_fade <= 0.0f) {
            annihilation_screen_fade = 0.0f;
            game_mode_push(3, 1, 17, 0, 0);
        } else annihilation_screen_fade -= 0.12000000476837158f;
        break;
    case 10:
        if ((D_00142C30[0] & 0x10000) && !game_mode_in_cutscene()) {
            vars->challenge = 0;
            arena_start_selected_challenge(moby);
        }
        break;
    }
}
/* localdecomp:end func_L07_003C0710 */
