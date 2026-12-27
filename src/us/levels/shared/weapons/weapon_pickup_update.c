#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"

#include "vu0.h"

/* localdecomp:start func_L39_00560510 */
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 weapon_pickup_player_can_collect(struct MpHero *, struct Moby *, s32);
extern s32 pickup_offers_new_weapon(struct MpHero *, struct Moby *);
extern s32 func_L39_0055F770_00560510(s32);
extern void func_L39_0055F858_00560510(s32);
extern s32 func_L39_0055F748_00560510(s32);
extern void func_L39_0055F798_00560510(s32, s32);
extern void pickup_send_contents_event(struct Moby *);
extern s32 net_time_us[];
extern u8 *mp_player_objects_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B54C, 4");
__asm__(".extern D_L39_0024B51C, 4");
extern s32 weapon_pickup_lifetime_us;
extern f32 weapon_pickup_radius_us;

/* Per-frame state function of a moby: with a1 nonzero resets its data; in states 1 and 2 times out
 * to state 4 or looks for a nearby owner among 8 mobys of `mp_player_objects_us`; in state 3 runs follow-up
 * helpers when the animation ends. */
s32 weapon_pickup_update_us(struct Moby *a0, s32 a1) {
    struct WeaponPickupVars *q = a0->pvar;
    s32 i;
    struct MpHero *p;
    if (a1 != 0) {
        q->unk_00 = -1;
        q->unk_04 = 0xFFFFFFFF;
        q->unk_0C = net_time_us[0];
        return 0;
    }
    switch (a0->state) {
    case 0:
        return 0;
    case 1:
    case 2:
        if (q->unk_0C + weapon_pickup_lifetime_us < net_time_us[0]) {
            moby_set_state(a0, 4, -1);
            if (func_L39_0055F770_00560510((s32)a0) == 0) {
                func_L39_0055F858_00560510((s32)a0);
            }
            return 0;
        }
        for (i = 0; i < 8; i++) {
            p = mp_player_objects_us[i];
            if (p != 0 && vec_distance_squared(&p->position, &a0->position) < weapon_pickup_radius_us
                && (weapon_pickup_player_can_collect(p, a0, 1) != 0 || pickup_offers_new_weapon(p, a0) != 0)) {
                func_L39_0055F798_00560510((s32)a0, p->collector_uid);
                break;
            }
        }
        return 0;
    case 3:
        if (moby_state_entered(a0) != 0) {
            if (func_L39_0055F748_00560510((s32)a0) == 0) {
                pickup_send_contents_event(a0);
            }
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_00560510 */
