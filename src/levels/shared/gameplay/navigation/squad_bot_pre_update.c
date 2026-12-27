#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L40_003F12A0 */
extern u8 mp_game_cameras[];
extern s32 ranger_bot_init_state(struct Moby *, s32);
extern void squad_collect_members(struct Moby *, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void unit_take_damage_common(struct Moby *, void *, s32, s32, s32);
extern void squad_bot_handle_messages(s32, struct Moby *);

/*
 * First part of the squad bot's frame: boot in state 0, set the draw flag, probe the ground when
 * the bot is within 16 of `mp_game_cameras`, take damage and handle messages.
 * @param self the bot moby.
 * @param a1 its guber UID.
 * @return 1 when squad_bot_update must stop for this frame.
 */
s32 squad_bot_pre_update(struct Moby *moby, s32 uid) {
    struct SquadVars *pvar = moby->pvar;

    if (moby->state == 0) {
        if (ranger_bot_init_state(moby, uid) != 0) {
            return 1;
        }
        if (pvar->unk_264 == 0x539) {
            squad_collect_members(moby, 0);
        }
    }
    moby->mode_flags |= 0x1000;
    if (moby->in_view != 0) {
        if (vec_distance_squared(mp_game_cameras, &moby->position) < 256.0f) {
            moby_ground_probe(moby);
            moby->shadow_range = 0xF;
        }
    }
    unit_take_damage_common(moby, pvar->unk_160, uid, 0, 0);
    squad_bot_handle_messages(uid, moby);
    return 0;
}
/* localdecomp:end func_L40_003F12A0 */
