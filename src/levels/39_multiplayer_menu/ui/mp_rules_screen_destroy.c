#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "structs/multiplayer_menu_records.h"

/* declared by functions of L39_0068C4E0.c, which this file was cut from */
extern void mp_menu_row_bars_set(void *, s32, s32, s32, f32, f32, f32, f32);

/* localdecomp:start func_L39_0068D1C8 */
extern u8 mp_rules_screen_vtable[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_rules_screen_destroy(struct MpErrorDialogScreen2 *menu, s32 flags)
{
    menu->unk_60 = mp_rules_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_0068D1C8 */

/* localdecomp:start func_L39_0068D1F0 */
extern f32 D_001DC46C_sda;
extern f32 D_001DC470_sda;
extern f32 D_001DC474_sda;
extern f32 D_001DC478_sda;
extern f32 D_001DC47C_sda;
extern void mp_menu_elements_create(void *menu, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);

/*
 * Makes the GUI elements of the rules screen. Same shape as `mp_two_choice_frame` (task 4);
 * constants from the $gp slots at -0x444..-0x434.
 */
void mp_rules_screen_create_elements(void *menu)
{
    s32 element_args[4];
    mp_menu_elements_create(menu, D_001DC46C_sda, D_001DC470_sda, D_001DC474_sda, D_001DC478_sda, D_001DC47C_sda, element_args, element_args, element_args, element_args, element_args);
}
/* localdecomp:end func_L39_0068D1F0 */

/* localdecomp:start func_L39_0068D230 */
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_enter(void *);
extern s32 text_get(s32);
extern s32 mp_sprintf(u8 *, u8 *, ...);
extern f32 D_001DC480_sda;
extern f32 D_001DC484_sda;
extern f32 D_001DC488_sda;
extern f32 D_001DC48C_sda;
extern f32 D_001DC490_sda;

typedef struct S_0068D230_obj S_0068D230_obj;
typedef struct {
    u8 pad00[0x1C];
    void (*unk_1C)(S_0068D230_obj *, s32, s32);
    u8 pad20[0x20];
    void (*unk_40)(S_0068D230_obj *, s32);
    u8 pad44[0x4];
    void (*unk_48)(S_0068D230_obj *, s32, s32);
    void (*unk_4C)(S_0068D230_obj *, s32, s32);
    u8 pad50[0x68];
    void (*unk_B8)(S_0068D230_obj *, s32);
} S_0068D230_vt;
struct S_0068D230_obj {
    u8 pad00[0x60];
    S_0068D230_vt *vt;
};

typedef struct {
    u8 pad000[0x110];
    S_0068D230_obj *rows[6];
    u8 pad128[0x180];
    s32 mode;
    s32 time_limit;
    u8 unk_2B0;
    u8 pad2B1[3];
    s32 score_limit;
    s32 unk_2B8;
    s32 capture_limit;
    s32 unk_2C0;
} MpRulesScreen;

/*
 * Enters the rules screen and fills it with the rules of the match. It opens the menu, sets each
 * of the six text rows up and fills them with the rules. Mode 1 (CTF and Siege) shows the capture
 * limit rows (texts 0x166C to 0x166E and 0x166F or 0x1670), mode 0 the single limit row (0x185A or
 * 0x185B), another mode only the first rows.
 */
void mp_rules_screen_enter(MpRulesScreen *screen)
{
    u8 line_text[64];
    S_0068D230_obj **widget_ptr;
    s32 i;

    mp_menu_slot_push(0x320000);
    mp_menu_enter(screen);
    widget_ptr = screen->rows;
    for (i = 5; i >= 0; i--) {
        (*widget_ptr)->vt->unk_40(*widget_ptr, 1);
        (*widget_ptr)->vt->unk_4C(*widget_ptr, 0x40, 1);
        (*widget_ptr)->vt->unk_1C(*widget_ptr, 1, 0);
        (*widget_ptr)->vt->unk_48(*widget_ptr, 3, 3);
        widget_ptr++;
    }

    if (screen->mode == 1) {
        if (screen->capture_limit == 0) {
            screen->rows[4]->vt->unk_B8(screen->rows[4], text_get(0x166C));
        } else if (screen->capture_limit == 1) {
            screen->rows[4]->vt->unk_B8(screen->rows[4], text_get(0x166E));
        } else {
            mp_sprintf(line_text, (u8 *)text_get(0x166D), screen->capture_limit);
            screen->rows[4]->vt->unk_B8(screen->rows[4], (s32)line_text);
        }
        if (screen->unk_2C0 == 0) {
            screen->rows[5]->vt->unk_B8(screen->rows[5], text_get(0x1670));
        } else {
            screen->rows[5]->vt->unk_B8(screen->rows[5], text_get(0x166F));
        }
        mp_menu_row_bars_set(screen, 0, 5, 0x332299DE, D_001DC480_sda,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -2.0f * 0.125f
                              - (D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f),
                          D_001DC488_sda - D_001DC490_sda);
    } else if (screen->mode == 0) {
        screen->rows[4]->vt->unk_1C(screen->rows[4], 0, 0);
        if (screen->unk_2C0 == 0) {
            screen->rows[5]->vt->unk_B8(screen->rows[5], text_get(0x185A));
        } else {
            screen->rows[5]->vt->unk_B8(screen->rows[5], text_get(0x185B));
        }
        mp_menu_row_bars_set(screen, 0, 3, 0x332299DE, D_001DC480_sda,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -2.0f * 0.125f
                              - (D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f),
                          D_001DC488_sda - D_001DC490_sda);
    } else {
        screen->rows[4]->vt->unk_1C(screen->rows[4], 0, 0);
        screen->rows[5]->vt->unk_1C(screen->rows[5], 0, 0);
        mp_menu_row_bars_set(screen, 0, 3, 0x332299DE, D_001DC480_sda,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -2.0f * 0.125f
                              - (D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f),
                          D_001DC488_sda - D_001DC490_sda);
    }

    if (screen->time_limit == 0) {
        screen->rows[0]->vt->unk_B8(screen->rows[0], text_get(0x1672));
    } else {
        mp_sprintf(line_text, (u8 *)text_get(0x1671), screen->time_limit);
        screen->rows[0]->vt->unk_B8(screen->rows[0], (s32)line_text);
    }
    if (screen->score_limit == 0) {
        screen->rows[1]->vt->unk_B8(screen->rows[1], text_get(0x168C));
    } else {
        mp_sprintf(line_text, (u8 *)text_get(0x168D), screen->score_limit);
        screen->rows[1]->vt->unk_B8(screen->rows[1], (s32)line_text);
    }
    if (screen->unk_2B0 != 0) {
        screen->rows[2]->vt->unk_B8(screen->rows[2], text_get(0x1673));
    } else {
        screen->rows[2]->vt->unk_B8(screen->rows[2], text_get(0x1674));
    }
    if (screen->unk_2B8 != 0) {
        screen->rows[3]->vt->unk_B8(screen->rows[3], text_get(0x192E));
    } else {
        screen->rows[3]->vt->unk_B8(screen->rows[3], text_get(0x192D));
    }
}
/* localdecomp:end func_L39_0068D230 */
