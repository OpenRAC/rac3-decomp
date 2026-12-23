#include "common.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L02_003BB4A0 */
extern u8 zero_vector[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 63), drops
   bolts and removes itself. */
void florana_breakable_update_a(void *self) {
    if (damage_queue_get(self, -1, 0) != 0) {
        moby_play_sound(0, 0, self);
        func_L01_00451FE0(self, 63, zero_vector, 255, 180, 0, 0, 35, 0, 3,
                      3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00451E78(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L02_003BB4A0 */

/* localdecomp:start func_L02_003BB560 */
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 7), drops
   bolts and removes itself. */
void florana_breakable_small_update(u8 *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 7, zero_vector, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L02_003BB560 */

/* localdecomp:start func_L02_003BB620 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3BB620;
typedef struct {
    V4_3BB620 push;
    void *attacker;
    s32 flags;
    s32 pad28;
    f32 amount;
    s32 f30;
} BreakableBlastDamage;

extern u8 zero_vector[];
extern s32 damage_queue_get(void *, s32, s32);
extern void vec_set_length(V4_3BB620 *, void *, f32);
extern void ball_damage(V4_3BB620 *, s32, void *, BreakableBlastDamage *, f32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern s32 rand_below(s32);
extern u8 *moby_spawn_at_moby(void *, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update of an exploding breakable: once hit it damages what is within 1.4 units, plays its
   sound, throws debris, two times in three leaves a moby of class 0x1CE1, drops bolts and
   removes itself. */
void florana_exploding_breakable_update(u8 *self) {
    BreakableBlastDamage damage;
    V4_3BB620 center;
    u8 *leftover;
    BreakableBlastDamage *damage_ptr;
    if (damage_queue_get(self, -1, 0) != 0) {
        damage_ptr = &damage;
        damage.amount = 2.0f;
        damage.push = *(V4_3BB620 *)(self + 0xC0);
        damage.attacker = self;
        damage.f30 = 0;
        vec_set_length(&center, self + 0xE0, 0.5f);
        center = *(V4_3BB620 *)(self + 0x10);
        damage.flags = 0x8000000;
        center.z += 1.4f;
        ball_damage(&center, 0x10, self, damage_ptr, 1.4f);
        moby_play_sound(0, 0, self);
        func_L01_00451FE0(self, 0x3F, zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        if (rand_below(3) != 0) {
            leftover = moby_spawn_at_moby(self, 0x1CE1, 0);
            *(s32 *)(leftover + 0x98) = *(s32 *)(*(u8 **)(leftover + 0x24) + 0x10);
        }
        func_L01_00451E78(self, 1, 0.0f);
        moby_remove(self);
    }
}
/* localdecomp:end func_L02_003BB620 */

/* localdecomp:start func_L02_003BB790 */
extern u8 zero_vector[];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Update of a breakable object: once hit it plays its sound, throws debris (part mask 63), drops
   bolts and removes itself. */
void florana_breakable_update_b(void *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 0x3F, zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L02_003BB790 */
