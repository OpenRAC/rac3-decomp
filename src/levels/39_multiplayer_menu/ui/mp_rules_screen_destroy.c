#include "common.h"

/* declared by functions of L39_0068C4E0.c, which this file was cut from */
extern void func_L39_0068A4A8(void *, s32, s32, s32, f32, f32, f32, f32);

/* localdecomp:start func_L39_0068D1C8 */
/*
 * mp_rules_screen_destroy: Destructor of the rules page (screen 1, vtable D_L39_0047C520): sets
 * its vtable and runs the menu base destructor.
 */
extern u8 D_L39_0047C520[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void func_L39_0068D1C8(void *menu, s32 flags)
{
    *(void **)((u8 *)menu + 96) = D_L39_0047C520;
    func_L39_00688400(menu, flags);
}
/* localdecomp:end func_L39_0068D1C8 */

/* localdecomp:start func_L39_0068D1F0 */
/*
 * mp_rules_screen_create_elements: Creates the panel elements of the rules page (screen 1,
 * vtable D_L39_0047C520) (func_L39_00688460) at the frame's rectangle.
 */
/* Same shape as func_L39_0069E768 (task 4); constants from the $gp slots at -0x444..-0x434. */
extern f32 D_001DC46C_sda;
extern f32 D_001DC470_sda;
extern f32 D_001DC474_sda;
extern f32 D_001DC478_sda;
extern f32 D_001DC47C_sda;
extern void func_L39_00688460(void *menu, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, void *p1, void *p2, void *p3, void *p4, void *p5);

void func_L39_0068D1F0(void *menu)
{
    s32 element_args[4];
    func_L39_00688460(menu, D_001DC46C_sda, D_001DC470_sda, D_001DC474_sda, D_001DC478_sda, D_001DC47C_sda, element_args, element_args, element_args, element_args, element_args);
}
/* localdecomp:end func_L39_0068D1F0 */

/* localdecomp:start func_L39_0068D230 */
/*
 * mp_rules_screen_enter: Opens the rules page (screen 1, vtable D_L39_0047C520) (vtable +0xEC).
 * It opens the menu, sets each of the six text rows up and fills them with the rules. Mode 1
 * (CTF and Siege) shows the capture limit rows (texts 0x166C to 0x166E and 0x166F or 0x1670),
 * mode 0 the single limit row (0x185A or 0x185B), another mode only the first rows. The first
 * four rows show the time limit (0x1671 or 0x1672 for none), the score limit (0x168C or
 * 0x168D), and two yes or no rules (0x1673 or 0x1674, 0x192D or 0x192E). Separator lines go
 * under the rows.
 */
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068AAB8(void *);
extern s32 func_00381FF0(s32);
extern s32 func_00120048(u8 *, u8 *, ...);
extern void func_L39_0068A4A8(void *, s32, s32, s32, f32, f32, f32, f32);
extern f32 D_001DC480_sda;
extern f32 D_001DC484_sda;
extern f32 D_001DC488_sda;
extern f32 D_001DC48C_sda;
extern f32 D_001DC490_sda;

typedef struct S_0068D230_obj S_0068D230_obj;
typedef struct {
    u8 pad00[0x1C];
    void (*f1C)(S_0068D230_obj *, s32, s32);
    u8 pad20[0x20];
    void (*f40)(S_0068D230_obj *, s32);
    u8 pad44[0x4];
    void (*f48)(S_0068D230_obj *, s32, s32);
    void (*f4C)(S_0068D230_obj *, s32, s32);
    u8 pad50[0x68];
    void (*fB8)(S_0068D230_obj *, s32);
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
    u8 v2B0;
    u8 pad2B1[3];
    s32 score_limit;
    s32 v2B8;
    s32 capture_limit;
    s32 v2C0;
} S_0068D230;

void func_L39_0068D230(S_0068D230 *screen)
{
    u8 line_text[64];
    S_0068D230_obj **widget_ptr;
    s32 i;

    func_L39_0067F100(0x320000);
    func_L39_0068AAB8(screen);
    widget_ptr = screen->rows;
    for (i = 5; i >= 0; i--) {
        (*widget_ptr)->vt->f40(*widget_ptr, 1);
        (*widget_ptr)->vt->f4C(*widget_ptr, 0x40, 1);
        (*widget_ptr)->vt->f1C(*widget_ptr, 1, 0);
        (*widget_ptr)->vt->f48(*widget_ptr, 3, 3);
        widget_ptr++;
    }

    if (screen->mode == 1) {
        if (screen->capture_limit == 0) {
            screen->rows[4]->vt->fB8(screen->rows[4], func_00381FF0(0x166C));
        } else if (screen->capture_limit == 1) {
            screen->rows[4]->vt->fB8(screen->rows[4], func_00381FF0(0x166E));
        } else {
            func_00120048(line_text, (u8 *)func_00381FF0(0x166D), screen->capture_limit);
            screen->rows[4]->vt->fB8(screen->rows[4], (s32)line_text);
        }
        if (screen->v2C0 == 0) {
            screen->rows[5]->vt->fB8(screen->rows[5], func_00381FF0(0x1670));
        } else {
            screen->rows[5]->vt->fB8(screen->rows[5], func_00381FF0(0x166F));
        }
        func_L39_0068A4A8(screen, 0, 5, 0x332299DE, D_001DC480_sda,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -2.0f * 0.125f
                              - (D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f),
                          D_001DC488_sda - D_001DC490_sda);
    } else if (screen->mode == 0) {
        screen->rows[4]->vt->f1C(screen->rows[4], 0, 0);
        if (screen->v2C0 == 0) {
            screen->rows[5]->vt->fB8(screen->rows[5], func_00381FF0(0x185A));
        } else {
            screen->rows[5]->vt->fB8(screen->rows[5], func_00381FF0(0x185B));
        }
        func_L39_0068A4A8(screen, 0, 3, 0x332299DE, D_001DC480_sda,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -2.0f * 0.125f
                              - (D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f),
                          D_001DC488_sda - D_001DC490_sda);
    } else {
        screen->rows[4]->vt->f1C(screen->rows[4], 0, 0);
        screen->rows[5]->vt->f1C(screen->rows[5], 0, 0);
        func_L39_0068A4A8(screen, 0, 3, 0x332299DE, D_001DC480_sda,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f,
                          D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -2.0f * 0.125f
                              - (D_001DC484_sda + (D_001DC48C_sda - D_001DC490_sda) * -3.0f * 0.125f),
                          D_001DC488_sda - D_001DC490_sda);
    }

    if (screen->time_limit == 0) {
        screen->rows[0]->vt->fB8(screen->rows[0], func_00381FF0(0x1672));
    } else {
        func_00120048(line_text, (u8 *)func_00381FF0(0x1671), screen->time_limit);
        screen->rows[0]->vt->fB8(screen->rows[0], (s32)line_text);
    }
    if (screen->score_limit == 0) {
        screen->rows[1]->vt->fB8(screen->rows[1], func_00381FF0(0x168C));
    } else {
        func_00120048(line_text, (u8 *)func_00381FF0(0x168D), screen->score_limit);
        screen->rows[1]->vt->fB8(screen->rows[1], (s32)line_text);
    }
    if (screen->v2B0 != 0) {
        screen->rows[2]->vt->fB8(screen->rows[2], func_00381FF0(0x1673));
    } else {
        screen->rows[2]->vt->fB8(screen->rows[2], func_00381FF0(0x1674));
    }
    if (screen->v2B8 != 0) {
        screen->rows[3]->vt->fB8(screen->rows[3], func_00381FF0(0x192E));
    } else {
        screen->rows[3]->vt->fB8(screen->rows[3], func_00381FF0(0x192D));
    }
}
/* localdecomp:end func_L39_0068D230 */
