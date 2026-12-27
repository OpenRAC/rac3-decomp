#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"
#include "pvars/thran_asteroid_belt.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L19_00336A48 */
__asm__(".extern D_L19_001DCDA0, 4");
__asm__(".extern D_L19_001DCD80, 8");
__asm__(".extern D_L19_001DCD78, 8");
__asm__(".extern D_L19_001DCD70, 8");
extern s32 thran_breakable_kept_bangle;
extern u8 thran_breakable_velocity_range[8];
extern u8 thran_breakable_spin_range[8];
extern u8 thran_breakable_gravity_range[8];
extern f32 D_L19_001E1010;
extern f32 D_L19_001D7EC4;
extern u8 *damage_queue_get(struct Moby *, s32, s32);
extern f32 vec_distance(void *, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void moby_set_state(void *, s32, s32);
extern void moby_play_sound(s32, s32, struct Moby *);
extern void moby_burst_debris_thran(struct Moby *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void thran_breakable_burst_particles(struct Moby *);
extern void skill_point_award(s32);
extern s32 timer_tick(void *);
extern void moby_remove(void *);


/* Update of a destructible moby: once unlocked and hit by a suitable damage, from an attacker
   that is far away, unknown or in clear sight, it bursts into pieces and particles, awards skill
   point 0x16, and after 400 ticks restores the global it changed and is deleted. */
void thran_skill_point_breakable_update(struct Moby *moby) {
    struct ThranVars *pvars = moby->pvar;
    struct Moby *hit;
    vu0_v4 target_point;
    vu0_v4 *target_ptr;
    vu0_v4 attacker_point;
    s32 accept;
    s32 blocked;

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if (pvars->unk_00 == 0) {
            hit = (struct Moby *)damage_queue_get(moby, 0x8010000, 0);
            if (hit != 0) {
                target_ptr = &target_point;
                target_point = *(vu0_v4 *)&moby->position;
                target_point.z = target_point.z + 0.5f;
                accept = 1;
                if (*(u8 **)&hit->state != 0) {
                    attacker_point = ((ThranSkillPointBreakableUpdateState *)(*(u8 **)&hit->state))->attacker_point;
                    attacker_point.z = attacker_point.z + 0.5f;
                    if (vec_distance(&attacker_point, target_ptr) < 64.0f) {
                        blocked = coll_line(&attacker_point, target_ptr, 2, moby, 0);
                        accept = 0;
                        if (blocked == 0)
                            accept = 1;
                    }
                }
                if (accept != 0)
                    moby_set_state(moby, 2, -1);
            }
        }
        moby->hit = 0xFF;
        break;
    case 2:
        moby_play_sound(0, 0, moby);
        moby_burst_debris_thran(moby, thran_breakable_velocity_range, thran_breakable_spin_range, thran_breakable_gravity_range, 0xFFF, -1, thran_breakable_kept_bangle, 0x10, 0xFFFF, 0xFF, 0);
        thran_breakable_burst_particles(moby);
        pvars->timer = 0x190;
        skill_point_award(0x16);
        if (thran_breakable_kept_bangle >= 0)
            moby->bangles = (1 << thran_breakable_kept_bangle) | 0x8000;
        else
            moby->mode_flags |= 0x41;
        moby_set_state(moby, 3, -1);
        break;
    case 3:
        if (timer_tick(&pvars->timer) != 0) {
            D_L19_001D7EC4 = D_L19_001E1010;
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L19_00336A48 */

/* localdecomp:start func_L19_00336C58 */
#include "vu0.h"
extern void vec_random_direction_length(f32 *, f32, f32);
extern f32 rand_range(f32, f32);
extern void moby_scaled_point_world(void *, f32 *, f32, f32, f32);
extern void particle_spawn_type_60_thran(f32 *, f32 *, s32);

/* Saves D_L19_001D7EC4, sets it to 0.99, and spawns 200 particles at random points above and
   around the moby, each with a random upward velocity. */
void thran_breakable_burst_particles(struct Moby *moby)
{
    f32 position[4];
    f32 velocity[4];
    s32 i;
    f32 f14;
    f32 y;
    f32 x;

    D_L19_001E1010 = D_L19_001D7EC4;
    D_L19_001D7EC4 = 0.99f;
    for (i = 0xC7; i >= 0; i--) {
        vec_random_direction_length(velocity, 0.020000001f, 0.28000003f);
        f14 = fabs_asm(velocity[2]);
        velocity[2] = f14 + 0.10000001f;
        x = rand_range(-5.0f, 5.0f);
        y = rand_range(-5.0f, 5.0f);
        f14 = rand_range(10.0f, 25.0f);
        moby_scaled_point_world(moby, position, x, y, f14);
        particle_spawn_type_60_thran(position, velocity, 0x190);
    }
}
/* localdecomp:end func_L19_00336C58 */
