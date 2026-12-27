#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/shared_render_records.h"
#include "common.h"

/* localdecomp:start func_L01_0033E828 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_0033E828;
extern u8 D_L01_001D66B0_0033E828[8];
__asm__(".extern D_L01_001D66B0_0033E828, 16");
extern f32 charge_orb_gather_smoke_size_us;
extern s32 charge_orb_gather_smoke_color_us;
extern s32 charge_orb_gather_smoke_frames_us;
extern f32 charge_orb_smoke_radius_us;
extern f32 charge_orb_still_smoke_size_us;
extern u32 charge_orb_still_smoke_color_us;
extern u32 charge_orb_still_smoke_alpha_us;
__asm__(".extern D_L01_001DD09C, 4");
__asm__(".extern D_L01_001DD0A0, 4");
__asm__(".extern D_L01_001DD0A4, 4");
__asm__(".extern D_L01_001DD0A8, 4");
__asm__(".extern D_L01_001DD0AC, 4");
__asm__(".extern D_L01_001DD0B0, 4");
__asm__(".extern D_L01_001DD0B4, 4");
extern f32 rand_angle_us(void);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern s32 rand_below_us(s32);
extern void vec_set_length_us(void *, void *, f32);
extern u8 *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);

/* Spawns a smoke particle at a random point on a camera-facing circle around the moby, moving
   inward, and one time in three a second still particle just behind the moby from the camera. */
void charge_orb_spawn_gather_smoke_us(u8 *m) {
    vu0_v4 axis;
    vu0_v4 delta;
    vu0_v4 rotated;
    vu0_v4 at;
    vu0_v4 velocity;
    s32 spin;
    s32 life;
    struct ChargeOrbSpawnGatherSmokeRecord *p;
    struct ChargeOrbSpawnStillVars *q;
    struct ChargeOrbSpawnStillVars *q2;

    *(vu0_q *)&axis = 0;
    axis.z = charge_orb_smoke_radius_us;
    vec_sub_ab(&delta, &D_L01_001E2A40_0033E828, m + 0x10);
    vec_rotate_axis_us(&rotated, &axis, &delta, rand_angle_us());
    vec_add_ba(&at, m + 0x10, &rotated);
    spin = rand_below_us(16);
    if (rand_below_us(2)) {
        spin = -spin;
    }
    life = charge_orb_gather_smoke_frames_us;
    vec_set_length_us(&velocity, &rotated, -(charge_orb_smoke_radius_us / (f32)life));
    p = particle_spawn_smoke_us(&at, 0.5f, 1.0f, 0.99f, charge_orb_gather_smoke_size_us * 210000.0f, spin, &velocity, charge_orb_gather_smoke_color_us, 0);
    if (p != 0) {
        p->life = life;
        q2 = (u8 *)p + 0x20;
        q2->unk_04 = 3;
        q2->unk_0A = 0x7F;
        q2->life = p->life;
    }
    if (rand_below_us(3) == 0) {
        vec_set_length_us(&delta, &delta, -0.5f);
        vec_add_ab(&at, m + 0x10, &delta);
        p = particle_spawn_smoke_us(&at, 0.1f, 1.0f, 0.8f, charge_orb_still_smoke_size_us * 210000.0f, spin, D_L01_001D66B0_0033E828, (charge_orb_still_smoke_color_us & 0xFFFFFF) | (charge_orb_still_smoke_alpha_us << 24), 0);
        if (p != 0) {
            p->life = 60;
            p->unk_03 = 0x44;
            q = (u8 *)p + 0x20;
            q->unk_04 = 3;
            q->unk_0A = charge_orb_still_smoke_alpha_us;
            q->life = p->life;
        }
    }
}
/* localdecomp:end func_L01_0033E828 */
