#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_21.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L21_003A8CF0 */
extern s32 moby_state_entered(void *);
extern s32 rand_int_us(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range_us(f32, f32);
extern void moby_set_phase(u8 *, u8);
extern s32 rand_below_us(s32);
extern s32 timer_tick_us(void *);
extern void draw_callback_add(void *, void *);
extern void holo_screen_draw(void *);
extern s32 holo_screen_random_textures_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L21_001DE150, 4");
extern s32 D_L21_001D6694_003A8CF0;

typedef struct {
    s32 timer;
    s32 pad4;
    f32 scroll_speed;
    s32 count;
    s32 anim;
    f32 v_start;
    f32 v_end;
} HoloScreenVars;


/* Update of a display screen moby (probably a hologram): each state picks which texture is shown
   and how it scrolls, some flickering between pictures on a timer. */
void holo_screen_update_us(struct Moby *m) {
    u8 *a = (u8 *)m;
    HoloScreenVars *p = m->pvar;
    s32 r;

    switch (m->state) {
    case 0:
        if (moby_state_entered(a) != 0) {
            moby_set_state(a, rand_int_us(1, 5), -1);
            p->scroll_speed = rand_range_us(0.4f, 0.01f);
            p->timer = 0;
            moby_set_phase(a, 0);
            p->v_start = 0.0f;
            p->v_end = 1.0f;
            moby_state_entered(a);
        }
        break;
    case 1:
    case 2:
        if (moby_state_entered(a) != 0) {
            p->timer = rand_below_us(0x5A);
        }
        if (timer_tick_us(p) != 0) {
            p->anim = -6;
            p->v_end = 0.81f;
            p->v_start = 0.0f;
        }
        break;
    case 3:
    case 4:
        if (moby_state_entered(a) != 0) {
            p->timer = rand_below_us(0x5A);
        }
        if (timer_tick_us(p) != 0) {
            p->v_start = 0.0f;
            p->v_end = 1.0f;
            p->anim = (m->state == 3) ? 0x67 : 0x68;
        }
        break;
    case 5:
        if (moby_state_entered(a) != 0) {
            p->timer = rand_below_us(0x5A);
            moby_set_phase(a, 0);
        }
        if (m->class_byte == 0) {
            if (timer_tick_us(p) != 0) {
                p->v_start = 0.0f;
                p->v_end = 1.0f;
                p->anim = 0x69;
                p->timer = 0x96;
                p->count = 0;
                moby_set_phase(a, 1);
            }
        } else if (m->class_byte == 1) {
            if (timer_tick_us(p) != 0) {
                p->anim = 0x6A;
                p->timer = 10;
                moby_set_phase(a, 2);
            }
        } else if (m->class_byte == 2) {
            if (timer_tick_us(p) != 0) {
                p->anim = (p->anim == 0x69) ? 0x6A : 0x69;
                p->timer = 10;
                p->count++;
                if (p->count >= 11) {
                    p->anim = 0x6A;
                    p->timer = 0x12C;
                    moby_set_phase(a, 3);
                }
            }
        } else if (m->class_byte == 3) {
            if (timer_tick_us(p) != 0) {
                p->v_start = 0.0f;
                p->v_end = 0.81f;
                p->anim = -6;
                p->timer = 0x258;
                moby_set_phase(a, 4);
            }
        } else {
            if (timer_tick_us(p) != 0) {
                moby_set_state(a, 5, -1);
            }
        }
        break;
    case 6:
        if (moby_state_entered(a) != 0) {
            p->v_start = 0.0f;
            p->v_end = 1.0f;
        }
        do {
            r = rand_int_us(0x6B, 0x6D);
        } while (r == p->anim);
        p->v_start = rand_range_us(0.0f, 0.2f);
        p->v_end = rand_range_us(0.8f, 1.0f);
        p->anim = r;
        break;
    case 7:
        if (m->state_time == 0) {
            p->v_start = 0.0f;
            p->v_end = 1.0f;
            p->anim = holo_screen_random_textures_us[rand_below_us(7)];
            m->state_time = rand_below_us(0x28) + 0x28;
        }
        m->state_time -= 1;
        if (D_L21_001D6694_003A8CF0 == 0) {
            moby_set_state(a, 0, -1);
        }
        break;
    }
    if (m->in_view != 0) {
        draw_callback_add(holo_screen_draw, a);
    }
}
/* localdecomp:end func_L21_003A8CF0 */
