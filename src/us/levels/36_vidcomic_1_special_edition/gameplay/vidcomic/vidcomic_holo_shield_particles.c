#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_36.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_1_special_edition.h"
#include "structs/moby.h"
#include "structs/vidcomic_1_special_edition_records.h"

#include "vu0.h"
extern f32 vec_length_us(void *);
extern f32 angle_add_us(f32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void vidcomic_holo_shield_particles_us(struct Moby *, vu0_v4 *, vu0_v4 *);
extern f32 rand_range_us(f32, f32);
#include "vu0.h"

/* localdecomp:start func_L36_0037B780 */
#include "vu0.h"
__asm__(".extern D_L36_001DE210, 4");
__asm__(".extern D_L36_001DE214, 4");
__asm__(".extern D_L36_001DE220, 4");
extern vu0_v4 hero_gravity_down_us;
__asm__(".extern D_L36_001DE1E0_0037B780, 4");
extern vu0_v4 D_L36_001DE1E0_0037B780[] __attribute__((section(".sdata")));
extern f32 vidcomic_holo_shield_sprite_radius_us;
extern f32 vidcomic_holo_shield_sprite_drift_speed_us;
extern f32 vidcomic_holo_shield_sprite_spin_x_us;
extern f32 vidcomic_holo_shield_sprite_spin_y_us;
extern f32 vidcomic_holo_shield_sprite_spin_z_us;
extern f32 D_L36_001E1BE0_0037B780[] __attribute__((section(".sdata")));
extern u8 *D_L36_0021F4D8_0037B780[];
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 rand_range_signed_us(f32, f32);
extern s32 rand_below_us(s32);
extern s32 rand_int_us(s32, s32);
extern s32 random_next_us(void);
extern void vec_jitter_us(void *, f32);
extern struct VidcomicHoloShieldParticle *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern struct VidcomicHoloShieldParticle *particle_spawn_fire_puff_us(void *, void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern struct VidcomicHoloShieldParticle *particle_spawn_sprite_us(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
/* Emits the flying Holo Shield's particles: embers every 0.1 units between its old and new
   positions, an occasional fire puff in its first 60 frames, and three sprites on a turning
   triangle around it. */
void vidcomic_holo_shield_particles_us(struct Moby *a0, vu0_v4 *a1, vu0_v4 *a2) {
    vu0_v4 from;
    vu0_v4 to;
    vu0_v4 vel;
    vu0_v4 pos;
    vu0_v4 step;
    vu0_v4 d;
    vu0_v4 m[3];
    vu0_v4 q;
    struct VidcomicHoloShieldVars *s;
    f32 len;
    s32 n;
    s32 i;
    s32 k = 0;

    from = *a1;
    s = a0->pvar;
    to = *a2;
    len = vec_length_us(s);
    pos = to;
    vec_sub_ab(&step, &from, &to);
    n = len / 0.1f;
    vec_set_length_us(&step, &step, len / (f32)n);
    for (i = 0; i < n; i++) {
        s32 spin = (s32)rand_range_signed_us(1.0f, 3.0f);
        s32 life;
        s32 alpha;
        s32 rgb;
        struct VidcomicHoloShieldParticle *p;
        f32 r = rand_range_us(0.1f, 0.2f);
        vec_scale_us(&vel, &hero_gravity_down_us, -(r * 0.016666668f));
        life = rand_int_us(3, 6);
        if (random_next_us() & 2) {
            alpha = 0x40;
            rgb = 0x407FFF;
        } else {
            alpha = 0x60;
            rgb = 0x4040FF;
        }
        p = particle_spawn_ember_us(&pos, &vel, life, alpha, rgb, spin, 63000.004f, 10000.0f, 1.0f, 0.0f, 0.0f);
        vec_add_ab(&pos, &pos, &step);
        if (p != 0) {
            p->unk_02 = *D_L36_0021F4D8_0037B780[0x5C / 4];
            p->unk_03 = (alpha == 0x40) ? 0x48 : 0x44;
        }
    }
    if (s->counter < 0x3c && rand_below_us(2)) {
        s32 c;
        struct VidcomicHoloShieldParticle *p;
        vec_scale_us(&d, s, -0.033333335f);
        c = 0x7F80DFFF;
        vec_jitter_us(&d, 0.10000001f);
        d.z += 0.050000004f;
        if (rand_below_us(2)) {
            c = 0x7F407FFF;
        }
        p = particle_spawn_fire_puff_us(&a0->position, &d, c, 0xFF, rand_int_us(10, 0x14), 0, -1, -1, 0, 94500.0f);
        if (p != 0) {
            p->unk_2C = 0.0016666667f;
            p->unk_02 = *D_L36_0021F4D8_0037B780[0xD4 / 4];
        }
    }
    D_L36_001E1BE0_0037B780[0] = angle_add_us(D_L36_001E1BE0_0037B780[0], vidcomic_holo_shield_sprite_spin_x_us * 0.017453292f * 0.016666668f);
    D_L36_001E1BE0_0037B780[1] = angle_add_us(D_L36_001E1BE0_0037B780[1], vidcomic_holo_shield_sprite_spin_y_us * 0.017453292f * 0.016666668f);
    D_L36_001E1BE0_0037B780[2] = angle_add_us(D_L36_001E1BE0_0037B780[2], vidcomic_holo_shield_sprite_spin_z_us * 0.017453292f * 0.016666668f);
    mat3_from_euler_vu0_us(m, D_L36_001E1BE0_0037B780);
    for (k = 0; k < 3; k++) {
        struct VidcomicHoloShieldParticle *p;
        vec_rotate_by_matrix_us(&q, &D_L36_001DE1E0_0037B780[k], m);
        if (s->counter >= 6) {
            vec_set_length_us(&q, &q, vidcomic_holo_shield_sprite_radius_us);
        } else {
            vec_set_length_us(&q, &q, 0.0f);
        }
        vec_add_ab(&q, &q, &a0->position);
        vec_sub_ab(&d, &q, &a0->position);
        vec_set_length_us(&d, &d, vidcomic_holo_shield_sprite_drift_speed_us * 0.016666668f);
        p = particle_spawn_sprite_us(&q, &d, 0xF, 0x204080, (s32)rand_range_signed_us(2.0f, 5.0f), 0x6F,
                              0, 63000.004f, rand_range_us(0.119999997f, 0.180000007f) * 210000.0f, 0.0f, 6);
        if (p != 0) {
            p->unk_03 = rand_below_us(4) ? 0x48 : 0x44;
        }
    }
}
/* localdecomp:end func_L36_0037B780 */
