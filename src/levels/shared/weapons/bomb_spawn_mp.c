#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"


/* localdecomp:start func_L39_0054CF30 */
extern struct Moby *moby_spawn(s32, s32);
extern float rand_range_mp(float, float);
extern s32 gravity_slot_alloc(struct Moby *, u8 *, float, float, float);
extern void moby_update_bounds(struct Moby *);

/* Spawns a thrown bomb (class 0x108E) at position with velocity direction, random spin rates,
   the thrower's body moby and hero, and returns it. */
struct Moby *bomb_spawn_mp(s32 launcher, u8 *position, u8 *velocity, s32 shot_id, s32 thrower_moby, s32 ratchet) {
    struct Moby *bomb = moby_spawn(0x108E, 0x80);
    struct Bomb2Vars *pvars;
    float spin_x, spin_y;
    u8 stamp;
    if (bomb != 0) {
        pvars = bomb->pvar;
        stamp = 0xFF;
        bomb->state = 0;
        bomb->draw_dist = stamp;
        bomb->update_dist = stamp;
        *(vu0_q *)&bomb->position = *(vu0_q *)position;
        *(vu0_q *)&pvars->unk_00 = *(vu0_q *)velocity;
        bomb->scale = 0.01f;
        pvars->ratchet = ratchet;
        spin_x = rand_range_mp(0.06283186f, 0.12566371f);
        pvars->spin_x = spin_x;
        spin_y = rand_range_mp(0.06283186f, 0.12566371f);
        pvars->thrower_moby = thrower_moby;
        pvars->shot_id = shot_id;
        pvars->unk_18 = 0;
        pvars->launcher = launcher;
        pvars->spin_y = spin_y;
        pvars->gravity = gravity_slot_alloc(bomb, 0, 1.0f, 1.0f, 1.0f);
        *(s32 *)&bomb->parent = launcher;
        moby_update_bounds(bomb);
    }
    return bomb;
}
/* localdecomp:end func_L39_0054CF30 */
