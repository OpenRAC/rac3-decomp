#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "vu0.h"
extern const struct BoltCoinKinds bolt_coin_kinds_us[];
#include "vu0.h"
#include "vu0.h"
#include "structs/globals_gameplay.h"

/* localdecomp:start func_L01_002F8F60 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_002F8F60;   /* the camera position */
extern struct PlayerBolts player_bolts_us;
extern u8 *hero_moby[];
/* the moby at the root of a chain of parents (0xB8) */
static __inline__ struct Moby *root_002F8F20(struct Moby *moby) {
    while (moby->parent) moby = moby->parent;
    return moby;
}
/*
 * Spawns a coin moby worth value bolts (its class by value) at position, moving with velocity,
 * spun toward its parent; 64 u or more from the camera it banks the bolts instead.
 */
struct Moby *bolt_coin_spawn_us(struct BoltCoinParent *parent, vu0_q *position, vu0_q *velocity, s32 flags, s32 value, s32 counts) {
    extern f32 vec_distance_squared(void *, void *);
    extern struct Moby *moby_spawn_us(s32, s32);
    extern void bolt_coin_spin_init(void);
    extern void moby_set_state(void *, s32, s32);
    extern s32 bolt_coin_kind();
    extern void mat3_from_euler_vu0_us(void *, void *);
    extern void moby_set_colour_packed(struct Moby *, u32);
    extern void get_moby_color_us(struct Moby *, s32 *, s32 *, s32 *);
    extern void moby_pack_render_fields_us(struct Moby *, s32, s32, s32, s32);
    extern void moby_set_colour(struct Moby *, s32, s32, s32);
    extern s32 rand_below_us(s32);
    extern f32 rand_range_us(f32, f32);
    extern void vec3_cross_us(void *, void *, void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void quaternion_from_axis_angle_us(void *, void *, f32);
    extern s32 bolt_coin_start_collect_us(struct Moby *, u8 *, s32, f32, f32);
    extern void moby_update_bounds_us(struct Moby *);
    vu0_v4 axis, toward;
    s32 r, g, b;
    s32 type;
    struct Moby *coin;
    struct BoltCoinVars *vars;
    u8 *root;
    f32 spin, angle;
    if (vec_distance_squared(position, &D_L01_001E2A40_002F8F60) >= 4096.0f) {
        player_bolts_us.unk_3C += value;
        return 0;
    }
    if (value >= 30000) type = 0x1BA5;
    else if (value >= 10000) type = 0x1D5D;
    else if (value >= 3000) type = 0x1D5C;
    else if (value >= 1000) type = 0x13;
    else if (value >= 500) type = 0x12;
    else if (value >= 100) type = 0x11;
    else if (value >= 50) type = 0x10;
    else if (value >= 20) type = 0xF;
    /* BUG: 50 is tested a second time here, so class 0xE coins never appear. */
    else if (value >= 50) type = 0xE;
    else type = 0xD;
    coin = moby_spawn_us(type, 0x80);
    if (coin == 0) return 0;
    bolt_coin_spin_init();
    vars = coin->pvar;
    vars->unk_6D = 0;
    if (counts) vars->unk_6D = 2;
    if (!parent) root = 0;
    else root = root_002F8F20(parent);
    coin->parent = root;
    coin->metal_dist = 10;
    coin->update_dist = 64;
    coin->draw_dist = 64;
    coin->in_view = 1;
    moby_set_state(coin, 1, -1);
    coin->mode_flags |= 0x100;
    coin->scale = coin->pclass->scale *
        *(f32 *)&bolt_coin_kinds_us[bolt_coin_kind(coin)];
    mat3_from_euler_vu0_us(coin->matrix, &coin->rotation);
    moby_set_colour_packed(coin, 0x80181010);
    get_moby_color_us(coin, &r, &g, &b);
    moby_pack_render_fields_us(coin, 0, 13, 0, 0);
    moby_set_colour(coin, r, g, b);
    *(vu0_q *)&coin->position = *position;
    *(vu0_q *)&vars->unk_30 = *velocity;
    if (rand_below_us(2)) vars->unk_6D |= 1;
    vars->position_z = coin->position.z;
    spin = rand_range_us(0.0f, DEG_TO_RAD(720.0f) * NTSC_FRAME_TIME);
    vec_sub_ba(&toward, &parent->unk_10, &coin->position);
    vec3_cross_us(&axis, &vars->unk_30, &toward);
    vec_set_length_us(&vars->unk_20, &axis, 1.0f);
    quaternion_from_axis_angle_us(&vars->unk_20, &vars->unk_20, spin);
    if (flags & 2) {
        angle = 0.0f;
        if (flags & 0x10) angle = rand_range_us(-DEG_TO_RAD(30.0f), DEG_TO_RAD(30.0f));
        bolt_coin_start_collect_us(coin, hero_moby[0], 0, angle, 0.0f);
    }
    moby_update_bounds_us(coin);
    return coin;
}
/* localdecomp:end func_L01_002F8F60 */
