#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005A8ED8 */
typedef struct {
    /* 0x00 */ s32 (*fn)(void);
    /* 0x04 */ s32 arg;
} HudGuiHookEntryMp;
typedef struct {
    char pad0[0x24DA0];
    void (*fnA)(void);
    char pad1[0x14];
    s32 (*fnB)(void);
    char pad2[4];
    HudGuiHookEntryMp tblA[4];
    HudGuiHookEntryMp tblB[3];
} HudGuiHooksViewMp;
extern s32 hud_gui_update_blocked_mp;
extern HudGuiHooksViewMp *mp_hud_gui;
extern void hud_gui_update_message_boxes_mp(void);

/* The interface object's per-frame update: runs its own hook and then the registered update
   callbacks; if none of them returns nonzero, calls the main update and the per-player one. Does
   nothing while `hud_gui_update_blocked_mp` is set. */
void hud_gui_run_frame_hooks_mp(void) {
    s32 i;
    s32 handled;

    if (hud_gui_update_blocked_mp == 0 && mp_hud_gui != 0) {
        if (mp_hud_gui->fnB != 0) {
            if (mp_hud_gui->fnB() != 0) return;
        }
        handled = 0;
        for (i = 0; i < 4; i++) {
            HudGuiHooksViewMp *ui = mp_hud_gui;
            if (ui->tblA[i].fn != 0) {
                handled |= (&ui->tblA[i])->fn();
            }
        }
        if (handled != 0) return;
        for (i = 0; i < 3; i++) {
            HudGuiHooksViewMp *ui = mp_hud_gui;
            if (ui->tblB[i].fn != 0) {
                handled |= (&ui->tblB[i])->fn();
            }
        }
        if (handled != 0) return;
        if (mp_hud_gui != 0) {
            mp_hud_gui->fnA();
            hud_gui_update_message_boxes_mp();
        }
    }
}
/* localdecomp:end func_L39_005A8ED8 */
