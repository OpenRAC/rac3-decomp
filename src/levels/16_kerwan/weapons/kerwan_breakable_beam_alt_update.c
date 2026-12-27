#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "pvars/kerwan.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L16_003DE7E8 */
extern f32 kerwan_breakable_beam_alt_axis_x;
__asm__(".extern D_L16_001DF2D8, 4");
extern f32 kerwan_breakable_beam_alt_axis_y;
__asm__(".extern D_L16_001DF2DC, 4");
extern f32 kerwan_breakable_beam_alt_axis_z;
__asm__(".extern D_L16_001DF2E0, 4");
extern f32 kerwan_breakable_beam_alt_offset_x;
__asm__(".extern D_L16_001DF2E4, 4");
extern f32 kerwan_breakable_beam_alt_offset_y;
__asm__(".extern D_L16_001DF2E8, 4");
extern f32 kerwan_breakable_beam_alt_offset_z;
__asm__(".extern D_L16_001DF2EC, 4");
extern u32 level_current;
__asm__(".extern D_001D545C, 16");
extern s32 moby_state_entered(void *);
extern s32 damage_queue_get(void *, s32, s32);
extern void kerwan_breakable_debris(void *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void beam_burst_spawn(void *, void *, void *, s32, f32, f32, f32, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_remove(void *);

/* Picks the beam texture for the current level (0x10 or 0x401); leaves it unset on any other. */
static __inline__ void sound_003DE7E8(s32 *texture) {
    switch (level_current) {
    case 0x401:
        *texture = 0x6E;
        break;
    case 0x10:
        *texture = 0x6C;
        break;
    }
}

/* Another variant of the breakable beam object: when hit, throws debris, spawns the beam burst
   and then removes itself through state 1. */
void kerwan_breakable_beam_alt_update(struct Moby *moby) {
    struct KerwanBreakableBeamVars *pvars = moby->pvar;
    s32 texture;

    switch (moby->state) {
    case 0:
        if (moby_state_entered(moby) != 0) {
            pvars->unk_00 = 0;
        }
        if (damage_queue_get(moby, -1, 0) == 0) {
            break;
        }
        kerwan_breakable_debris(moby, 1.3f, 1.0f);
        {
        vu0_v4 axis = (vu0_v4){ kerwan_breakable_beam_alt_axis_x, kerwan_breakable_beam_alt_axis_y, kerwan_breakable_beam_alt_axis_z };
        vu0_v4 offset = (vu0_v4){ kerwan_breakable_beam_alt_offset_x, kerwan_breakable_beam_alt_offset_y, kerwan_breakable_beam_alt_offset_z };
        vec_set_length(&axis, &axis, 1.0f);
        sound_003DE7E8(&texture);
        beam_burst_spawn(&moby->position, &offset, &axis, texture, 5.0f, 0.0f, 35.0f, 0x8EF3F4);
        }
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L16_003DE7E8 */
