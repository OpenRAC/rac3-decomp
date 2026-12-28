#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/ui_types.h"

/* localdecomp:start func_L05_003B1190 */
typedef struct FloorButtonVars {
    s32 pressed;
    s32 pressed_colour;
    s32 idle_colour;
    s32 stays_down;
    vu0_q rest_pos;
    s32 unk_20;
    s32 pulse_timer;
    s32 target_colour;
    f32 f2c;
} FloorButtonVars;

extern s32 level_current_us;
extern f32 coll_hit_height_daxx_us[];
extern struct Moby *moby_array_base_daxx_us;
extern s16 *moby_groups_daxx_us[];

extern s32 level_chunk_is_current_at(void *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void moby_set_triggered(void *, s32);
extern void alert_group_e81e0(s32, s32);
extern void moby_group_set_triggered(s32, s32);
extern s32 func_L05_003B0FD0_003B1190(void *);
extern void moby_play_sound_us(s32, s32, void *);
extern void vec_scale_us(void *, void *, f32);
extern s32 timer_tick_us(void *);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 color_modulate(s32, s32);

/* Update for a floor button: it rests until pressed, sinks, alerts its group while down, then
   rises again unless set to stay down. Its color pulses between the idle and pressed colors. */
void floor_button_update_us(struct Moby *m) {
    FloorButtonVars *p;
    vu0_v4 a;
    vu0_v4 b;
    f32 f20;
    s32 c;
    s16 *l;
    struct Moby *o;
    s32 st;

    if (level_chunk_is_current_at(&m->position) == 0) {
        return;
    }
    p = m->pvar;
    switch (m->state) {
    case 0:
        *(vu0_q *)&b = *(vu0_q *)&a = *(vu0_q *)&m->position;
        a.z = a.z - 1.0f;
        b.z = b.z + 1.0f;
        if (coll_line_us(&b, &a, 2, m, 0) != 0) {
            m->position.z = coll_hit_height_daxx_us[0];
        }
        if (p->unk_20 != 0) {
            m->update_dist = 0xFF;
        }
        m->position.z = m->position.z + (m->scale * -0.36f) / ((FloorButtonClass *)m->pclass)->unk_24;
        p->rest_pos = *(vu0_q *)&m->position;
        m->mode_flags |= 0x10;
        moby_set_state(m, 4, -1);
        break;
    case 1:
        moby_set_triggered(m, 1);
        *(vu0_q *)&a = p->rest_pos;
        a.z = a.z - (m->scale * 0.04f) / ((FloorButtonClass *)m->pclass)->unk_24;
        f20 = 1.0f < (f32)m->state_time++ / 15.0f ? 1.0f : (f32)m->state_time++ / 15.0f;
        vec_sub_ba(&b, &a, &p->rest_pos);
        vec_scale_us(&b, &b, f20);
        vec_add_ab(&m->position, &p->rest_pos, &b);
        if (1.0f <= f20) {
            moby_set_state(m, 2, -1);
        }
        break;
    case 3:
        *(vu0_q *)&a = p->rest_pos;
        a.z = a.z - (m->scale * 0.04f) / ((FloorButtonClass *)m->pclass)->unk_24;
        f20 = 1.0f - (1.0f < (f32)m->state_time++ / 15.0f ? 1.0f : (f32)m->state_time++ / 15.0f);
        vec_sub_ba(&b, &a, &p->rest_pos);
        vec_scale_us(&b, &b, f20);
        vec_add_ab(&m->position, &p->rest_pos, &b);
        if (f20 <= 0.0f) {
            moby_set_state(m, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(m) != 0) {
            p->target_colour = p->idle_colour;
            p->pressed = 0;
            *(vu0_q *)&m->position = p->rest_pos;
            moby_set_triggered(m, 0);
            if (m->group != 0xFF) {
                alert_group_e81e0(m->group, 0);
                moby_group_set_triggered(m->group, 0);
            }
        }
        if (func_L05_003B0FD0_003B1190(m) != 0) {
            moby_set_state(m, 1, -1);
        }
        break;
    case 2:
        if (moby_state_entered(m) != 0) {
            *(vu0_q *)&m->position = p->rest_pos;
            m->position.z = m->position.z - (m->scale * 0.04f) / ((FloorButtonClass *)m->pclass)->unk_24;
            p->pressed = 1;
            p->target_colour = p->pressed_colour;
            moby_play_sound_us(0, 0, m);
            moby_set_triggered(m, 1);
            if (m->group != 0xFF) {
                if (m->class_byte == 0) {
                    moby_play_sound_us(0, 0, m);
                }
                alert_group_e81e0(m->group, 1);
                moby_group_set_triggered(m->group, 1);
            }
        }
        if (p->stays_down == 0 && func_L05_003B0FD0_003B1190(m) == 0) {
            moby_set_state(m, 3, -1);
        }
        break;
    }
    if (level_current_us == 5 && m->group != 0xFF) {
        l = moby_groups_daxx_us[m->group];
        do {
            o = (struct Moby *)((u8 *)moby_array_base_daxx_us + ((*(u16 *)l & 0x7FFF) << 8));
            if (o->oclass == 0x1618) {
                st = m->state;
                if (st < 4) {
                    if (st != 0) {
                        o->state_time = 0;
                    }
                }
                if (o->state >= 2) {
                    p->target_colour = p->pressed_colour;
                } else {
                    p->target_colour = p->idle_colour;
                }
            }
        } while (*l++ >= 0);
    }
    if (p->target_colour == p->pressed_colour) {
        p->f2c = p->f2c + 0.03f;
        if (1.0f < p->f2c) {
            p->f2c = 1.0f;
        }
    } else {
        p->f2c = p->f2c - 0.03f;
        if (p->f2c < 0.0f) {
            p->f2c = 0.0f;
        }
    }
    c = colour_lerp_us(p->idle_colour, p->pressed_colour, p->f2c);
    if (timer_tick_us(&p->pulse_timer) != 0) {
        p->pulse_timer = 0x3c;
    }
    f20 = fast_sin_us(BY_VERSION((f32)p->pulse_timer * DEG_TO_RAD(360.0f) / 60.0f, (f32)p->pulse_timer * DEG_TO_RAD(360.0f) / 60.0f,
                                  (f32)p->pulse_timer * DEG_TO_RAD(6.0f))) * 0.5f;
    f20 = f20 + 0.5f;
    {
        s32 x = color_modulate(c, 0x80B0B0B0);
        m->glow_color = colour_lerp_us(x, color_modulate(c, 0x80505050), f20);
    }
}
/* localdecomp:end func_L05_003B1190 */
