#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L07_003D2680 */

extern struct Moby *moby_spawn_us(s32 a, s32 b);
extern f32 vec_length_us(f32 *v);
extern void moby_lights_from_hero(struct Moby *m);
extern void moby_set_state(struct Moby *m, s32 a, s32 b);
extern f32 rand_angle_us(void);
extern f32 fast_atan2_us(f32 a, f32 b);
extern f32 vec_length_xy_us(f32 *v);
extern void mat3_from_euler_vu0_us(u8 *a, u8 *b);
extern void copy_memory_aligned_us(void *d, void *s, s32 n);
extern void moby_update_bounds_us(struct Moby *m);
extern s32 mortar_shell_exhaust_params_us;
__asm__(".extern D_L07_001DE7F8, 4");

/* Spawns a moby of class 0x1C81 at a1 with velocity a2 (and speed, scale f and byte a3 in its
 * data), gives it a random-yaw rotation matrix facing a2, sets state 1 and returns it, or 0 if the
 * spawn fails. */
struct Moby *mortar_shell_spawn_us(u8 *a0, u8 *a1, f32 *a2, u8 a3, f32 f) {
    struct Moby *m;
    struct MortarShellVars *v;

    m = moby_spawn_us(0x1C81, 128);
    if (m != 0) {
        m->update_dist = 255;
        m->draw_dist = 255;
        m->in_view = 1;
        m->parent = a0;
        m->state = 0;
        v = m->pvar;
        moby_lights_from_hero(m);
        *(vu0_q *)&m->position = *(vu0_q *)a1;
        *(vu0_q *)&v->unk_10 = *(vu0_q *)a2;
        v->length = vec_length_us(a2);
        v->speed = f;
        v->kind = a3;
        moby_set_state(m, 1, -1);
        v->unk_00 = 100;
        m->mode_flags |= 0x100;
        m->rotation.x = rand_angle_us();
        m->rotation.z = fast_atan2_us(a2[0], a2[1]);
        m->rotation.y = -fast_atan2_us(vec_length_xy_us(a2), a2[2]);
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        m->scale = m->pclass->scale * 1.25f;
        copy_memory_aligned_us(v->unk_30, &mortar_shell_exhaust_params_us, 16);
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L07_003D2680 */
