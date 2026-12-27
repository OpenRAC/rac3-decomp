#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/pad.h"
/* localdecomp:start func_L01_00492D18 */
typedef struct {
    /* 0x00 */ s32 pad;
    /* 0x04 */ s32 (*unk_04)(void);
    /* 0x08 */ s32 pad8;
    /* 0x0C */ s32 (*unk_0C)(void);
} Call;
extern u8 D_001D91C0_sda;
extern s16 D_001D91C2_sda;
extern f32 D_001D91C4_sda;
extern s32 D_001D545C_sda_00492D18;
extern u8 *D_001D52FC_sda;
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern f32 screen_fade_level_us;
__asm__(".extern D_L01_001DF9D0, 16");
extern Call *class_vtable_get_kind0(s32,s32);
extern void detail_screen_gui_release(void);
extern void pause_menu_set_exit_action(s32);
extern s32 pause_menu_exit_screen(void);
extern void gui_screen_set_next(s32);
extern void func_L01_005120B8_00492D18(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x1C4];
    /* 0x1C4 */ s32 unk_1C4;
} SdaData;


/* Handles menu input for the current screen state: waits for a button press or a timer, then calls
 * the callbacks of the screen object (class 0x1936 or 0x1AD1) and moves on with `gui_screen_set_next`
 * or sets the wait states. */
void class_message_screen_update_us(void *arg) {
    if (D_001D91C0_sda == 1) {
        if (hero_pad_us->menu_pressed & 0x10) D_001D91C0_sda = 0;
    } else if (D_001D91C0_sda == 2) {
        if (++D_001D91C2_sda >= D_001D91C4_sda) {
            detail_screen_gui_release();
            gui_screen_set_next(pause_menu_exit_screen());
                func_L01_005120B8_00492D18(arg);
        }
    } else if (D_001D545C_sda_00492D18 == 3) {
        Call *p = class_vtable_get_kind0(0x1936,0x10);
        if (p) {
            if (p->unk_04() || (((SdaData *)D_001D52FC_sda)->unk_1C4&0x80)) {
                pause_menu_set_exit_action(4);
                gui_screen_set_next(pause_menu_exit_screen());
                func_L01_005120B8_00492D18(arg);
            } else if (p->unk_0C()) {
                gui_screen_set_next(pause_menu_exit_screen());
                func_L01_005120B8_00492D18(arg);
            }
        }
    } else if (D_001D545C_sda_00492D18 == 7) {
        Call *p = class_vtable_get_kind0(0x1AD1,0xC);
        if (hero_pad_us->menu_pressed&0x80) {
            pause_menu_set_exit_action(4);
            gui_screen_set_next(pause_menu_exit_screen());
                func_L01_005120B8_00492D18(arg);
        } else if (p) {
            s32 r = p->unk_04();
            if (r == 1) {
                gui_screen_set_next(pause_menu_exit_screen());
                func_L01_005120B8_00492D18(arg);
            } else if (r == 3) {
                pause_menu_set_exit_action(10);
                D_001D91C0_sda = 2;
                screen_fade_level_us = 1.0f;
                D_001D91C2_sda = 0;
            } else if (r == 2) D_001D91C0_sda = 1;
        }
    }
}
/* localdecomp:end func_L01_00492D18 */
