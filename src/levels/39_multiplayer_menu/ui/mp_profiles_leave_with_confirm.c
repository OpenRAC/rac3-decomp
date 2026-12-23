#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* localdecomp:start func_L39_0068B950 */
/*
 * State step of the PROFILES screen: shows a confirm box with the texts 0x8E3, 0x8DF and
 * 0x11E9, shows the message 10, starts a load (`game_mode_push_mp`(4 ...)), sets the start state
 * to 2, closes the screen (vtable method), frees the frame and moves the state machine to 5.
 */
extern void func_L01_00418C80(void);
extern void func_L01_00415C98(int, int);
extern s32 text_get(s32);
extern s32 overlay_screen_set_texts();
extern void gui_slot_release(int);
extern void game_mode_push_mp(int, int, int, int, int);
extern void mp_menu_elements_free(void);
extern s32 D_001DC3F4_sda;
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");

void mp_profiles_leave_with_confirm(Obj *menu) {
    s32 first_text;
    s32 second_text;

    func_L01_00418C80();
    func_L01_00415C98(0x20, 0x10);
    first_text = text_get(0x8E3);
    second_text = text_get(0x8DF);
    overlay_screen_set_texts(first_text, second_text, text_get(0x11E9), 0);
    /* Releases GUI slot 10. */
    gui_slot_release(10);
    game_mode_push_mp(4, 1, 9, 0, 0);
    D_00241440 = 2;
    menu->vt->fn(menu);
    mp_menu_elements_free();
    D_001DC3F4_sda = 5;
}
/* localdecomp:end func_L39_0068B950 */

/* localdecomp:start func_L39_0068BA10 */
/*
 * State step of the PROFILES screen: moves the state machine to 6 when func_L39_0059A1F0
 * returns 2, otherwise to 7.
 */
extern int func_L39_0059A1F0(void);
extern int D_001DC3F4_sda;

void func_L39_0068BA10(void)
{
    switch (func_L39_0059A1F0()) {
    case 2:
        D_001DC3F4_sda = 6;
        break;
    default:
        D_001DC3F4_sda = 7;
    }
}
/* localdecomp:end func_L39_0068BA10 */

/* localdecomp:start func_L39_0068BA40 */
/*
 * State step of the PROFILES screen: registers `mp_profiles_resume_callback` as a callback
 * (`hud_bolts_set_value_pointer`), starts the load (`game_mode_push_mp`(0x12 ...)), sets the start state to
 * 2, closes the screen and frees the frame, and moves the state machine to 3.
 */
extern s32 D_001DC3F4_sda;
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern void mp_profiles_resume_callback(void);
extern void hud_bolts_set_value_pointer(void (*)(void));
extern void game_mode_push_mp(int, int, int, int, int);
extern void mp_menu_elements_free(void);

void mp_profiles_leave_for_game_mode(Obj *menu)
{
    VT *vtable;
    hud_bolts_set_value_pointer(mp_profiles_resume_callback);
    game_mode_push_mp(0x12, 1, 1, 0, 0);
    vtable = menu->vt;
    D_00241440 = 2;
    vtable->fn(menu);
    mp_menu_elements_free();
    D_001DC3F4_sda = 3;
}
/* localdecomp:end func_L39_0068BA40 */

/* localdecomp:start func_L39_0068BAB0 */
/*
 * State step of the PROFILES screen: runs `mp_menu_frame_install` and moves the state machine to 3.
 * Returns 1.
 */
void mp_menu_frame_install();
extern s32 D_001DC3F4_sda;

s32 mp_profiles_resume_menu_frame(void) {
    mp_menu_frame_install();
    D_001DC3F4_sda = 3;
    return 1;
}
/* localdecomp:end func_L39_0068BAB0 */
