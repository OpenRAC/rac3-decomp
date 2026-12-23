#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/hud_panel_update.h"

/* localdecomp:start func_L01_00436568 */
/* Does nothing; used where a callback is required. */
void hud_draw_stub(void) {

}
/* localdecomp:end func_L01_00436568 */

/* localdecomp:start func_L01_00436570 */
extern char *hud_object;
extern void hud_update(char *);

/* Calls `hud_update` on the HUD panel at +0x1FCA8 of `hud_object`, if that object exists. */
void hud_panel_update(void) {
    char *hud = hud_object;
    if (hud != 0) {
        hud_update(hud + 0x1FCA8);
    }
}
/* localdecomp:end func_L01_00436570 */

/* localdecomp:start func_L01_004365A0 */
extern char *hud_object;
extern void hud_draw(char *);

/* Calls `hud_draw`, which draws the HUD panel at +0x1FCA8 of `hud_object`, if that
   object exists. */
void hud_panel_draw(void) {
    char *hud = hud_object;
    if (hud != 0) {
        hud_draw(hud + 0x1FCA8);
    }
}
/* localdecomp:end func_L01_004365A0 */

/* localdecomp:start func_L01_004365D0 */
/* Does nothing; used where a callback is required. */
void hud_draw_tail_stub(void) {

}
/* localdecomp:end func_L01_004365D0 */

/* localdecomp:start func_L01_004365D8 */
extern char *hud_object;
extern void hud_label_show_text_id(u8 *, s32, s32, s32, s32);

/* Shows the localized format string `text_id`, filled with `arg`, in HUD label `label` for
   `frames` frames (-1 for the default). */
void hud_label_show_format(s32 text_id, s32 arg, s32 frames, s32 label) {
    u8 *hud = (*(u8 * *)&hud_object);
    if (hud != 0) {
        hud_label_show_text_id(&hud[0x1FCA8], label, text_id, arg, frames);
    }
}
/* localdecomp:end func_L01_004365D8 */

/* localdecomp:start func_L01_00436620 */
extern char *hud_object;
extern s32 hud_label_visible(u8 *, s32);

/* Returns whether HUD label `label` is still showing. */
s32 hud_label_active(s32 label) {
    u8 *hud = (*(u8 * *)&hud_object);
    if (hud != 0) {
        return hud_label_visible(hud + 0x1FCA8, label);
    }
    return 0;
}
/* localdecomp:end func_L01_00436620 */

/* localdecomp:start func_L01_00436660 */
extern char *hud_object;
typedef struct {
    u8 pad[0x1FCA8];
    u8 sub[4];
} HudObjectPanel;

extern void hud_label_show_string(void *, s32, s32, s32);

/* Shows the string `text` in HUD label `label` for `frames` frames (-1 for the default). */
void hud_label_show(s32 text, s32 frames, s32 label) {
    if ((*(HudObjectPanel * *)&hud_object) != 0) {
        hud_label_show_string((*(HudObjectPanel * *)&hud_object)->sub, label, text, frames);
    }
}
/* localdecomp:end func_L01_00436660 */

/* localdecomp:start func_L01_004366A0 */
extern char *hud_object;
extern void hud_l01_message_show(u8 *, s32, s32);

/* Shows `text` in the HUD's message box for `frames` frames (-1 for 300). */
void hud_message_show(s32 text, s32 frames) {
    u8 *hud = (*(u8 * *)&hud_object);
    if (hud != 0) {
        hud_l01_message_show(hud + 0x1FCA8, text, frames);
    }
}
/* localdecomp:end func_L01_004366A0 */

/* localdecomp:start func_L01_004366E0 */
extern char *hud_object;
extern void hud_l01_message_hide(char *);

/* Hides the HUD's message box, if the HUD exists. */
void hud_message_hide(void) {
    char *hud = hud_object;
    if (hud != 0) {
        hud_l01_message_hide(hud + 0x1FCA8);
    }
}
/* localdecomp:end func_L01_004366E0 */

/* localdecomp:start func_L01_00436710 */
/* Does nothing; used where a callback is required. */
void hud_update_stub(void) {

}
/* localdecomp:end func_L01_00436710 */

/* localdecomp:start func_L01_00436718 */
extern int display_is_50hz[];
extern void gui_set_aspect_mode(int);

/* Calls `gui_set_aspect_mode` with 1 if `display_is_50hz` is nonzero, else 0. The argument is ignored. */
void hud_apply_aspect_mode(int unused)
{
    gui_set_aspect_mode(display_is_50hz[0] != 0);
}
/* localdecomp:end func_L01_00436718 */

/* localdecomp:start func_L01_00436740 */
extern char level_load_context[];
extern char *hud_object;
extern int D_001CD0C0[];
extern int level_current;
extern int display_is_50hz[];
extern void *func_0011A264(void *, int, int);
extern void hud_apply_aspect_mode(int a0);
extern s32 placement_new(int, int);
extern char *gui_memory_map_construct(int *, int);
extern void hud_draw_stub_00436740(void);
extern void hud_panel_draw(void);
extern void hud_panel_update(void);
extern void hud_update_stub_00436740(void);
typedef struct {
    char pad[0x4DCC];
    void *cb1;
    void *cb2;
} HudCallbacks;

/* Creates the HUD object: fills its arena with 0xCD, clears part of the pad state, constructs
   the object at `hud_object` and installs its two callbacks (empty ones in level 0x1F5). */
void hud_create(void)
{
    char *arena_info = level_load_context;
    char *hud;
    func_0011A264(*(void **)(arena_info + 0x84), 0xCD, 0x40000);
    D_001CD0C0[104] = 0;
    D_001CD0C0[105] = 0;
    D_001CD0C0[106] = 0;
    D_001CD0C0[107] = 0;
    D_001CD0C0[108] = 0;
    D_001CD0C0[109] = 0;
    D_001CD0C0[110] = 0;
    D_001CD0C0[111] = 0;
    D_001CD0C0[112] = 0;
    D_001CD0C0[113] = 0;
    D_001CD0C0[114] = 0;
    D_001CD0C0[115] = 0;
    hud_apply_aspect_mode(display_is_50hz[0]);
    hud = gui_memory_map_construct(placement_new(0x24F10, *(int *)(arena_info + 0x84)), 0x40000);
    hud_object = hud;
    if (level_current == 0x1F5) {
        ((HudCallbacks *)(hud + 0x20000))->cb1 = hud_draw_stub_00436740;
        ((HudCallbacks *)(hud + 0x20000))->cb2 = hud_update_stub_00436740;
    } else {
        ((HudCallbacks *)(hud + 0x20000))->cb1 = hud_panel_draw;
        ((HudCallbacks *)(hud + 0x20000))->cb2 = hud_panel_update;
    }
}
/* localdecomp:end func_L01_00436740 */
