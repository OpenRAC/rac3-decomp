#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L21_003AA740 */
extern s32 moby_state_entered(void *);
extern s32 rand_int(s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_set_phase(u8 *, u8);
extern s32 rand_below(s32);
extern s32 timer_tick(void *);
extern void draw_callback_add(void *, void *);
extern void holo_screen_draw(void *);
extern s32 holo_screen_random_textures[] __attribute__((section(".sdata")));
__asm__(".extern D_L21_001DE120, 4");
extern s32 D_L21_001D6694;

typedef struct {
    s32 timer;
    s32 pad4;
    f32 scroll_speed;
    s32 count;
    s32 texture_id;
    f32 v_start;
    f32 v_end;
} HoloScreenVars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x31 - 0x21];
    u8 b31;
    u8 pad32[0x68 - 0x32];
    HoloScreenVars *pvars;
    u8 pad6C[0x96 - 0x6C];
    u16 state_frames;
    u8 pad98[0xBC - 0x98];
    u8 phase;
} HoloScreenMoby;

/* Update of a display screen moby (probably a hologram): each state picks which texture is shown
   and how it scrolls, some flickering between pictures on a timer. Queues the screen's draw
   callback when the moby byte +0x31 is set. */
void holo_screen_update(HoloScreenMoby *moby) {
    u8 *moby_bytes = (u8 *)moby;
    HoloScreenVars *pvars = moby->pvars;
    s32 texture_id;

    switch (moby->state) {
    case 0:
        if (moby_state_entered(moby_bytes) != 0) {
            moby_set_state(moby_bytes, rand_int(1, 5), -1);
            pvars->scroll_speed = rand_range(0.4f, 0.01f);
            pvars->timer = 0;
            moby_set_phase(moby_bytes, 0);
            pvars->v_start = 0.0f;
            pvars->v_end = 1.0f;
            moby_state_entered(moby_bytes);
        }
        break;
    case 1:
    case 2:
        if (moby_state_entered(moby_bytes) != 0) {
            pvars->timer = (rand_below(0x5A) * 5 + 2) / 6;
        }
        if (timer_tick(pvars) != 0) {
            pvars->texture_id = -6;
            pvars->v_end = 0.81f;
            pvars->v_start = 0.0f;
        }
        break;
    case 3:
    case 4:
        if (moby_state_entered(moby_bytes) != 0) {
            pvars->timer = (rand_below(0x5A) * 5 + 2) / 6;
        }
        if (timer_tick(pvars) != 0) {
            pvars->v_start = 0.0f;
            pvars->v_end = 1.0f;
            pvars->texture_id = (moby->state == 3) ? 0x67 : 0x68;
        }
        break;
    case 5:
        if (moby_state_entered(moby_bytes) != 0) {
            pvars->timer = (rand_below(0x5A) * 5 + 2) / 6;
            moby_set_phase(moby_bytes, 0);
        }
        if (moby->phase == 0) {
            if (timer_tick(pvars) != 0) {
                pvars->v_start = 0.0f;
                pvars->v_end = 1.0f;
                pvars->texture_id = 0x69;
                pvars->timer = 0x7D;
                pvars->count = 0;
                moby_set_phase(moby_bytes, 1);
            }
        } else if (moby->phase == 1) {
            if (timer_tick(pvars) != 0) {
                pvars->texture_id = 0x6A;
                pvars->timer = 8;
                moby_set_phase(moby_bytes, 2);
            }
        } else if (moby->phase == 2) {
            if (timer_tick(pvars) != 0) {
                pvars->texture_id = (pvars->texture_id == 0x69) ? 0x6A : 0x69;
                pvars->timer = 8;
                pvars->count++;
                if (pvars->count >= 11) {
                    pvars->texture_id = 0x6A;
                    pvars->timer = 0xFA;
                    moby_set_phase(moby_bytes, 3);
                }
            }
        } else if (moby->phase == 3) {
            if (timer_tick(pvars) != 0) {
                pvars->v_start = 0.0f;
                pvars->v_end = 0.81f;
                pvars->texture_id = -6;
                pvars->timer = 0x1F4;
                moby_set_phase(moby_bytes, 4);
            }
        } else {
            if (timer_tick(pvars) != 0) {
                moby_set_state(moby_bytes, 5, -1);
            }
        }
        break;
    case 6:
        if (moby_state_entered(moby_bytes) != 0) {
            pvars->v_start = 0.0f;
            pvars->v_end = 1.0f;
        }
        do {
            texture_id = rand_int(0x6B, 0x6D);
        } while (texture_id == pvars->texture_id);
        pvars->v_start = rand_range(0.0f, 0.2f);
        pvars->v_end = rand_range(0.8f, 1.0f);
        pvars->texture_id = texture_id;
        break;
    case 7:
        if (moby->state_frames == 0) {
            pvars->v_start = 0.0f;
            pvars->v_end = 1.0f;
            pvars->texture_id = holo_screen_random_textures[rand_below(7)];
            moby->state_frames = ((rand_below(0x28) + 0x28) * 5 + 2) / 6;
        }
        moby->state_frames -= 1;
        if (D_L21_001D6694 == 0) {
            moby_set_state(moby_bytes, 0, -1);
        }
        break;
    }
    if (moby->b31 != 0) {
        /* The draw callback reads the texture and scroll settings from the same pvars. */
        draw_callback_add(holo_screen_draw, moby_bytes);
    }
}
/* localdecomp:end func_L21_003AA740 */
