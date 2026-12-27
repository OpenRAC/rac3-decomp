#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_19.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `breakable_container_update`: velocity.z 0.05 where PAL has 0.06, the
 * D_L19_001DC5xx data 0x40 higher.
 */
/* localdecomp:start func_L19_0030CDE8 */

extern s32 moby_array_end_thran_us[] __attribute__((section(".sdata")));
extern s32 frame_counter_thran_us[] __attribute__((section(".sdata")));
extern s32 breakable_container_glow_colour_high_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L19_001DC608_0030CDE8, 4");
extern s32 D_L19_001DC608_0030CDE8;
__asm__(".extern D_L19_001DC610_0030CDE8, 2");
extern u16 D_L19_001DC610_0030CDE8;
__asm__(".extern D_L19_001DC614, 2");
extern u16 breakable_container_broken_bangle_mask_us;
__asm__(".extern D_L19_001DC618, 4");
extern s32 D_L19_001DC618;
__asm__(".extern D_L19_001DC61C, 4");
extern f32 D_L19_001DC61C;
__asm__(".extern D_L19_001DC620, 4");
extern f32 D_L19_001DC620;
__asm__(".extern D_L19_001DC624, 4");
extern f32 D_L19_001DC624;
__asm__(".extern D_L19_001DC628, 4");
extern f32 D_L19_001DC628;
extern u8 zero_vector_thran_us[] __attribute__((section(".sdata")));

void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
void breakable_container_draw(void *);
extern f32 fast_sin_us(f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 damage_queue_get(void *, s32, s32);
extern void glint_pieces_spawn_us(void *, void *, s32, s32, void *, f32, f32, f32, f32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_set_triggered(void *, s32);

/* Update of a breakable container (the one Gadgebots appear from, probably). While on screen it
   draws itself as glass and pulses its glow; when damaged it shatters into pieces, plays its
   sound and is marked as triggered and hidden. */
void breakable_container_update_us(struct Moby *object) {
    vu0_v4 offset, velocity;

    switch (object->state) {
    case 0:
        if ((s32)object < moby_array_end_thran_us[0]) {
            object->ray_coll = 15;
            moby_set_state(object, 3, -1);
        } else {
            object->bangles = D_L19_001DC610_0030CDE8;
            moby_set_state(object, 1, -1);
        }
        break;
    case 1:
        if (object->in_view) {
            draw_callback2_add(breakable_container_draw, object);
            object->glow_color = colour_lerp_us(D_L19_001DC608_0030CDE8, breakable_container_glow_colour_high_us[0],
                (fast_sin_us((f32)(frame_counter_thran_us[0] % 150) / 150.0f * 6.28318f - 3.14159f) + 1.0f) * 0.5f);
        }
        if (damage_queue_get(object, 0x10000, 0)) {
            *(vu0_q *)&offset = 0;
            *(vu0_q *)&velocity = 0;
            offset.z = 0.5f;
            velocity.z = 0.050000004f;
            vec_add_ba(&offset, &offset, &object->position);
            glint_pieces_spawn_us(object, &offset, 5, 1, &velocity, 0.333f, 3.0f, 0.5f, 1.0f, 0x504040C0, 0, 180);
            crate_debris_spawn_us(object, D_L19_001DC618, zero_vector_thran_us, 255, 180, 0, 0, 35, 0, 3,
                D_L19_001DC61C, D_L19_001DC620, D_L19_001DC624, D_L19_001DC628, -1.0f, -1.0f, 1.0f, 1.0f);
            moby_play_sound_us(0, 0, object);
            object->bangles = breakable_container_broken_bangle_mask_us;
            moby_set_triggered(object, 1);
            object->ray_coll = 15;
            object->mode_flags |= 2;
            moby_set_state(object, 2, -1);
        }
        break;
    }
}
/* localdecomp:end func_L19_0030CDE8 */
