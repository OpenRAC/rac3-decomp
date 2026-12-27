#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/pad.h"

/* localdecomp:start func_L07_003BEDC0 */
typedef struct {
    /* 0x00 */ u8 kind;
    /* 0x01 */ u8 pad[35];
} ArenaKindEntry;
extern ArenaKindEntry D_L07_002BC920_003BEDC0[];
extern s32 D_L07_002D3270 __attribute__((section(".data")));
extern struct Pad *hero_pad_us;
extern s32 D_L07_001D6694_003BEDC0;
extern u8 D_L07_001D6678_003BEDC0[4];
extern s32 D_L07_001F2140_003BEDC0 __attribute__((section(".data")));
extern char *D_L07_001DF41C_003BEDC0;
__asm__(".extern D_L07_001DF41C_003BEDC0, 16");
extern char *D_L07_001DF500_003BEDC0;
__asm__(".extern D_L07_001DF500_003BEDC0, 16");
extern s16 D_001A4DBC __attribute__((section(".data")));
extern f32 D_L07_001DED50_003BEDC0;
extern s32 D_00142C30[];
extern s32 D_L07_001DE5A0_003BEDC0;
__asm__(".extern D_L07_001DE5A0_003BEDC0, 4");
extern s32 D_L07_001DE5B0_003BEDC0;
__asm__(".extern D_L07_001DE5B0_003BEDC0, 4");
extern s32 game_mode_in_cutscene(void);
extern void arena_terminal_init(struct Moby *);
extern void arena_entry_hints_us(struct Moby *);
extern s32 hero_near_and_free(struct Moby *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void arena_menu_enter_us(s32);
extern void pad_reset_input_us(void *);
extern s32 moby_state_entered(void *);
extern void hud_bolts_dismiss(s32);
extern void hud_health_dismiss(void);
extern void hud_weapon_dismiss(void);
extern s32 timer_tick_short_us(void *);
extern void game_mode_push_us(s32, s32, s32, s32, s32);
extern void level_chunk_load(s32, s32);
extern s32 laser_relay_is_shutting_off(void *);
extern void arena_challenge_won();
extern s32 arena_challenge_result(void *);
extern void moby_set_state(s32, s32, s32);
extern u8 arena_challenge_can_continue(s32);
extern void arena_next_round(struct Moby *, s32);
extern void frame_draw_callback_add(void *, void *);
extern void arena_result_draw_us(void);
extern void moby_set_triggered(char *, s32);
extern void music_request_track(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void arena_start_selected_challenge(struct Moby *);
/* Update of the arena challenge terminal, which runs the whole challenge cycle: waiting for the
   hero, opening the menu, watching the running challenge, showing the result and fading back to
   the menu or out of the arena. */
void arena_terminal_update_us(struct Moby *obj) {
    struct Arena2Vars *p;
    s32 r;
    char *q;
    s32 busy;
    if (game_mode_in_cutscene()) return;
    if (obj->state == 0) arena_terminal_init(obj);
    p = obj->pvar;
    switch (obj->state) {
    case 1:
        arena_entry_hints_us(obj);
        if (hero_near_and_free(obj)) {
            message_slot_show(0, 12, 3144, 1, 0, 0, 0);
            if (D_L07_002D3270 == 12 && (hero_pad_us->pressed & 16)) {
                arena_menu_enter_us((s32)obj);
                pad_reset_input_us(hero_pad_us);
            }
        }
        break;
    case 2:
        busy = D_L07_001D6694_003BEDC0;
        (obj->state_time)++;
        if (busy == 0 && obj->state_time >= 2) arena_menu_enter_us((s32)obj);
        break;
    case 3:
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (moby_state_entered(obj)) {
            D_L07_001D6678_003BEDC0[3] = 1;
            p->timer_34 = 55;
        }
        ((s32 (*)(void))hud_bolts_dismiss)();
        hud_health_dismiss();
        hud_weapon_dismiss();
        if (timer_tick_short_us(&p->timer_34)) {
            D_L07_001D6678_003BEDC0[3] = 0;
            game_mode_push_us(3, 1, 17, 0, 0);
        }
        break;
    case 4:
        break;
    case 5:
        if (D_L07_001F2140_003BEDC0) level_chunk_load(0, 0);
        if (laser_relay_is_shutting_off(D_L07_001DF41C_003BEDC0 + (p->moby_index << 8)) == 0)
            arena_challenge_won(obj, p->challenge);
        break;
    case 6:
        r = arena_challenge_result(D_L07_001DF41C_003BEDC0 + (p->moby_index2 << 8));
        if (r == 4) break;
        if (r == 0) {
            arena_challenge_won(obj, p->challenge);
        } else {
            if (r == 1) p->unk_30 = -2;
            else if (r == 2 && p->challenge == 19) p->unk_30 = -3;
            moby_set_state((s32)obj, 7, -1);
        }
        break;
    case 7:
        if (moby_state_entered(obj)) {
            p->timer_34 = 0;
            p->timer_36 = 240;
        }
        D_001A4DBC = 5;
        if (timer_tick_short_us(&p->timer_36)) {
            if (!arena_challenge_can_continue(p->challenge) || D_L07_002D3270 != 0) {
                p->timer_34 = 0;
            } else if (++p->timer_34 >= 10) arena_next_round(obj, p->challenge);
        } else frame_draw_callback_add(arena_result_draw_us, obj);
        break;
    case 8:
        D_001A4DBC = 5;
        if (D_L07_001DED50_003BEDC0 < 1.0f) D_L07_001DED50_003BEDC0 += 0.03f;
        else {
            D_L07_001DED50_003BEDC0 = 1.0f;
            if (D_L07_002BC920_003BEDC0[p->challenge].kind == 0)
                moby_set_triggered(D_L07_001DF41C_003BEDC0 + (p->moby_index2 << 8), 1);
            if (D_L07_001F2140_003BEDC0 != 1) level_chunk_load(1, 0);
            music_request_track(p->track, -1);
            if (p->unk_2C) {
                q = D_L07_001DF500_003BEDC0 + (p->cuboid_index2 << 7);
                hero_teleport(q + 0x30, q + 0x70, 116, 1);
                (((*(void (**)(u8 *))&p->unk_2C)))(obj);
                p->unk_2C = 0;
                moby_set_state((s32)obj, 1, -1);
            } else {
                hero_teleport(&obj->position, &obj->rotation, 116, 1);
                camera_scripted_set(0, &D_L07_001DE5A0_003BEDC0, &D_L07_001DE5B0_003BEDC0, 0, 0, 0);
                moby_set_state((s32)obj, 9, -1);
            }
        }
        break;
    case 9:
        if (D_L07_001DED50_003BEDC0 <= 0.0f) {
            D_L07_001DED50_003BEDC0 = 0.0f;
            game_mode_push_us(3, 1, 17, 0, 0);
        } else D_L07_001DED50_003BEDC0 -= 0.1f;
        break;
    case 10:
        if ((D_00142C30[0] & 0x10000) && !game_mode_in_cutscene()) {
            p->challenge = 0;
            arena_start_selected_challenge(obj);
        }
        break;
    }
}
/* localdecomp:end func_L07_003BEDC0 */
