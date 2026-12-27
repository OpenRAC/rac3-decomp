#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"
extern const struct BoltCoinKinds bolt_coin_kinds_us[];
extern u8 *moby_array_end_veldin_us;

/* localdecomp:start func_L01_002F8918 */
extern s32 player_bolts_us[];
extern s32 bolt_drop_counts_toward_rate_us;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D545C_sda;
extern s32 bolt_rate_bolts_us[];
/* Credits a collected bolt coin: adds its kind's value to the player's bolts (and to the current
   level's bolt-rate tally when the coin counts towards it), shows the bolt counter for 180 frames
   and spawns two sparkles near the coin. */
void bolt_pickup_collect_us(struct Moby *m) {
    extern s32 bolt_coin_kind(BoltCoinClassView *);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern f32 rand_range_us(f32, f32);
    extern s32 rand_below_us(s32);
    extern void hud_bolts_show_us(s32);
    extern void vec_random_direction_length(f32 *, f32, f32);
    extern void particle_spawn_sparkle(f32 *, s32, s32, s32, s32, f32 *, s32, f32, f32, f32);
    f32 direction[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    BoltCoinSpinInitView *t = (BoltCoinSpinInitView *)bolt_coin_kinds_us;
    struct BoltPickupCollectVars *vars = m->pvar;
    s32 n;
    s32 increment;
    f32 scale;
    increment = t->arr[bolt_coin_kind((void *)m)].val;
    player_bolts_us[0] += increment;
    if ((vars->unk_6D & 2) || (bolt_drop_counts_toward_rate_us && m < moby_array_end_veldin_us)) {
        bolt_rate_bolts_us[D_001D545C_sda] += increment;
    }
    hud_bolts_show_us(180);
    vec_random_direction_length(direction, 0.0116666667f, 0.0166666675f);
    vec_scale_us(position, direction, 10.0f);
    vec_add_ba(position, position, &m->position);
    n = rand_below_us(2);
    if (n == 0) n--;
    scale = rand_range_us(0.4f, 0.5f);
    particle_spawn_sparkle(position, 25, 0x7F207F7F, 0, n, direction, 0, scale * 0.2f, scale, 0.0f);
    particle_spawn_sparkle(position, 25, 0x7F7F7F7F, 1, -n, direction, 0, scale * 0.14f, scale * 0.7f, 0.0f);
}
/* localdecomp:end func_L01_002F8918 */
