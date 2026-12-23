#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d66b0.h"

/* localdecomp:start func_L01_003E1AD8 */
/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern void matrix_from_angles(f32 *, u8 *);
extern s32 rand_int(s32, s32);
extern void vec_rotate_axis(f32 *, f32 *, f32 *, f32);
extern void matrix_to_angles(f32 *, u8 *);

/* Spawns a moby of the given class at src's position, sized relative to src, with src's
   orientation rolled about its forward axis by a random multiple of 45 degrees and with src's
   lighting. Stores type at +0x30 and returns the new moby, or 0 if no slot is free. */
u8 *moby_spawn_random_roll(u8 *src, s32 id, s32 type) {
    u8 *spawned;
    long lighting;
    f32 basis[16];
    f32 roll;

    spawned = moby_spawn(id, 128);
    if (spawned != 0) {
        *(s16 *)(spawned + 50) = 255;
        spawned[49] = 1;
        *(f32 *)(spawned + 44) *= *(f32 *)(src + 44) / *(f32 *)(*(u8 **)(src + 36) + 36);
        *(u128_t *)(spawned + 16) = *(u128_t *)(src + 16);
        matrix_from_angles(basis, src + 240);
        roll = (f32)rand_int(0, 7) * 3.1415927f * 0.25f;
        vec_rotate_axis(basis + 4, basis + 4, basis, roll);
        vec_rotate_axis(basis + 8, basis + 8, basis, roll);
        matrix_to_angles(basis, spawned + 240);
        lighting = *(long *)(src + 56);
        spawned[48] = type;
        *(s16 *)(spawned + 52) = 0;
        *(long *)(spawned + 56) = lighting;
        moby_update_bounds(spawned);
        *(s32 *)(spawned + 0x98) = *(s32 *)(*(u8 **)(spawned + 36) + 16);
        return spawned;
    }
    return 0;
}
/* localdecomp:end func_L01_003E1AD8 */

/* localdecomp:start func_L01_003E1C00 */
extern u8 *moby_spawn_random_roll(u8 *src, s32 id, s32 type);
/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */
extern u8 zero_vector[8];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);
/* Update of a breakable moby: once it has a pending hit, plays its class sound 0, throws its
   debris pieces, spawns a randomly rolled moby of class 0x1E3D, drops bolts and removes itself. */
void random_roll_breakable_update(void *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        func_L01_00451FE0(moby, 15, zero_vector, 255, 180, 0, 0, 35, 0, 3, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        ((void (*)(void *, s32, s32))moby_spawn_random_roll)(moby, 0x1e3d, 0);
        func_L01_00451E78(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003E1C00 */

/* localdecomp:start func_L01_003E1CD0 */
typedef struct { char p0[0x20]; u8 k; char p1[0x47]; s32 *q; } DelayedEffectMoby;
extern void delayed_effect_init(u8 *, u8 *);
extern void delayed_effect_fire(u8 *, s32 *);
extern void delayed_effect_trigger(void *);
extern s32 timer_tick(void *);

/* State update of a delayed effect moby: state 0 sets it up, state 1 waits, state 2 counts down
   the timer at pvars+8 before triggering, state 3 spawns the effect and state 4 removes the
   moby. */
void delayed_effect_update(DelayedEffectMoby *moby) {
    s32 *pvars;
    u8 state = moby->k;
    pvars = moby->q;
    switch (state) {
    case 0:
        delayed_effect_init((u8 *)moby, (u8 *)pvars);
        break;
    case 1:
        break;
    case 2:
        if (timer_tick(pvars + 2)) {
            delayed_effect_trigger(moby);
        }
        break;
    case 3:
        delayed_effect_fire((u8 *)moby, pvars);
        break;
    case 4:
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L01_003E1CD0 */

/* localdecomp:start func_L01_003E1D68 */
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(s32, s32, s32);

/* Sets up a delayed effect moby: goes to state 1 (wait to be triggered) when the timer at
   pvars+8 is zero, else to state 2 (count down), and rebuilds the rotation matrix at +0xC0 from
   the angles at +0xF0. */
void delayed_effect_init(u8 *moby, u8 *pvars) {
    u8 *self = moby;
    if (*(s32 *)(pvars + 8) == 0) {
        moby_set_state((s32)moby, 1, -1);
    } else {
        moby_set_state((s32)self, 2, -1);
    }
    mat3_from_euler_vu0(self + 0xC0, self + 0xF0);
}
/* localdecomp:end func_L01_003E1D68 */

/* localdecomp:start func_L01_003E1DC0 */
/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */
typedef int s128 __attribute__((mode(TI)));
extern void explosion_spawn(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                          s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 *galactic_ranger_shot_spawn(u8 *, s128 *, s128 *, s32, s32, s32, s32, f32, f32);
/* Spawns the effect named by the class number in the first pvars word: an explosion for 0x13A1,
   or a Galactic Ranger shot along the moby's forward axis for 0x19C5. */
void delayed_effect_fire(u8 *moby, s32 *effect_class) {
    s128 vectors[2];
    switch (*effect_class) {
    case 0x13A1:
        explosion_spawn(moby + 16, 1, 25, 20, 20, 20, 45, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                      1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        break;
    case 0x19C5:
        vectors[0] = *(s128 *)(moby + 16);
        vectors[1] = *(s128 *)(moby + 192);
        galactic_ranger_shot_spawn(moby, &vectors[0], &vectors[1], 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.65f);
        break;
    }
}
/* localdecomp:end func_L01_003E1DC0 */

/* localdecomp:start func_L01_003E1F08 */
void moby_set_state(s32, s32, s32);
/* Puts the moby in state 3, which makes a delayed effect fire, unless it is there already. */
void delayed_effect_trigger(void *moby) {
    if ((*(u8 *)((u8 *)moby + 0x20)) != 3) {
        moby_set_state((s32) moby, 3, -1);
    }
}
/* localdecomp:end func_L01_003E1F08 */

LINKER_REMNANT("asm/levels", func_L01_003E1F38);
