#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B30B0 */
typedef struct P_003B30B0 {
    s32 pressed;
    s32 pressed_colour;
    s32 idle_colour;
    s32 stays_down;
    vu0_q rest_pos;
    s32 f20;
    s32 pulse_timer;
    s32 target_colour;
    f32 colour_blend;
} P_003B30B0;
typedef struct Q_003B30B0 {
    u8 pad0[0x24];
    f32 f24;
} Q_003B30B0;
typedef struct M_003B30B0 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    Q_003B30B0 *p24;
    u8 pad28[4];
    f32 f2c;
    u8 b30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x32];
    P_003B30B0 *p68;
    u8 pad6C[0xC];
    s32 r78;
    u8 pad7C[0x1A];
    u16 h96;
    u8 pad98[0x12];
    s16 id;
    u8 padAC[0x10];
    u8 bBC;
} M_003B30B0;

extern s32 D_001D545C;
extern f32 D_L05_001EA6E8[];
extern M_003B30B0 *D_L05_001DFB9C;
extern s16 *D_L05_0021DAE0[];

extern s32 func_L01_0044C108(void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(void *);
extern void func_L01_00456230(void *, s32);
extern void func_L01_00445BE0(s32, s32);
extern void func_L03_004330B8(s32, s32);
extern s32 func_L05_003B2EF0(void *);
extern void func_003A52A0(s32, s32, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern f32 func_0038D0B0(f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_0040F598(s32, s32);

/* Update for a floor button: it rests until pressed, sinks, alerts its group while down, then
   rises again unless set to stay down. Its color pulses between the idle and pressed colors. */
void func_L05_003B30B0(M_003B30B0 *button) {
    P_003B30B0 *pvars;
    vu0_v4 down_pos;
    vu0_v4 delta;
    f32 t;
    s32 colour;
    s16 *group_list;
    M_003B30B0 *member;
    s32 button_state;

    if (func_L01_0044C108(&button->pos) == 0) {
        return;
    }
    pvars = button->p68;
    switch (button->b20) {
    case 0:
        *(vu0_q *)&delta = *(vu0_q *)&down_pos = *(vu0_q *)&button->pos;
        down_pos.z = down_pos.z - 1.0f;
        delta.z = delta.z + 1.0f;
        if (func_003D3CB0(&delta, &down_pos, 2, button, 0) != 0) {
            button->pos.z = D_L05_001EA6E8[0];
        }
        if (pvars->f20 != 0) {
            button->b30 = 0xFF;
        }
        button->pos.z = button->pos.z + (button->f2c * -0.36f) / button->p24->f24;
        pvars->rest_pos = *(vu0_q *)&button->pos;
        button->flags |= 0x10;
        func_L01_004450F0(button, 4, -1);
        break;
    case 1:
        func_L01_00456230(button, 1);
        *(vu0_q *)&down_pos = pvars->rest_pos;
        down_pos.z = down_pos.z - (button->f2c * 0.04f) / button->p24->f24;
        if (1.0f < (f32)button->h96++ / 12.833333f) {
            t = 1.0f;
        } else {
            t = (f32)button->h96++ / 12.833333f;
        }
        vec_sub_ba(&delta, &down_pos, &pvars->rest_pos);
        func_0038CE20(&delta, &delta, t);
        vec_add_ab(&button->pos, &pvars->rest_pos, &delta);
        if (1.0f <= t) {
            func_L01_004450F0(button, 2, -1);
        }
        break;
    case 3:
        *(vu0_q *)&down_pos = pvars->rest_pos;
        down_pos.z = down_pos.z - (button->f2c * 0.04f) / button->p24->f24;
        if (1.0f < (f32)button->h96++ / 12.833333f) {
            t = 0.0f;
        } else {
            t = 1.0f - (f32)button->h96++ / 12.833333f;
        }
        vec_sub_ba(&delta, &down_pos, &pvars->rest_pos);
        func_0038CE20(&delta, &delta, t);
        vec_add_ab(&button->pos, &pvars->rest_pos, &delta);
        if (t <= 0.0f) {
            func_L01_004450F0(button, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(button) != 0) {
            pvars->target_colour = pvars->idle_colour;
            pvars->pressed = 0;
            *(vu0_q *)&button->pos = pvars->rest_pos;
            func_L01_00456230(button, 0);
            if (button->b21 != 0xFF) {
                func_L01_00445BE0(button->b21, 0);
                func_L03_004330B8(button->b21, 0);
            }
        }
        if (func_L05_003B2EF0(button) != 0) {
            func_L01_004450F0(button, 1, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(button) != 0) {
            *(vu0_q *)&button->pos = pvars->rest_pos;
            button->pos.z = button->pos.z - (button->f2c * 0.04f) / button->p24->f24;
            pvars->pressed = 1;
            pvars->target_colour = pvars->pressed_colour;
            func_003A52A0(0, 0, button);
            func_L01_00456230(button, 1);
            if (button->b21 != 0xFF) {
                if (button->bBC == 0) {
                    func_003A52A0(0, 0, button);
                }
                func_L01_00445BE0(button->b21, 1);
                func_L03_004330B8(button->b21, 1);
            }
        }
        if (pvars->stays_down == 0 && func_L05_003B2EF0(button) == 0) {
            func_L01_004450F0(button, 3, -1);
        }
        break;
    }
    /* In level 5 the color instead follows the state of a class 0x1618 moby in the button's
       group. */
    if (D_001D545C == 5 && button->b21 != 0xFF) {
        group_list = D_L05_0021DAE0[button->b21];
        do {
            member = (M_003B30B0 *)((u8 *)D_L05_001DFB9C + ((*(u16 *)group_list & 0x7FFF) << 8));
            if (member->id == 0x1618) {
                button_state = button->b20;
                if (button_state < 4) {
                    if (button_state != 0) {
                        member->h96 = 0;
                    }
                }
                if (member->b20 >= 2) {
                    pvars->target_colour = pvars->pressed_colour;
                } else {
                    pvars->target_colour = pvars->idle_colour;
                }
            }
        } while (*group_list++ >= 0);
    }
    if (pvars->target_colour == pvars->pressed_colour) {
        pvars->colour_blend = pvars->colour_blend + 0.03f;
        if (1.0f < pvars->colour_blend) {
            pvars->colour_blend = 1.0f;
        }
    } else {
        pvars->colour_blend = pvars->colour_blend - 0.03f;
        if (pvars->colour_blend < 0.0f) {
            pvars->colour_blend = 0.0f;
        }
    }
    colour = func_0038DBD8(pvars->idle_colour, pvars->pressed_colour, pvars->colour_blend);
    if (func_0038CAD0(&pvars->pulse_timer) != 0) {
        pvars->pulse_timer = 0x32;
    }
    t = func_0038D0B0((f32)pvars->pulse_timer * 6.2831855f / 50.0f) * 0.5f;
    t = t + 0.5f;
    {
        s32 x = func_L01_0040F598(colour, 0x80B0B0B0);
        button->r78 = func_0038DBD8(x, func_L01_0040F598(colour, 0x80505050), t);
    }
}
/* localdecomp:end func_L05_003B30B0 */
