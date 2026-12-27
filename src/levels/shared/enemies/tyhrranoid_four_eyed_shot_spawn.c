#include "common.h"
#include "names/levels/data_13.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_13.h"
#include "names/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L13_003B4618 */
extern f32 tyhrranoid_shot_scale;
__asm__(".extern D_L13_001DE8DC, 4");
extern f32 zero_vector[2];
__asm__(".extern D_L13_001D66B0, 16");
extern struct Moby *moby_spawn(s32, s32);
extern void moby_lights_from_hero(void *);
extern f32 fast_atan2(f32, f32);
extern f32 vec_length_xy(void *);
extern void moby_sounds_stop(void *, s32);
extern void moby_update_bounds(void *);
extern void moby_set_state(void *, s32, s32);
extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, f32, f32, f32, s32);

/* Spawns the Tyhrranoid shot moby (class 0x1BF4) at pos, turned to face dir, with the owner,
   shot type and one extra word stored for its update. Also leaves two sparkles at the spawn
   point. Returns the moby, or 0 if it could not be spawned. */
struct Moby *tyhrranoid_four_eyed_shot_spawn(void *owner, void *pos, f32 *dir, u8 type, s32 extra_word) {
    struct Moby *moby;
    struct TyhrranoidFourEyedShotVars *pvars;
    vu0_q spawn_pos;
    s32 full_byte;

    moby = moby_spawn(0x1BF4, 0x40);
    if (moby != 0) {
        moby->parent = owner;
        pvars = moby->pvar;
        full_byte = 0xFF;
        moby->draw_dist = full_byte;
        moby->update_dist = full_byte;
        moby->in_view = 1;
        moby_lights_from_hero(moby);
        spawn_pos = *(vu0_q *)pos;
        *(vu0_q *)&moby->position = spawn_pos;
        *(vu0_q *)&pvars->spawn_pos = spawn_pos;
        moby->scale = moby->pclass->scale * tyhrranoid_shot_scale;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)dir;
        moby->rotation.z = fast_atan2(dir[0], dir[1]);
        moby->rotation.y = -fast_atan2(vec_length_xy(dir), dir[2]);
        pvars->unk_2C = 1.0f;
        pvars->type = type;
        pvars->extra_word = extra_word;
        pvars->unk_25 = 67;
        pvars->unk_30 = 0.0f;
        pvars->unk_34 = 0;
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_update_bounds(moby);
        moby_set_state(moby, 1, -1);
        particle_spawn_sparkle(&pvars->spawn_pos.x, 33, 0xAF076007, 0, 2, zero_vector, 10.0f, 15.0f, 0.0f, 0);
        particle_spawn_sparkle(&pvars->spawn_pos.x, 33, 0x7F7F7F7F, 0, 2, zero_vector, 8.0f, 12.0f, 0.0f, 0);
    }
    return moby;
}
/* localdecomp:end func_L13_003B4618 */
