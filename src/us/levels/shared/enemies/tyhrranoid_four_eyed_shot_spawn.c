#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L13_003B2720 */
extern f32 D_001DE90C_sda;
__asm__(".extern D_001DE90C_sda, 4");
extern f32 zero_vector_holostar_us[2];
__asm__(".extern D_L13_001D66B0, 16");
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_lights_from_hero(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 vec_length_xy_us(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_update_bounds_us(void *);
extern void moby_set_state(void *, s32, s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns a moby (class 0x1BF4) at pos moving along dir with the given type and extra value, sets
 * its facing from dir, adds two sparkle particles, and returns it (or 0). */
struct Moby *tyhrranoid_four_eyed_shot_spawn_us(void *owner, void *pos, f32 *dir, u8 type, s32 extra) {
    struct Moby *m;
    struct TyhrranoidFourEyedShotVars *vars;
    vu0_q q;
    s32 ff;

    m = moby_spawn_us(0x1BF4, 0x40);
    if (m != 0) {
        m->parent = owner;
        vars = m->pvar;
        ff = 0xFF;
        m->draw_dist = ff;
        m->update_dist = ff;
        m->in_view = 1;
        moby_lights_from_hero(m);
        q = *(vu0_q *)pos;
        *(vu0_q *)&m->position = q;
        *(vu0_q *)&vars->spawn_pos = q;
        m->scale = m->pclass->scale * D_001DE90C_sda;
        *(vu0_q *)&vars->unk_00 = *(vu0_q *)dir;
        m->rotation.z = fast_atan2_us(dir[0], dir[1]);
        m->rotation.y = -fast_atan2_us(vec_length_xy_us(dir), dir[2]);
        vars->unk_2C = 1.0f;
        vars->type = type;
        vars->extra_word = extra;
        vars->unk_25 = 0x50;
        vars->unk_30 = 0.0f;
        vars->unk_34 = 0;
        m->collision = 0;
        m->mode_flags = (m->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
        moby_update_bounds_us(m);
        moby_set_state(m, 1, -1);
        particle_spawn_sparkle(&vars->spawn_pos.x, 0x28, 0xAF076007, 0, 2, zero_vector_holostar_us, 10.0f, 15.0f, 0.0f, 0);
        particle_spawn_sparkle(&vars->spawn_pos.x, 0x28, 0x7F7F7F7F, 0, 2, zero_vector_holostar_us, 8.0f, 12.0f, 0.0f, 0);
    }
    return m;
}
/* localdecomp:end func_L13_003B2720 */
