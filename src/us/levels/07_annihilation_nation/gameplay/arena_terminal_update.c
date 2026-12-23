#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003C0710 (src/levels/07_annihilation_nation/L07_003C0710.c) */
/* localdecomp:start func_L07_003BEDC0 */
typedef struct { u8 kind; u8 pad[35]; } ArenaKindEntry;
extern ArenaKindEntry D_L07_002BC920_003BEDC0[];
extern s32 D_L07_002D3270 __attribute__((section(".data")));
extern u8 *hero_pad_us;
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
extern void arena_terminal_init(u8 *);
extern void arena_entry_hints(u8 *);
extern s32 hero_near_and_free(u8 *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void arena_menu_enter(s32);
extern void func_003A2F98(void *);
extern s32 moby_state_entered(void *);
extern void hud_bolts_dismiss(s32);
extern void hud_health_dismiss(void);
extern void hud_weapon_dismiss(void);
extern s32 func_003883C8(void *);
extern void func_0039BEC0(s32, s32, s32, s32, s32);
extern void level_chunk_load(s32, s32);
extern s32 laser_relay_is_shutting_off(void *);
extern void arena_challenge_won();
extern s32 arena_challenge_result(void *);
extern void moby_set_state(s32, s32, s32);
extern u8 arena_challenge_can_continue(s32);
extern void arena_next_round(u8 *, s32);
extern void frame_draw_callback_add(void *, void *);
extern void arena_result_draw(void);
extern void moby_set_triggered(char *, s32);
extern void music_request_track(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void arena_start_selected_challenge(u8 *);
void arena_terminal_update(u8 *obj) {
    u8 *p;
    s32 r;
    char *q;
    s32 busy;
    if (game_mode_in_cutscene()) return;
    if (obj[0x20] == 0) arena_terminal_init(obj);
    p = *(u8 **)(obj + 0x68);
    switch (obj[0x20]) {
    case 1:
        arena_entry_hints(obj);
        if (hero_near_and_free(obj)) {
            message_slot_show(0, 12, 3144, 1, 0, 0, 0);
            if (D_L07_002D3270 == 12 && (*(s32 *)(hero_pad_us + 0x1A4) & 16)) {
                arena_menu_enter((s32)obj);
                func_003A2F98(hero_pad_us);
            }
        }
        break;
    case 2:
        busy = D_L07_001D6694_003BEDC0;
        (*(u16 *)(obj + 0x96))++;
        if (busy == 0 && *(u16 *)(obj + 0x96) >= 2) arena_menu_enter((s32)obj);
        break;
    case 3:
        message_slot_show(0, 5, 0, 1, 0, 0, 0);
        if (moby_state_entered(obj)) {
            D_L07_001D6678_003BEDC0[3] = 1;
            *(s16 *)(p + 0x34) = 55;
        }
        ((s32 (*)(void))hud_bolts_dismiss)();
        hud_health_dismiss();
        hud_weapon_dismiss();
        if (func_003883C8(p + 0x34)) {
            D_L07_001D6678_003BEDC0[3] = 0;
            func_0039BEC0(3, 1, 17, 0, 0);
        }
        break;
    case 4:
        break;
    case 5:
        if (D_L07_001F2140_003BEDC0) level_chunk_load(0, 0);
        if (laser_relay_is_shutting_off(D_L07_001DF41C_003BEDC0 + (*(s32 *)p << 8)) == 0)
            arena_challenge_won(obj, p[0x38]);
        break;
    case 6:
        r = arena_challenge_result(D_L07_001DF41C_003BEDC0 + (*(s32 *)(p + 4) << 8));
        if (r == 4) break;
        if (r == 0) {
            arena_challenge_won(obj, p[0x38]);
        } else {
            if (r == 1) *(s32 *)(p + 0x30) = -2;
            else if (r == 2 && p[0x38] == 19) *(s32 *)(p + 0x30) = -3;
            moby_set_state((s32)obj, 7, -1);
        }
        break;
    case 7:
        if (moby_state_entered(obj)) {
            *(s16 *)(p + 0x34) = 0;
            *(s16 *)(p + 0x36) = 240;
        }
        D_001A4DBC = 5;
        if (func_003883C8(p + 0x36)) {
            if (!arena_challenge_can_continue(p[0x38]) || D_L07_002D3270 != 0) {
                *(s16 *)(p + 0x34) = 0;
            } else if (++*(s16 *)(p + 0x34) >= 10) arena_next_round(obj, p[0x38]);
        } else frame_draw_callback_add(arena_result_draw, obj);
        break;
    case 8:
        D_001A4DBC = 5;
        if (D_L07_001DED50_003BEDC0 < 1.0f) D_L07_001DED50_003BEDC0 += 0.03f;
        else {
            D_L07_001DED50_003BEDC0 = 1.0f;
            if (D_L07_002BC920_003BEDC0[p[0x38]].kind == 0)
                moby_set_triggered(D_L07_001DF41C_003BEDC0 + (*(s32 *)(p + 4) << 8), 1);
            if (D_L07_001F2140_003BEDC0 != 1) level_chunk_load(1, 0);
            music_request_track(*(s32 *)(p + 0x1C), -1);
            if (*(void **)(p + 0x2C)) {
                q = D_L07_001DF500_003BEDC0 + (*(s32 *)(p + 0x18) << 7);
                hero_teleport(q + 0x30, q + 0x70, 116, 1);
                (*(void (**)(u8 *))(p + 0x2C))(obj);
                *(void **)(p + 0x2C) = 0;
                moby_set_state((s32)obj, 1, -1);
            } else {
                hero_teleport(obj + 0x10, obj + 0xF0, 116, 1);
                camera_scripted_set(0, &D_L07_001DE5A0_003BEDC0, &D_L07_001DE5B0_003BEDC0, 0, 0, 0);
                moby_set_state((s32)obj, 9, -1);
            }
        }
        break;
    case 9:
        if (D_L07_001DED50_003BEDC0 <= 0.0f) {
            D_L07_001DED50_003BEDC0 = 0.0f;
            func_0039BEC0(3, 1, 17, 0, 0);
        } else D_L07_001DED50_003BEDC0 -= 0.1f;
        break;
    case 10:
        if ((D_00142C30[0] & 0x10000) && !game_mode_in_cutscene()) {
            p[0x38] = 0;
            arena_start_selected_challenge(obj);
        }
        break;
    }
}
/* localdecomp:end func_L07_003BEDC0 */
