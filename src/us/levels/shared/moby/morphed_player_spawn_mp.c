#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/shared_moby_records.h"

#include "vu0.h"
extern void vec_set_length_us(void *, void *, f32);
#include "vu0.h"
#include "structs/moby.h"
extern s32 rand_int_mp_us(s32, s32);

/* localdecomp:start func_L39_00555A38 */
#include "vu0.h"

extern s32 net_time_us[];
extern vu0_v4 coll_hit_point_mp_us[];
extern u8 *moby_spawn_us(s32, s32);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern void morphed_player_list_add(void *);
extern void moby_update_bounds_us(void *);

/* Spawns the animal (class 0x10AD) that replaces a player, at the body moby's position (nudged
   ahead on some surfaces and dropped onto what is below), lasting until the given network time.
   Adds it to the list of such animals and returns it, or 0. */
u8 *morphed_player_spawn_mp_us(struct MorphedPlayerSpawnBody *a0, struct MorphedPlayerRecord *a1, s32 a2) {
    struct Moby *m;
    struct MorphedPlayerVars *state;
    f32 t;
    vu0_v4 tmp;

    m = moby_spawn_us(0x10AD, 0xC0);
    if (m != 0) {
        m->update_dist = 0x7F;
        m->draw_dist = 0x7F;
        m->in_view = 1;
        state = m->pvar;
        m->position = a0->position;
        m->rotation = a0->rotation;
        m->rotation.x = 0.0f;
        m->rotation.y = 0.0f;
        if (a1->magnet_mode != 0) {
            vec_set_length_us(&m->position, a1->unk_40, 1.5f);
            vec_add_ab(&m->position, &m->position, &a1->position);
        }
        tmp = m->position;
        tmp.z += 1.0f;
        if (coll_line_us(&tmp, &m->position, 2, 0, 0) != 0) {
            vec_set_length_us(&tmp, &coll_hit_point_mp_us[2], 0.005f);
            vec_add_ab(&m->position, &coll_hit_point_mp_us[0], &tmp);
        }
        m->state = 0;
        state->unk_76 = 0;
        state->unk_74 = rand_int_mp_us(120, 300);
        state->unk_90 = 600;
        state->unk_94 = 30;
        state->unk_7C = 0;
        state->unk_98 = 0;
        state->player_index = a1->player_index;
        morphed_player_list_add(m);
        m->collision = m->pclass->collision;
        state->unk_88 = 1.0f;
        t = (f32)(a2 - net_time_us[0]) / 1000.0f;
        if (t < 0.0f) {
            t = 0.017f;
        }
        state->unk_80 = (s32)(t * 60.0f);
        moby_update_bounds_us(m);
    }
    return m;
}
/* localdecomp:end func_L39_00555A38 */
