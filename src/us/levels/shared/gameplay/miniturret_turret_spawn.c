#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0032C320 */
#include "vu0.h"


extern s32 hero_moby[];
extern u8 item_weapon_rows_us[];
extern MiniturretAmmoRow D_L01_002C5640_0032C320[];
extern s32 D_L01_001DCE88_0032C320;
__asm__(".extern D_L01_001DCE88_0032C320, 4");
extern struct Moby *moby_spawn_us(s32, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void func_L01_004C41E8_0032C320(void *, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 fast_cos_us(f32);
extern void front_mat3_from_quat_us(void *, void *);
extern void matrix_multiply_us(void *, void *, void *);
extern s32 func_L01_004C4548_0032C320(s32, s32);
extern void moby_remove_us(void *);
extern s32 func_L01_004C4A18_0032C320(struct Moby *, s32, f32, f32, f32);
extern void moby_update_bounds_us(void *);

/* Spawns a thrown Miniturret at a position with a starting velocity, oriented like the hero, and
   loads it with the ammo of the weapon's current level. Returns the moby, or 0 if no moby or
   joint layer was free. */
struct Moby *miniturret_turret_spawn_us(vu0_q *pos, vu0_q *rot) {
    f32 tmp[4];
    f32 a[4];
    f32 c[4];
    f32 b[4];
    f32 d[12];
    f32 h;
    u16 n;
    s32 cnt;
    struct MiniturretTurretVars *v;
    u8 *p;
    struct Moby *m = moby_spawn_us(0x1366, 0x80);
    if (m != 0) {
        m->scale *= 0.75f;
        m->update_dist = m->draw_dist = 0xFF;
        m->mode_flags |= 0x100;
        m->state = 0;
        p = &m->position;
        v = m->pvar;
        *(vu0_q *)&m->position = *pos;
        *(vu0_q *)&v->velocity = *rot;
        mat3_from_euler_vu0_us(m->matrix, hero_moby[0] + 0xF0);
        func_L01_004C41E8_0032C320(p, tmp);
        vec_set_length_us(a, &m->matrix[2], 1.0f);
        vec3_cross_us(b, a, tmp);
        h = vec3_dot_us(a, tmp) * 0.5f;
        vec_scale_us(c, b, fast_sin_us(h));
        c[3] = fast_cos_us(h);
        front_mat3_from_quat_us(c, d);
        matrix_multiply_us(m->matrix, d, m->matrix);
        v->owner = 0;
        n = (D_L01_002C5640_0032C320 + item_weapon_rows_us[0x15])->ammo;
        cnt = D_L01_001DCE88_0032C320;
        qzero(&v->position);
        v->unk_66 = 0;
        v->position.x = 1.0f;
        v->unk_50 = 0;
        v->position22 = v->position;
        v->unk_44 = 0;
        v->ammo = n;
        v->unk_4C = 1;
        v->idle_frames = cnt;
        v->position2 = v->position;
        v->unk_58 = DEG_TO_RAD(90.0f) * NTSC_FRAME_TIME;
        v->unk_48 = func_L01_004C4548_0032C320((s32)m, 0);
        if (v->unk_48 == -1) {
            moby_remove_us(m);
            return 0;
        }
        v->curve = func_L01_004C4A18_0032C320(m, 0, 1.0f, 1.0f, 1.0f);
        v->unk_4E = -1;
        v->unk_70 = 0;
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L01_0032C320 */
