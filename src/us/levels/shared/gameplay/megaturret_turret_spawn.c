#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
extern void vec3_cross_us(void *, void *, void *);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L01_0032F3D8 */

extern s32 hero_moby[];
extern s32 D_L01_001DCF08_0032F3D8;
__asm__(".extern D_L01_001DCF08_0032F3D8, 4");
extern struct Moby *moby_spawn_us(s32, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void gravity_up(void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern void front_mat3_from_quat_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern s32 joint_layer_alloc(s32, s32);
extern void moby_remove_us(void *);
extern s32 projectile_curve_acquire(struct Moby *, s32, f32, f32, f32);
extern void moby_update_bounds_us(void *);

/* Spawns the upgraded turret at a position with a starting velocity, oriented like the hero and
   holding 13 missiles. Returns the moby, or 0 if no moby or joint layer was free. */
struct Moby *megaturret_turret_spawn_us(u8 *self, vu0_q *pos, vu0_q *rot) {
    f32 tmp[4];
    f32 a[4];
    f32 c[4];
    f32 b[4];
    f32 d[12];
    f32 h;
    s32 cnt;
    struct MegaturretTurretVars *v;
    u8 *p;
    struct Moby *m = moby_spawn_us(0x1367, 0xC0);
    if (m != 0) {
        m->update_dist = m->draw_dist = 0xFF;
        m->mode_flags |= 0x100;
        m->state = 0;
        p = &m->position;
        v = m->pvar;
        *(vu0_q *)&m->position = *pos;
        *(vu0_q *)&v->velocity = *rot;
        mat3_from_euler_vu0_us(m->matrix, hero_moby[0] + 0xF0);
        gravity_up(p, tmp);
        vec_set_length_us(a, &m->matrix[2], 1.0f);
        vec3_cross_us(b, a, tmp);
        h = vec3_dot_us(a, tmp) * 0.5f;
        vec_scale_us(c, b, fast_sin_us(h));
        c[3] = fast_cos_us(h);
        front_mat3_from_quat_us(c, d);
        matrix_multiply_us(m->matrix, d, m->matrix);
        cnt = (D_L01_001DCF08_0032F3D8);
        v->unk_60 = 0xD;
        v->unk_4C = 1;
        v->owner = self;
        qzero(&v->position);
        v->unk_64 = 0;
        v->position.x = 1.0f;
        v->unk_50 = 0;
        v->position22 = v->position;
        v->unk_44 = 0;
        v->unk_92 = 0;
        v->idle_frames = cnt;
        v->position2 = v->position;
        v->unk_58 = DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME;
        v->unk_48 = joint_layer_alloc((s32)m, 0);
        if (v->unk_48 == -1) {
            moby_remove_us(m);
            return 0;
        }
        v->curve = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
        v->unk_4E = -1;
        v->unk_70 = 0;
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L01_0032F3D8 */
