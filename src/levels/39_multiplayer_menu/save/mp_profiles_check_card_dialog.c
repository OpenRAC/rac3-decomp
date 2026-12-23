#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* declared by functions of L39_0068B768.c, which this file was cut from */
extern s32 D_001DC3F4_sda;

/* localdecomp:start func_L39_0068B8B0 */
/*
 * State step of the PROFILES screen: on the result 0xB it shows the message 0xA, starts the
 * load (`game_mode_push_mp`(0x12 ...)), sets the start state to 1, closes the screen (vtable
 * method) and frees the frame; on the result 0x12 it shows the message 0xA and moves the state
 * machine to 1. Returns 1 if it handled the result, otherwise 0.
 */
extern s32 card_dialog_state_mp;
extern s32 D_00241440;
__asm__(".extern D_00241440, 16");
extern s32 D_001DC3F4_sda;
__asm__(".extern D_001DC3F4_sda, 4");
extern void func_L39_00611FC0(s32);
extern void game_mode_push_mp(s32, s32, s32, s32, s32);
extern void mp_menu_elements_free(void);

s32 mp_profiles_check_card_dialog(Obj *menu)
{
    VT *vtable;
    if (card_dialog_state_mp == 0xB) {
        func_L39_00611FC0(0xA);
        game_mode_push_mp(0x12, 1, 4, 0, 0);
        vtable = menu->vt;
        D_00241440 = 1;
        vtable->fn(menu);
        mp_menu_elements_free();
        return 1;
    }
    if (card_dialog_state_mp == 0x12) {
        func_L39_00611FC0(0xA);
        D_001DC3F4_sda = 1;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_0068B8B0 */
