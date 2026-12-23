#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006A8138 (src/levels/39_multiplayer_menu/L39_006A7928.c) */
extern s32 **mp_lobby_context_us;
extern s32 mp_network_state_us[];

/* localdecomp:start func_L39_006A5820 */
__asm__(".extern D_L39_0024D860, 16");
typedef struct S_006A8138_obj S_006A8138_obj;
typedef struct {
    u8 pad0[0x1C];
    void (*f1C)(S_006A8138_obj *, s32, s32);
    u8 pad20[0x4];
    void (*f24)(S_006A8138_obj *, s32);
} S_006A8138_vt;
struct S_006A8138_obj {
    u8 pad0[0x60];
    S_006A8138_vt *vt;
};
typedef struct {
    u8 pad0[0x11C];
    S_006A8138_obj *obj;
    u8 pad120[0x470 - 0x120];
    s32 f470;
    u8 f474;
    u8 pad475[3];
    s32 f478;
} ResultsRematchButtonData;
extern s32 mp_network_state_us[];
extern s32 **mp_lobby_context_us;
extern f32 mp_results_rematch_bounds_us[];
extern u8 mp_results_empty_text_us[];
extern void mp_menu_set_footer_left(void *, void *);
extern void *func_00381FF0(s32);
extern void mp_menu_select_item_us(void *, s32, s32);
extern void mp_menu_highlight_set(void *, s32, f32, f32, s32, s32, f32, f32, f32, f32);

/* Updates a multiplayer menu item: sets its enabled flag from the pad state and, depending on the
 * selection and its slot, sets its caption text, its icon state and the highlight animation
 * parameters through its object's vtable. */
void mp_results_rematch_prompt_us(void *a0)
{
    ResultsRematchButtonData *p = a0;
    S_006A8138_vt *vt;
    s32 w;

    if (mp_network_state_us[0x174 / 4] == 0 &&
        (mp_network_state_us[0x170 / 4] != 0 || ((u8 *)mp_network_state_us)[0x168] != 0)) {
        p->f474 = 1;
    } else {
        p->f474 = 0;
        mp_menu_set_footer_left(p, mp_results_empty_text_us);
    }
    if (mp_network_state_us[0x174 / 4] != 0) {
        return;
    }
    w = *mp_lobby_context_us[0x30 / 4];
    if (((u8 *)mp_network_state_us)[0x168] != 0 && p->f478 < 0) {
        vt = p->obj->vt;
        vt->f24(p->obj, (s32)func_00381FF0(0x1297));
        if (p->f470 == -1 || w == p->f470) {
            p->obj->vt->f1C(p->obj, 3, 0);
            mp_menu_select_item_us(p, 3, 0);
            mp_menu_highlight_set(p, 0, mp_results_rematch_bounds_us[0], mp_results_rematch_bounds_us[1], 3, 3, mp_results_rematch_bounds_us[2], mp_results_rematch_bounds_us[3], 0.026f, 0.25f);
            mp_menu_set_footer_left(p, func_00381FF0(0x124));
        } else {
            p->obj->vt->f1C(p->obj, 2, 0);
        }
    } else {
        vt = p->obj->vt;
        vt->f24(p->obj, (s32)func_00381FF0(0xF8C));
        if (p->f478 != -1) {
            p->obj->vt->f1C(p->obj, 3, 0);
            mp_menu_select_item_us(p, 3, 0);
            mp_menu_highlight_set(p, 0, mp_results_rematch_bounds_us[0], mp_results_rematch_bounds_us[1], 3, 3, mp_results_rematch_bounds_us[2], mp_results_rematch_bounds_us[3], 0.026f, 0.25f);
        } else {
            p->obj->vt->f1C(p->obj, 2, 0);
            mp_menu_highlight_set(p, 0, 2.0f, 2.0f, 3, 3, mp_results_rematch_bounds_us[2], mp_results_rematch_bounds_us[3], 0.026f, 0.25f);
            mp_menu_set_footer_left(p, mp_results_empty_text_us);
        }
    }
}
/* localdecomp:end func_L39_006A5820 */
