#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L16_003DDA20 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V_003DDA20;

extern s32 moby_state_entered(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void kerwan_breakable_debris(void *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void beam_burst_spawn(void *, void *, void *, s32, f32, f32, f32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern f32 kerwan_breakable_beam_small_axis_x;
__asm__(".extern D_L16_001DF2B4, 4");
extern f32 kerwan_breakable_beam_small_axis_y;
__asm__(".extern D_L16_001DF2B8, 4");
extern f32 kerwan_breakable_beam_small_axis_z;
__asm__(".extern D_L16_001DF2BC, 4");
extern f32 kerwan_breakable_beam_small_offset_x;
__asm__(".extern D_L16_001DF2C0, 4");
extern f32 kerwan_breakable_beam_small_offset_y;
__asm__(".extern D_L16_001DF2C4, 4");
extern f32 kerwan_breakable_beam_small_offset_z;
__asm__(".extern D_L16_001DF2C8, 4");

/* A smaller variant of the breakable beam object: when hit, throws debris, spawns the beam burst
   with shorter beams and then removes itself through state 1. */
void kerwan_breakable_beam_small_update(u8 *moby) {
    s32 *pvars = *(s32 **)(moby + 0x68);

    switch (moby[0x20]) {
    case 0:
        if (moby_state_entered(moby) != 0) {
            *pvars = 0;
        }
        if (damage_queue_get(moby, -1, 0) != 0) {
            s32 texture;

            kerwan_breakable_debris(moby, 1.0f, 1.0f);
            {
                V_003DDA20 axis = { kerwan_breakable_beam_small_axis_x, kerwan_breakable_beam_small_axis_y, kerwan_breakable_beam_small_axis_z };
                V_003DDA20 offset = { kerwan_breakable_beam_small_offset_x, kerwan_breakable_beam_small_offset_y, kerwan_breakable_beam_small_offset_z };

                vec_set_length(&axis, &axis, 1.0f);
                switch (level_current) {
                case 0x10:
                    texture = 0x6C;
                    break;
                case 0x401:
                    texture = 0x6E;
                    break;
                }
                beam_burst_spawn(moby + 0x10, &offset, &axis, texture, 3.0f, 0.0f, 26.0f, 0x8EF3F4);
            }
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L16_003DDA20 */
