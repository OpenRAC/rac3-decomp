#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L39_0054D4B0 */
extern struct Moby *moby_spawn(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern s32 gravity_slot_alloc(void *, void *, f32, f32, f32);
extern void moby_update_bounds(void *);
/* Spawns a lobbed canister (class 0x1090) at position with velocity direction and random spin
   rates, and returns it. */
struct Moby *deploy_canister_spawn_mp(s32 owner, void *position, void *velocity, s32 shot_id, s32 thrower_moby, s32 ratchet) {
    struct Moby *canister = moby_spawn(0x1090, 0x80);
    struct DeployCanisterVars *pvars;
    f32 spin_x, spin_y;
    u8 stamp;
    if (canister != 0) {
        pvars = canister->pvar;
        stamp = 0xFF;
        canister->draw_dist = stamp;
        canister->update_dist = stamp;
        canister->state = 0;
        *(s32 *)&canister->parent = owner;
        *(vu0_q *)&canister->position = *(vu0_q *)position;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        canister->scale = 0.01f;
        pvars->ratchet = ratchet;
        spin_x = rand_range_mp(0.06283186f, 0.12566371f);
        pvars->spin_x = spin_x;
        spin_y = rand_range_mp(0.06283186f, 0.12566371f);
        pvars->owner = owner;
        pvars->thrower_moby = thrower_moby;
        pvars->shot_id = shot_id;
        pvars->unk_18 = 0;
        pvars->spin_y = spin_y;
        pvars->gravity = gravity_slot_alloc(canister, 0, 1.0f, 1.0f, 1.0f);
        moby_update_bounds(canister);
    }
    return canister;
}
/* localdecomp:end func_L39_0054D4B0 */
