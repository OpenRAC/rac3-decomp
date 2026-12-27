#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"

/*
 * NTSC-U version of `charge_orb_spawn_smoke_ring`. Constants changed from PAL to NTSC-U: 0.02 ->
 * 0.0166667.
 */
#include "vu0.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_0033EA68 */


extern vu0_v4 D_L01_001E2A40_0033EA68[];
extern u8 *particle_spawn_smoke_us(f32, f32, f32, f32, void *, s32, void *, u32, s32);
extern f32 charge_orb_smoke_radius_us;
extern s32 charge_orb_ring_puff_count_us;
extern u16 charge_orb_ring_puff_frames_us;
extern f32 charge_orb_ring_puff_speed_us;
extern f32 charge_orb_ring_puff_size_us;
extern s32 charge_orb_ring_puff_color_us;
extern u8 charge_orb_ring_puff_alpha_us;
extern f32 charge_orb_ring_puff_grow_max_us;
__asm__(".extern D_L01_001DD0A8, 4");
__asm__(".extern D_L01_001DD0B8, 4");
__asm__(".extern D_L01_001DD0BC, 2");
__asm__(".extern D_L01_001DD0C0, 4");
__asm__(".extern D_L01_001DD0C4, 4");
__asm__(".extern D_L01_001DD0C8, 4");
__asm__(".extern D_L01_001DD0CC, 1");
__asm__(".extern D_L01_001DD0D0, 4");
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern s32 rand_below_us(s32);

/* Spawns a ring of smoke particles around the moby, in the plane facing the camera, all moving
   outward. */
void charge_orb_spawn_smoke_ring_us(u8 *self) {
    f32 axis[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    f32 rot[4] __attribute__((aligned(16)));
    f32 vel[4] __attribute__((aligned(16)));
    f32 step;
    s32 i;
    s32 r;
    s32 s;
    u32 fl;
    Part *p;
    Inner *in;

    *(vu0_q *)axis = 0;
    axis[2] = charge_orb_smoke_radius_us;
    vec_sub_ab(dir, D_L01_001E2A40_0033EA68, self + 0x10);
    step = 6.2831855f / (f32)charge_orb_ring_puff_count_us;
    for (i = 0; i < charge_orb_ring_puff_count_us; i++) {
        vec_rotate_axis_us(rot, axis, dir, (f32)i * step);
        vec_set_length_us(vel, rot, charge_orb_ring_puff_speed_us * 0.0166666675f);
        r = rand_below_us(0x10);
        s = rand_below_us(2);
        fl = charge_orb_ring_puff_color_us;
        p = (Part *)particle_spawn_smoke_us(0.5f, 1.0f, charge_orb_ring_puff_grow_max_us, charge_orb_ring_puff_size_us * 210000.0f, self + 0x10, s == 0 ? r : -r, vel, fl, 0);
        if (p != 0) {
            in = &p->particle_vars;
            p->unk_0A = charge_orb_ring_puff_frames_us;
            in->unk_04 = 2;
            in->unk_0A = charge_orb_ring_puff_alpha_us;
            in->unk_0B = p->unk_0A;
        }
    }
}
/* localdecomp:end func_L01_0033EA68 */
