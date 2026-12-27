#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "structs/florana_records.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L02_003BB4A0 */
extern u8 zero_vector[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 63), drops
   bolts and removes itself. */
void florana_breakable_update_a(void *self) {
    if (damage_queue_get(self, -1, 0) != 0) {
        moby_play_sound(0, 0, self);
        crate_debris_spawn(self, 63, zero_vector, 255, 180, 0, 0, 35, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        bolts_drop_level(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L02_003BB4A0 */

/* localdecomp:start func_L02_003BB560 */

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 7), drops
   bolts and removes itself. */
void florana_breakable_small_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 7, zero_vector, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L02_003BB560 */

/* localdecomp:start func_L02_003BB620 */
typedef struct {
    vu0_v4 push;
    void *attacker;
    s32 flags;
    s32 pad28;
    f32 amount;
    s32 f30;
} BreakableBlastDamage;

extern u8 zero_vector[];
extern void vec_set_length(vu0_v4 *, void *, f32);
extern void ball_damage(vu0_v4 *, s32, void *, BreakableBlastDamage *, f32);
extern s32 rand_below(s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);

/* Update of an exploding breakable: once hit it damages what is within 1.4 units, plays its
   sound, throws debris, two times in three leaves a moby of class 0x1CE1, drops bolts and
   removes itself. */
void florana_exploding_breakable_update(struct FloranaExplodingBreakableRecord *self) {
    BreakableBlastDamage damage;
    vu0_v4 center;
    struct Moby *leftover;
    BreakableBlastDamage *damage_ptr;
    if (damage_queue_get(self, -1, 0) != 0) {
        damage_ptr = &damage;
        damage.amount = 2.0f;
        damage.push = *(vu0_v4 *)&self->unk_C0;
        damage.attacker = self;
        damage.f30 = 0;
        vec_set_length(&center, &self->unk_E0, 0.5f);
        center = *(vu0_v4 *)&self->center;
        damage.flags = 0x8000000;
        center.z += 1.4f;
        ball_damage(&center, 0x10, self, damage_ptr, 1.4f);
        moby_play_sound(0, 0, self);
        crate_debris_spawn(self, 0x3F, zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        if (rand_below(3) != 0) {
            leftover = moby_spawn_at_moby(self, 0x1CE1, 0);
            leftover->collision = leftover->pclass->collision;
        }
        bolts_drop_level(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L02_003BB620 */

/* localdecomp:start func_L02_003BB790 */

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 63), drops
   bolts and removes itself. */
void florana_breakable_update_b(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x3F, zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L02_003BB790 */
