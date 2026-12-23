#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L23_00332920 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} TriggeredRiserMobyClass;
typedef struct {
    u8 pad0[0x30];
    u8 b30[0x40];
    vu0_q v70;
    union {
        vu0_q q;
        f32 f[4];
    } v80;
    s32 w90;
    s32 w94;
    s32 w98;
    s32 w9C;
    s32 wA0;
} S_00332920;
typedef struct {
    u8 pad0[0x10];
    vu0_q v10;
    u8 b20;
    u8 b21;
    u8 pad22[2];
    TriggeredRiserMobyClass *w24;
    u8 pad28[4];
    f32 f2C;
    u8 pad30[0x38];
    S_00332920 *p68;
    u8 pad6C[0x84];
    u8 bF0[1];
} TriggeredRiserMoby;

__asm__(".extern D_L23_001DCC74, 4");
__asm__(".extern D_L23_001DCC78, 4");
extern f32 triggered_riser_ground_offset;
extern f32 triggered_riser_extra_ground_offset;
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 sound_slots_base[];
extern s32 moby_is_triggered(void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void vec_scale(void *, void *, f32);
extern s32 timer_tick(void *);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update function of a triggered riser: it moves between its placed position and a lowered one
   near the ground, rising while its trigger is set and sinking otherwise, with a looping sound
   while it travels. Riders are carried by the movement. */
void triggered_riser_update(TriggeredRiserMoby *moby) {
    S_00332920 *pvars;
    vu0_q previous_pos[1];
    vu0_q delta[1];
    vu0_q *position;
    f32 ground_z;
    f32 fraction;

    position = &moby->v10;
    pvars = moby->p68;
    previous_pos[0] = *position;
    if (moby->b21 != 0xFF) {
        pvars->w98 = moby_is_triggered(moby);
    }
    switch (moby->b20) {
    case 0:
        pvars->w9C = -1;
        pvars->v70 = moby->v10;
        pvars->v80.q = moby->v10;
        ground_z = raycast_down_height_front(position, 0, 0, 0.5f);
        pvars->v80.f[2] = ground_z + triggered_riser_ground_offset * moby->f2C / moby->w24->f24;
        if (level_current == 0x17) {
            pvars->v80.f[2] = pvars->v80.f[2] + triggered_riser_extra_ground_offset;
        }
        pvars->w98 = pvars->w90;
        pvars->w94 = (s32)((f32)pvars->w94 * 50.0f);
        if (pvars->w98 != 0) {
            moby->v10 = pvars->v70;
            pvars->wA0 = pvars->w94;
        } else {
            moby->v10 = pvars->v80.q;
            pvars->wA0 = 0;
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->w98 != 0 && pvars->wA0 < pvars->w94) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->w98 == 0 && pvars->wA0 > 0) {
            moby_set_state(moby, 3, -1);
        }
        break;
    case 2: {
        s32 id = pvars->w9C;
        u8 *e;
        if (id == -1 || (e = sound_slots_base + (id << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
            pvars->w9C = moby_play_sound(0, 4, moby);
        }
        pvars->wA0 = pvars->wA0 + 1;
        fraction = (f32)pvars->wA0 / (f32)pvars->w94;
        vec_sub_ab(delta, &pvars->v70, &pvars->v80);
        vec_scale(delta, delta, fraction);
        vec_add_ba(&moby->v10, delta, &pvars->v80);
        if (pvars->w98 == 0) {
            moby_set_state(moby, 3, -1);
        } else if (pvars->wA0 >= pvars->w94) {
            s32 id2;
            u8 *e2;
            pvars->wA0 = pvars->w94;
            id2 = pvars->w9C;
            if (id2 != -1) {
                e2 = sound_slots_base + (id2 << 7);
                if (*(void **)(e2 + 0xDC) == moby && e2[0xD0] != 0) {
                    sound_stop(id2);
                }
            }
            pvars->w9C = -1;
            moby_play_sound(1, 0, moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 3: {
        s32 id = pvars->w9C;
        u8 *e;
        if (id == -1 || (e = sound_slots_base + (id << 7), *(void **)(e + 0xDC) != moby) || e[0xD0] == 0) {
            pvars->w9C = moby_play_sound(0, 4, moby);
        }
        timer_tick(&pvars->wA0);
        fraction = (f32)pvars->wA0 / (f32)pvars->w94;
        vec_sub_ab(delta, &pvars->v70, &pvars->v80);
        vec_scale(delta, delta, fraction);
        vec_add_ba(&moby->v10, delta, &pvars->v80);
        if (pvars->w98 != 0) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->wA0 <= 0) {
            s32 id2;
            u8 *e2;
            pvars->wA0 = 0;
            id2 = pvars->w9C;
            if (id2 != -1) {
                e2 = sound_slots_base + (id2 << 7);
                if (*(void **)(e2 + 0xDC) == moby && e2[0xD0] != 0) {
                    sound_stop(id2);
                }
            }
            pvars->w9C = -1;
            moby_play_sound(1, 0, moby);
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    }
    vec_sub_ba(delta, &moby->v10, previous_pos);
    moby_record_motion(pvars->b30, delta, moby->bF0, moby->bF0);
}
/* localdecomp:end func_L23_00332920 */
