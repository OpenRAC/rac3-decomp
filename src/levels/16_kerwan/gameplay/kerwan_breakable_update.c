#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L16_003DD528 */
extern u8 zero_vector[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_remove(void *);

/* When a hit arrives, plays the moby's sound, throws debris and four bursts of glint pieces from
   around it, and removes it. */
void kerwan_breakable_update(void *moby_ptr) {
    u8 *moby = moby_ptr;
    vu0_v4 up_offset;
    vu0_v4 point;
    s32 i;

    if (damage_queue_get(moby, -1, 0) == 0) {
        return;
    }
    moby_play_sound(0, 0, moby);
    func_L01_00451FE0(moby, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
    for (i = 0; i < 4; i++) {
        vec_scale(&point, moby + 0xC0, rand_range(-1.0f, 1.0f) * 3.0f);
        vec_scale(&up_offset, moby + 0xE0, rand_range(-1.5f, 0.5f) * 3.0f);
        vec_add_ab(&point, &point, &up_offset);
        vec_add_ab(&point, &point, moby + 0x10);
        glint_pieces_spawn(moby, &point, 2.0f, 10, 1, zero_vector, 3.0f, 2.75f, 4.25f, 0x50D0E238, 0, 0xB4);
    }
    moby_remove(moby);
}
/* localdecomp:end func_L16_003DD528 */

/* localdecomp:start func_L16_003DD6E8 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V_003DD6E8;

extern s32 moby_state_entered(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void kerwan_breakable_debris(void *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void beam_burst_spawn(void *, void *, void *, s32, f32, f32, f32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern f32 kerwan_breakable_beam_axis_x;
__asm__(".extern D_L16_001DF298, 4");
extern f32 kerwan_breakable_beam_axis_y;
__asm__(".extern D_L16_001DF29C, 4");
extern f32 kerwan_breakable_beam_axis_z;
__asm__(".extern D_L16_001DF2A0, 4");
extern f32 kerwan_breakable_beam_offset_x;
__asm__(".extern D_L16_001DF2A4, 4");
extern f32 kerwan_breakable_beam_offset_y;
__asm__(".extern D_L16_001DF2A8, 4");
extern f32 kerwan_breakable_beam_offset_z;
__asm__(".extern D_L16_001DF2AC, 4");

/* Update of a breakable object: when hit, throws debris, spawns a burst of light beams tinted
   0x8EF3F4 with a texture that depends on the level, and switches to state 1, which removes it. */
void kerwan_breakable_beam_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        if (moby_state_entered(moby) != 0) {
            *pvars = 0;
        }
        if (damage_queue_get(moby, -1, 0) != 0) {
            s32 texture;

            kerwan_breakable_debris(moby, 1.3f, 1.0f);
            {
                V_003DD6E8 axis = { kerwan_breakable_beam_axis_x, kerwan_breakable_beam_axis_y, kerwan_breakable_beam_axis_z };
                V_003DD6E8 offset = { kerwan_breakable_beam_offset_x, kerwan_breakable_beam_offset_y, kerwan_breakable_beam_offset_z };

                vec_set_length(&axis, &axis, 1.0f);
                switch (level_current) {
                case 0x10:
                    texture = 0x6C;
                    break;
                case 0x401:
                    texture = 0x6E;
                    break;
                }
                beam_burst_spawn(moby + 0x10, &offset, &axis, texture, 5.0f, 0.0f, 35.0f, 0x8EF3F4);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L16_003DD6E8 */

/* localdecomp:start func_L16_003DD860 */
extern void moby_play_sound(s32, s32, void *);
extern f32 rand_range(f32, f32);
extern void vec_scale(void *, void *, f32);
extern s32 rand_below(s32);
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void kerwan_breakable_flutter_pieces_throw(void *, void *, s32, s32, s32, s32, s32, f32, f32);
extern u8 zero_vector[8];
__asm__(".extern D_L16_001D66B0, 16");
extern s32 kerwan_breakable_debris_count;
__asm__(".extern D_L16_001DF2B0, 4");

/* Plays the moby's sound and throws a level-tuned number of debris pieces from random points
   around it, spread sideways and forward by the two factors. */
void kerwan_breakable_debris(void *moby_ptr, f32 side_spread, f32 forward_spread) {
    u8 *moby = moby_ptr;
    vu0_v4 tmp;
    vu0_v4 point;
    vu0_q qc;
    s32 i;
    moby_play_sound(0, 0, moby);
    side_spread = side_spread * 8.0f;
    forward_spread = forward_spread * 4.0f;
    for (i = 0; i < kerwan_breakable_debris_count; i++) {
        vec_scale(&point, moby + 0xD0, rand_range(-side_spread, side_spread));
        vec_scale(&tmp, moby + 0xC0, rand_range(-forward_spread, forward_spread));
        vec_add_ab(&point, &point, &tmp);
        vec_scale(&tmp, moby + 0xE0, rand_range(0.0f, 1.0f) * 4.0f);
        vec_add_ab(&point, &point, &tmp);
        __asm__("lqc2 %0, %1" : "=j"(qc) : "m"(*(vu0_v4 *)(moby + 0x10)));
        {
            vu0_q qa, qr;
            __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(point));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qc));
            __asm__("sqc2 %1, %0" : "=m"(point) : "j"(qr));
        }
        if (rand_below(2) == 0) {
            glint_pieces_spawn(moby, &point, 2.0f, 5, 1, zero_vector, 3.0f, 2.75f, 4.25f, 0x5060D6FF, 0, 0xB4);
        }
        kerwan_breakable_flutter_pieces_throw(moby, &point, 0x50, 0x51, 0xA, 0, 2, 1.5f, 4.0f);
    }
}
/* localdecomp:end func_L16_003DD860 */
