#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_05.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B30B0 */
typedef struct FloorButtonVars {
    s32 pressed;
    s32 pressed_colour;
    s32 idle_colour;
    s32 stays_down;
    vu0_q rest_pos;
    s32 f20;
    s32 pulse_timer;
    s32 target_colour;
    f32 colour_blend;
} FloorButtonVars;
typedef struct FloorButtonClass {
    u8 pad0[0x24];
    f32 f24;
} FloorButtonClass;
typedef struct FloorButtonMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    FloorButtonClass *p24;
    u8 pad28[4];
    f32 f2c;
    u8 b30;
    u8 pad31[3];
    u16 flags;
    u8 pad36[0x32];
    FloorButtonVars *p68;
    u8 pad6C[0xC];
    s32 r78;
    u8 pad7C[0x1A];
    u16 h96;
    u8 pad98[0x12];
    s16 id;
    u8 padAC[0x10];
    u8 bBC;
} FloorButtonMoby;

extern s32 level_current;
extern f32 coll_hit_height_daxx[];
extern FloorButtonMoby *moby_array;
extern s16 *moby_groups[];

extern s32 level_chunk_is_current_at(void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void alert_group_e81e0(s32, s32);
extern void moby_group_set_triggered(s32, s32);
extern s32 floor_button_is_pressed(void *);
extern void moby_play_sound(s32, s32, void *);
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick(void *);
extern f32 fast_sin(f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 color_modulate(s32, s32);

/* Update for a floor button: it rests until pressed, sinks, alerts its group while down, then
   rises again unless set to stay down. Its color pulses between the idle and pressed colors. */
void floor_button_update(FloorButtonMoby *button) {
    FloorButtonVars *pvars;
    vu0_v4 down_pos;
    vu0_v4 delta;
    f32 t;
    s32 colour;
    s16 *group_list;
    FloorButtonMoby *member;
    s32 button_state;

    if (level_chunk_is_current_at(&button->pos) == 0) {
        return;
    }
    pvars = button->p68;
    switch (button->b20) {
    case 0:
        *(vu0_q *)&delta = *(vu0_q *)&down_pos = *(vu0_q *)&button->pos;
        down_pos.z = down_pos.z - 1.0f;
        delta.z = delta.z + 1.0f;
        if (coll_line(&delta, &down_pos, 2, button, 0) != 0) {
            button->pos.z = coll_hit_height_daxx[0];
        }
        if (pvars->f20 != 0) {
            button->b30 = 0xFF;
        }
        button->pos.z = button->pos.z + (button->f2c * -0.36f) / button->p24->f24;
        pvars->rest_pos = *(vu0_q *)&button->pos;
        button->flags |= 0x10;
        moby_set_state(button, 4, -1);
        break;
    case 1:
        moby_set_triggered(button, 1);
        *(vu0_q *)&down_pos = pvars->rest_pos;
        down_pos.z = down_pos.z - (button->f2c * 0.04f) / button->p24->f24;
        if (1.0f < (f32)button->h96++ / 12.833333f) {
            t = 1.0f;
        } else {
            t = (f32)button->h96++ / 12.833333f;
        }
        vec_sub_ba(&delta, &down_pos, &pvars->rest_pos);
        vec_scale(&delta, &delta, t);
        vec_add_ab(&button->pos, &pvars->rest_pos, &delta);
        if (1.0f <= t) {
            moby_set_state(button, 2, -1);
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
        vec_scale(&delta, &delta, t);
        vec_add_ab(&button->pos, &pvars->rest_pos, &delta);
        if (t <= 0.0f) {
            moby_set_state(button, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(button) != 0) {
            pvars->target_colour = pvars->idle_colour;
            pvars->pressed = 0;
            *(vu0_q *)&button->pos = pvars->rest_pos;
            moby_set_triggered(button, 0);
            if (button->b21 != 0xFF) {
                alert_group_e81e0(button->b21, 0);
                moby_group_set_triggered(button->b21, 0);
            }
        }
        if (floor_button_is_pressed(button) != 0) {
            moby_set_state(button, 1, -1);
        }
        break;
    case 2:
        if (moby_state_entered(button) != 0) {
            *(vu0_q *)&button->pos = pvars->rest_pos;
            button->pos.z = button->pos.z - (button->f2c * 0.04f) / button->p24->f24;
            pvars->pressed = 1;
            pvars->target_colour = pvars->pressed_colour;
            moby_play_sound(0, 0, button);
            moby_set_triggered(button, 1);
            if (button->b21 != 0xFF) {
                if (button->bBC == 0) {
                    moby_play_sound(0, 0, button);
                }
                alert_group_e81e0(button->b21, 1);
                moby_group_set_triggered(button->b21, 1);
            }
        }
        if (pvars->stays_down == 0 && floor_button_is_pressed(button) == 0) {
            moby_set_state(button, 3, -1);
        }
        break;
    }
    /* In level 5 the color instead follows the state of a class 0x1618 moby in the button's
       group. */
    if (level_current == 5 && button->b21 != 0xFF) {
        group_list = moby_groups[button->b21];
        do {
            member = (FloorButtonMoby *)((u8 *)moby_array + ((*(u16 *)group_list & 0x7FFF) << 8));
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
    colour = colour_lerp(pvars->idle_colour, pvars->pressed_colour, pvars->colour_blend);
    if (timer_tick(&pvars->pulse_timer) != 0) {
        pvars->pulse_timer = 0x32;
    }
    t = fast_sin((f32)pvars->pulse_timer * 6.2831855f / 50.0f) * 0.5f;
    t = t + 0.5f;
    {
        s32 x = color_modulate(colour, 0x80B0B0B0);
        button->r78 = colour_lerp(x, color_modulate(colour, 0x80505050), t);
    }
}
/* localdecomp:end func_L05_003B30B0 */
